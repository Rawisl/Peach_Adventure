#include "pch.h"
#include "GameSprites.h"
#include "Game.h"
#include "Debug.h"
#include "FontManager.h"
#include "Camera.h"

CSprites* CSprites::__instance = NULL;

CSprites* CSprites::GetInstance()
{
	if (__instance == NULL) __instance = new CSprites();
	return __instance;
}

// Registers a sprite using texture bounds in pixels; right and bottom are exclusive.
// For a new id, tex must be non-NULL and remain valid while the sprite is used.
// An existing id is left unchanged. Allocation failures propagate to the caller.
void CSprites::Add(int id, int left, int top, int right, int bottom, LPTEXTURE tex)
{
	if (sprites.find(id) != sprites.end())
	{
		DebugOut(L"[ERROR] Sprite Id %d was used, please change id!\n", id);
		return;
	}

	LPSPRITE s = new CGameSprite(id, left, top, right, bottom, tex);
	sprites[id] = s;
}

// Returns the stored sprite, owned by this collection and valid until Clear().
// Returns NULL for an unknown id without adding an entry.
LPSPRITE CSprites::Get(int id)
{
	auto it = sprites.find(id);
	if (it == sprites.end())
	{
		DebugOut(L"[ERROR] Sprite Id %d not found!\n", id);
		return NULL;
	}
	return it->second;
}

void CSprites::Clear()
{
	for (auto x : sprites)
	{
		LPSPRITE s = x.second;
		delete s;
	}
	sprites.clear();
}

namespace
{
	const int MAX_OUTLINE = 8;

	int RoundUp(int v, int m) { return ((v + m - 1) / m) * m; }

	// snap the top-left corner of the final quad to a whole pixel
	void SnapTopLeft(D3DXMATRIX& m)
	{
		float halfW = std::abs(m._11) / 2.0f;
		float halfH = std::abs(m._22) / 2.0f;
		float topLeftX = std::floor(m._41 - halfW);
		float topLeftY = std::floor(m._42 + halfH);
		m._41 = topLeftX + halfW;
		m._42 = topLeftY - halfH;
	}
}

CTextSprite::CTextSprite(const std::wstring& t, const TextStyle& s)
	: text(t), style(s), alpha(1.0f), cachedTexture(NULL), rtv(NULL),
	width(0), height(0), isDirty(true)
{
}

int CTextSprite::OutlineWidth() const
{
	if (!style.outline) return 0;
	int t = style.outlineThickness;
	if (t < 1) t = 1;
	if (t > MAX_OUTLINE) t = MAX_OUTLINE;
	return t;
}

void CTextSprite::ReleaseGPU()
{
	if (cachedTexture) { delete cachedTexture; cachedTexture = NULL; }   // releases texture + SRV
	if (rtv) { rtv->Release(); rtv = NULL; }
}

bool CTextSprite::CreateTarget(int w, int h)
{
	ReleaseGPU();

	if (w > D3D10_REQ_TEXTURE2D_U_OR_V_DIMENSION || h > D3D10_REQ_TEXTURE2D_U_OR_V_DIMENSION)
	{
		DebugOut(L"[ERROR] Text texture too large: %d x %d\n", w, h);
		return false;
	}

	ID3D10Device* device = CGame::GetInstance()->GetDirect3DDevice();

	D3D10_TEXTURE2D_DESC td;
	ZeroMemory(&td, sizeof(td));
	td.Width = w;
	td.Height = h;
	td.MipLevels = 1;
	td.ArraySize = 1;
	td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	td.SampleDesc.Count = 1;
	td.Usage = D3D10_USAGE_DEFAULT;
	td.BindFlags = D3D10_BIND_RENDER_TARGET | D3D10_BIND_SHADER_RESOURCE;

	ID3D10Texture2D* tex = NULL;
	ID3D10ShaderResourceView* srv = NULL;
	ID3D10RenderTargetView* rt = NULL;

	if (FAILED(device->CreateTexture2D(&td, NULL, &tex)))
	{
		DebugOut(L"[ERROR] CreateTexture2D failed for text (%d x %d)\n", w, h);
		return false;
	}

	if (FAILED(device->CreateShaderResourceView(tex, NULL, &srv)) ||
		FAILED(device->CreateRenderTargetView(tex, NULL, &rt)))
	{
		if (srv) srv->Release();
		if (rt) rt->Release();
		tex->Release();
		DebugOut(L"[ERROR] Create SRV/RTV failed for text\n");
		return false;
	}

	cachedTexture = new CTexture(tex, srv);
	rtv = rt;
	return true;
}

