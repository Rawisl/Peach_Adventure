#pragma once
#include <d3d10.h>
#include <d3dx10.h>
//
// Warpper class to simplify texture manipulation. See also CGame::LoadTexture
//
class CTexture
{
protected:
	ID3D10Texture2D* _tex;
	ID3D10ShaderResourceView* _rsview; 	//SRV is a required pipeline binding for sprite handler render sprite batch
	int _width;
	int _height;
public:
	CTexture();

	// Takes ownership of non-NULL COM pointers and reads dimensions when both are valid.
	// Dimensions remain -1 if either pointer is NULL.
	CTexture(ID3D10Texture2D* tex, ID3D10ShaderResourceView* rsview);

	ID3D10ShaderResourceView* getShaderResourceView() { return this->_rsview; }

	int getWidth() { return this->_width; }
	int getHeight() { return this->_height; }

	//prevent VRAM leaks on CPU
	~CTexture()
	{
		if (_rsview != NULL) this->_rsview->Release();
		if (_tex != NULL) this->_tex->Release();
	}

	CTexture(const CTexture&) = delete;
	CTexture& operator=(const CTexture&) = delete;
};

typedef CTexture* LPTEXTURE;