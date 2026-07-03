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

	int spriteWidth;
	int spriteHeight;

	LPTEXTURE texture;
	D3DX10_SPRITE sprite;
public:
	CGameSprite(int id, int left, int top, int right, int bottom, LPTEXTURE tex);

	// Hàm vẽ cho World Space
	void Draw(float x, float y, float cx, float cy, int flipFlag);

	// Hàm vẽ cho Screen Space dành riêng cho UI
	void Draw(float x, float y, int flipFlag = 0);
};

typedef CGameSprite* LPSPRITE;