void CTextSprite::Bake()
{
	isDirty = false;

	CFontManager* fm = CFontManager::GetInstance();
	ID3DX10Font* font = fm->Get(style.face, style.size, style.weight, style.italic);
	ID3DX10Sprite* handler = fm->GetBakeHandler();
	ID3D10BlendState* bakeBlend = fm->GetBakeBlend();

	if (text.empty() || !font || !handler || !bakeBlend)
	{
		ReleaseGPU();
		width = height = 0;
		return;
	}

	//measure
	const UINT fmt = DT_NOCLIP | style.align | (style.maxWidth > 0 ? DT_WORDBREAK : 0);
	RECT rect = { 0, 0, style.maxWidth, 0 };
	font->DrawTextW(NULL, text.c_str(), -1, &rect, fmt | DT_CALCRECT, style.color);

	const int contentW = (style.maxWidth > 0) ? style.maxWidth : (rect.right - rect.left);
	const int contentH = rect.bottom - rect.top;
	const int pad = OutlineWidth();
	const int w = contentW + pad * 2;
	const int h = contentH + pad * 2;

	if (contentW <= 0 || contentH <= 0)
	{
		ReleaseGPU();
		width = height = 0;
		return;
	}

	//reuse the texture when it fits and is not wastefully large
	//sizes are rounded up so small text changes
	const int wantW = RoundUp(w, 32);
	const int wantH = RoundUp(h, 16);
	bool reuse = cachedTexture && rtv &&
		cachedTexture->getWidth() >= w && cachedTexture->getHeight() >= h &&
		cachedTexture->getWidth() <= wantW * 2 && cachedTexture->getHeight() <= wantH * 2;

	if (!reuse && !CreateTarget(wantW, wantH))
	{
		width = height = 0;
		return;
	}

	width = w;
	height = h;
	const int texW = cachedTexture->getWidth();
	const int texH = cachedTexture->getHeight();

	//save device state, bind our target
	ID3D10Device* device = CGame::GetInstance()->GetDirect3DDevice();

	ID3D10RenderTargetView* oldRTV = NULL;
	ID3D10DepthStencilView* oldDSV = NULL;
	device->OMGetRenderTargets(1, &oldRTV, &oldDSV);

	D3D10_VIEWPORT oldVp;
	UINT numVp = 1;
	device->RSGetViewports(&numVp, &oldVp);

	ID3D10BlendState* oldBlend = NULL;
	FLOAT oldFactor[4] = { 0, 0, 0, 0 };
	UINT oldMask = 0xffffffff;
	device->OMGetBlendState(&oldBlend, oldFactor, &oldMask);

	//the texture may still be bound as a shader resource from a previous draw
	ID3D10ShaderResourceView* nullSRV = NULL;
	device->PSSetShaderResources(0, 1, &nullSRV);

	D3D10_VIEWPORT vp = { 0, 0, (UINT)texW, (UINT)texH, 0.0f, 1.0f };
	device->RSSetViewports(1, &vp);
	device->OMSetRenderTargets(1, &rtv, NULL);

	const FLOAT factor[4] = { 0, 0, 0, 0 };
	device->OMSetBlendState(bakeBlend, factor, 0xffffffff);

	//clear to the text's own RGB with alpha 0.
	//Antialiased edge pixels then blend toward the same color instead of toward black,
	//so the texture holds correct straight alpha and does not get dark fringes.
	const D3DXCOLOR& base = style.outline ? style.outlineColor : style.color;
	FLOAT clearColor[4] = { base.r, base.g, base.b, 0.0f };
	device->ClearRenderTargetView(rtv, clearColor);

	//draw with the dedicated handler (top-left origin, Y down, matches DrawText coordinates)
	D3DXMATRIX proj;
	D3DXMatrixOrthoOffCenterLH(&proj, 0.0f, (float)texW, (float)texH, 0.0f, 0.0f, 10.0f);
	handler->SetProjectionTransform(&proj);

	handler->Begin(D3DX10_SPRITE_SAVE_STATE);

	RECT drawRect = { pad, pad, pad + contentW, pad + contentH };

	if (style.outline)
	{
		const int t = pad;
		for (int ox = -t; ox <= t; ox++)
		{
			for (int oy = -t; oy <= t; oy++)
			{
				if (ox * ox + oy * oy > t * t) continue;
				// shift the whole rect so center / right alignment stays consistent
				RECT r = { drawRect.left + ox, drawRect.top + oy, drawRect.right + ox, drawRect.bottom + oy };
				font->DrawTextW(handler, text.c_str(), -1, &r, fmt, style.outlineColor);
			}
		}
	}
	font->DrawTextW(handler, text.c_str(), -1, &drawRect, fmt, style.color);

	handler->End();

	//restore device state
	device->OMSetBlendState(oldBlend, oldFactor, oldMask);
	device->OMSetRenderTargets(1, &oldRTV, oldDSV);
	device->RSSetViewports(1, &oldVp);

	if (oldBlend) oldBlend->Release();
	if (oldRTV) oldRTV->Release();
	if (oldDSV) oldDSV->Release();
}

