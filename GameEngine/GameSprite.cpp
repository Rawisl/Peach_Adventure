#include "pch.h"
#include "GameSprite.h"
#include "Camera.h"
#include "Game.h"
#include <cmath> 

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

	sprite.pTexture = tex->getShaderResourceView();

	sprite.TexCoord.x = this->left / texWidth;
	sprite.TexCoord.y = this->top / texHeight;

	this->spriteWidth = (this->right - this->left);
	this->spriteHeight = (this->bottom - this->top);

	sprite.TexSize.x = spriteWidth / texWidth;
	sprite.TexSize.y = spriteHeight / texHeight;

	sprite.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
	sprite.TextureIndex = 0;
}

//render world-space entities with camera transformation and subpixel snapping
//fix the character's pixel bleeding issue when moving to decimal coordinates
void CGameSprite::Draw(float x, float y, float cx, float cy, int flipFlag)
{
	CGame* g = CGame::GetInstance();
	D3DX10_SPRITE spriteToDraw = this->sprite;

	//flips the sprite horizontally or vertically by offsetting UV origin and negating UV scale
	if (flipFlag == 1 || flipFlag == 3)
	{
		spriteToDraw.TexCoord.x = this->sprite.TexCoord.x + this->sprite.TexSize.x;
		spriteToDraw.TexSize.x = -this->sprite.TexSize.x;
	}

	if (flipFlag == 2 || flipFlag == 3)
	{
		spriteToDraw.TexCoord.y = this->sprite.TexCoord.y + this->sprite.TexSize.y;
		spriteToDraw.TexSize.y = -this->sprite.TexSize.y;
	}

	//pivot to center
	float pivotX = this->spriteWidth / 2.0f;
	float pivotY = this->spriteHeight / 2.0f;

	float worldX = x + pivotX;
	float worldY = (g->GetBackBufferHeight() - y) - pivotY;

	D3DXMATRIX matTranslation;
	D3DXMatrixTranslation(&matTranslation, worldX, worldY, 0.1f);

	D3DXMATRIX matScaling;
	D3DXMatrixScaling(&matScaling, (float)this->spriteWidth, (float)this->spriteHeight, 1.0f);

	D3DXMATRIX matObject = matScaling * matTranslation;

	CCamera* cam = CCamera::GetInstance();
	D3DXMATRIX matCam = cam->GetTransformMatrix();

	D3DXMATRIX finalMatrix = matObject * matCam;

	//TOP-LEFT PIXEL SNAPPING
	float screenHalfWidth = std::abs(finalMatrix._11) / 2.0f;
	float screenHalfHeight = std::abs(finalMatrix._22) / 2.0f;

	//the Y-axis of D3DXMatrixOrthoOffCenterLH points upward
	float topLeftX = finalMatrix._41 - screenHalfWidth;
	float topLeftY = finalMatrix._42 + screenHalfHeight;

	//truncate decimals at the top-left corner
	topLeftX = std::floor(topLeftX);
	topLeftY = std::floor(topLeftY);

	//return new center coords
	finalMatrix._41 = topLeftX + screenHalfWidth;
	finalMatrix._42 = topLeftY - screenHalfHeight;

	spriteToDraw.matWorld = finalMatrix;

	//MUST USE BUFFERED TO PRESERVE THE SCENE'S POINT SAMPLER
	g->GetSpriteHandler()->DrawSpritesBuffered(&spriteToDraw, 1);
}

void CGameSprite::Draw(float x, float y, int flipFlag)
{
	CGame* g = CGame::GetInstance();
	D3DX10_SPRITE spriteToDraw = this->sprite;

	if (flipFlag == 1 || flipFlag == 3)
	{
		spriteToDraw.TexCoord.x = this->sprite.TexCoord.x + this->sprite.TexSize.x;
		spriteToDraw.TexSize.x = -this->sprite.TexSize.x;
	}
	if (flipFlag == 2 || flipFlag == 3)
	{
		spriteToDraw.TexCoord.y = this->sprite.TexCoord.y + this->sprite.TexSize.y;
		spriteToDraw.TexSize.y = -this->sprite.TexSize.y;
	}

	float pivotX = this->spriteWidth / 2.0f;
	float pivotY = this->spriteHeight / 2.0f;

	// UI X,Y are already top-left by default, can floor them directly
	float snappedX = std::floor(x);
	float snappedY = std::floor(y);

	float screenX = snappedX + pivotX;
	float screenY = (g->GetBackBufferHeight() - snappedY) - pivotY;

	D3DXMATRIX matTranslation;
	D3DXMatrixTranslation(&matTranslation, screenX, screenY, 0.1f);

	D3DXMATRIX matScaling;
	D3DXMatrixScaling(&matScaling, (float)this->spriteWidth, (float)this->spriteHeight, 1.0f);

	spriteToDraw.matWorld = matScaling * matTranslation;

	g->GetSpriteHandler()->DrawSpritesBuffered(&spriteToDraw, 1);
}