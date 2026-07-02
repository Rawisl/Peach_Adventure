#include"pch.h"
#include "GameSprite.h"
#include "Camera.h"
#include "Game.h"

CGameSprite::CGameSprite(int id, int left, int top, int right, int bottom, LPTEXTURE tex)
{
	this->id = id;
	this->left = left;
	this->top = top;
	this->right = right;
	this->bottom = bottom;
	this->texture = tex;

	float texWidth = (float)tex->getWidth();
	float texHeight = (float)tex->getHeight();

	// Set the sprite’s shader resource view
	sprite.pTexture = tex->getShaderResourceView();

	// top-left location in U,V coords
	sprite.TexCoord.x = this->left / texWidth;
	sprite.TexCoord.y = this->top / texHeight;

	this->spriteWidth = (this->right - this->left + 1);
	this->spriteHeight = (this->bottom - this->top + 1);

	// Determine the texture size in U,V coords
	sprite.TexSize.x = spriteWidth / texWidth;
	sprite.TexSize.y = spriteHeight / texHeight;

	// The color to apply to this sprite, full color applies white.
	sprite.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);

	// Set the texture index. Single textures will use 0
	sprite.TextureIndex = 0;

}

void CGameSprite::Draw(float x, float y, float cx, float cy, int flipFlag)
{
	CGame* g = CGame::GetInstance();
	D3DX10_SPRITE spriteToDraw = this->sprite;

	// Xử lý Lật Ngang (Flip X - cờ là 1 hoặc 3)
	if (flipFlag == 1 || flipFlag == 3)
	{
		spriteToDraw.TexCoord.x = this->sprite.TexCoord.x + this->sprite.TexSize.x;
		spriteToDraw.TexSize.x = -this->sprite.TexSize.x;
	}

	// Xử lý Lật Dọc (Flip Y - cờ là 2 hoặc 3)
	if (flipFlag == 2 || flipFlag == 3)
	{
		spriteToDraw.TexCoord.y = this->sprite.TexCoord.y + this->sprite.TexSize.y;
		spriteToDraw.TexSize.y = -this->sprite.TexSize.y;
	}

	float pivotX = this->spriteWidth / 2.0f;
	float pivotY = this->spriteHeight / 2.0f;

	float screen_x = x - cx;
	float screen_y = y - cy;

	float rawLeft = screen_x - pivotX;
	float rawTop = (g->GetBackBufferHeight() - screen_y) - pivotY;

	float snapLeft = floor(rawLeft);
	float snapTop = floor(rawTop);

	float newCenterX = snapLeft + pivotX;
	float newCenterY = snapTop + pivotY;

	D3DXMATRIX matTranslation;
	D3DXMatrixTranslation(&matTranslation, newCenterX, newCenterY, 0.1f);

	D3DXMATRIX matScaling;
	D3DXMatrixScaling(&matScaling, (float)this->spriteWidth, (float)this->spriteHeight, 1.0f);

	spriteToDraw.matWorld = (matScaling * matTranslation);

	g->GetSpriteHandler()->DrawSpritesImmediate(&spriteToDraw, 1, 0, 0);
}