D3DX10_SPRITE CTextSprite::MakeSprite()
{
	D3DX10_SPRITE s;
	ZeroMemory(&s, sizeof(s));
	s.pTexture = cachedTexture->getShaderResourceView();
	s.TexCoord = D3DXVECTOR2(0.0f, 0.0f);
	// the texture can be larger than the text: sample only the used region
	s.TexSize = D3DXVECTOR2((float)width / cachedTexture->getWidth(),
		(float)height / cachedTexture->getHeight());
	s.TextureIndex = 0;
	s.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, alpha);
	return s;
}

void CTextSprite::DrawScreen(float x, float y)
{
	if (!cachedTexture || width <= 0 || height <= 0) return;

	CGame* g = CGame::GetInstance();
	D3DX10_SPRITE spriteToDraw = MakeSprite();

	float screenX = std::floor(x) + width / 2.0f;
	float screenY = (g->GetBackBufferHeight() - std::floor(y)) - height / 2.0f;

	D3DXMATRIX matTranslation, matScaling;
	D3DXMatrixTranslation(&matTranslation, screenX, screenY, 0.1f);
	D3DXMatrixScaling(&matScaling, (float)width, (float)height, 1.0f);

	spriteToDraw.matWorld = matScaling * matTranslation;
	g->GetSpriteHandler()->DrawSpritesBuffered(&spriteToDraw, 1);
}

void CTextSprite::DrawWorld(float x, float y)
{
	if (!cachedTexture || width <= 0 || height <= 0) return;

	CGame* g = CGame::GetInstance();
	D3DX10_SPRITE spriteToDraw = MakeSprite();

	float worldX = x + width / 2.0f;
	float worldY = (g->GetBackBufferHeight() - y) - height / 2.0f;

	D3DXMATRIX matTranslation, matScaling;
	D3DXMatrixTranslation(&matTranslation, worldX, worldY, 0.1f);
	D3DXMatrixScaling(&matScaling, (float)width, (float)height, 1.0f);

	D3DXMATRIX finalMatrix = matScaling * matTranslation * CCamera::GetInstance()->GetTransformMatrix();
	SnapTopLeft(finalMatrix);

	spriteToDraw.matWorld = finalMatrix;
	g->GetSpriteHandler()->DrawSpritesBuffered(&spriteToDraw, 1);
}