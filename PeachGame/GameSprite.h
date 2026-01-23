#pragma once
#include <d3d10.h>
#include <d3dx10.h>
#include "Debug.h"
#include "Texture.h"
class CGameSprite
{
private:
	int id;				// Sprite ID in the sprite database

	int left;
	int top;
	int right;
	int bottom;

	LPTEXTURE texture;
	D3DX10_SPRITE sprite;
	D3DXMATRIX matScaling;
public:
	CGameSprite(int id, int left, int top, int right, int bottom, LPTEXTURE tex);

	void Draw(float x, float y);
};

typedef CGameSprite* LPSPRITE;