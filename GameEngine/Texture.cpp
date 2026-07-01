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
{
	this->_tex = tex;
	this->_rsview = rsview;

	D3D10_TEXTURE2D_DESC desc;
	this->_tex->GetDesc(&desc); //Hàm Get Description để lấy width và height của texture
	this->_width = desc.Width;
	this->_height = desc.Height;
}

