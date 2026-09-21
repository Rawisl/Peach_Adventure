#include "pch.h"
#include "FontManager.h"
#include "Game.h"
#include "Debug.h"

CFontManager* CFontManager::__instance = NULL;

CFontManager* CFontManager::GetInstance()
{
	if (__instance == NULL) __instance = new CFontManager();
	return __instance;
}

ID3DX10Font* CFontManager::Get(const std::wstring& face, int size, int weight, bool italic)
{
	FontKey key{ face, size, weight, italic };
	auto it = fonts.find(key);
	if (it != fonts.end()) return it->second;

	D3DX10_FONT_DESC desc;
	ZeroMemory(&desc, sizeof(desc));
	desc.Height = size;
	desc.Weight = weight;
	desc.MipLevels = 1;
	desc.Italic = italic ? TRUE : FALSE;
	desc.CharSet = DEFAULT_CHARSET;
	desc.OutputPrecision = OUT_DEFAULT_PRECIS;
	desc.Quality = ANTIALIASED_QUALITY;
	desc.PitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	wcsncpy_s(desc.FaceName, LF_FACESIZE, face.c_str(), _TRUNCATE);

	ID3DX10Font* font = NULL;
	HRESULT hr = D3DX10CreateFontIndirect(CGame::GetInstance()->GetDirect3DDevice(), &desc, &font);
	if (FAILED(hr) || font == NULL)
	{
		DebugOut(L"[ERROR] CreateFont failed: %s, size %d\n", face.c_str(), size);
		return NULL;
	}

	fonts[key] = font;
	return font;
}

ID3DX10Sprite* CFontManager::GetBakeHandler()
{
	if (bakeHandler == NULL)
	{
		HRESULT hr = D3DX10CreateSprite(CGame::GetInstance()->GetDirect3DDevice(), 0, &bakeHandler);
		if (FAILED(hr))
		{
			DebugOut(L"[ERROR] Create bake sprite handler failed\n");
			bakeHandler = NULL;
		}
	}
	return bakeHandler;
}

ID3D10BlendState* CFontManager::GetBakeBlend()
{
	if (bakeBlend == NULL)
	{
		// color: normal alpha blend. alpha: accumulate coverage (src + dst * (1 - src)),
		// so the baked texture ends up with correct straight alpha.
		D3D10_BLEND_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.BlendEnable[0] = TRUE;
		bd.SrcBlend = D3D10_BLEND_SRC_ALPHA;
		bd.DestBlend = D3D10_BLEND_INV_SRC_ALPHA;
		bd.BlendOp = D3D10_BLEND_OP_ADD;
		bd.SrcBlendAlpha = D3D10_BLEND_ONE;
		bd.DestBlendAlpha = D3D10_BLEND_INV_SRC_ALPHA;
		bd.BlendOpAlpha = D3D10_BLEND_OP_ADD;
		bd.RenderTargetWriteMask[0] = D3D10_COLOR_WRITE_ENABLE_ALL;

		HRESULT hr = CGame::GetInstance()->GetDirect3DDevice()->CreateBlendState(&bd, &bakeBlend);
		if (FAILED(hr))
		{
			DebugOut(L"[ERROR] Create bake blend state failed\n");
			bakeBlend = NULL;
		}
	}
	return bakeBlend;
}

void CFontManager::Clear()
{
	for (auto& kv : fonts) kv.second->Release();
	fonts.clear();

	if (bakeHandler) { bakeHandler->Release(); bakeHandler = NULL; }
	if (bakeBlend) { bakeBlend->Release(); bakeBlend = NULL; }
}