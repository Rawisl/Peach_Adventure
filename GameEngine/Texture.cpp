#include"pch.h"
#include "Texture.h"
#include "Debug.h"
CTexture::CTexture()
{
	_tex = NULL;
	_rsview = NULL;
	_width = -1;
	_height = -1;
}

CTexture::CTexture(ID3D10Texture2D* tex, ID3D10ShaderResourceView* rsview)
	: _tex(tex), _rsview(rsview), _width(-1), _height(-1)
{
	if (tex == NULL || rsview == NULL)
	{
		DebugOut(L"[ERROR] Failed to initialize CTexture: DirectX COM pointer is NULL\n");
		return;
	}
	D3D10_TEXTURE2D_DESC desc;
	tex->GetDesc(&desc);
	_width = desc.Width;
	_height = desc.Height;
}
