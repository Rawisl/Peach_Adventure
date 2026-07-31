#include "pch.h"
#include "GameSprite.h"
#include "Camera.h"
#include "Game.h"

CGameSprite::CGameSprite(std::string id, int left, int top, int right, int bottom, LPTEXTURE tex)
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

void CGameSprite::Draw(float x, float y, float cx, float cy, int flipFlag)
{
	CGame* g = CGame::GetInstance();
	D3DX10_SPRITE spriteToDraw = this->sprite;

	// Xử lý lật ảnh qua tọa độ UV (Chuẩn kiến trúc D3D10 cho 2D Sprite, không dính lỗi Culling)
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

	// Tính toán điểm neo tâm
	float pivotX = this->spriteWidth / 2.0f;
	float pivotY = this->spriteHeight / 2.0f;

	// Chuyển đổi tọa độ World sang Screen
	float screen_x = x - cx;
	float screen_y = y - cy;
	float rawLeft = screen_x - pivotX;
	float rawTop = (g->GetBackBufferHeight() - screen_y) - pivotY;

	// Ép kiểu nguyên để chống vỡ hình (Pixel Snapping)
	float snapLeft = floor(rawLeft);
	float snapTop = floor(rawTop);
	float newCenterX = snapLeft + pivotX;
	float newCenterY = snapTop + pivotY;

	// Dịch chuyển ma trận tới vị trí cần vẽ
	D3DXMATRIX matTranslation;
	D3DXMatrixTranslation(&matTranslation, newCenterX, newCenterY, 0.1f);

	D3DXMATRIX matScaling;
	D3DXMatrixScaling(&matScaling, (float)this->spriteWidth, (float)this->spriteHeight, 1.0f);

	// Áp dụng ma trận biến đổi
	spriteToDraw.matWorld = (matScaling * matTranslation);

	g->GetSpriteHandler()->DrawSpritesImmediate(&spriteToDraw, 1, 0, 0);
}

void CGameSprite::Draw(float x, float y, int flipFlag)
{
	// Tái sử dụng hàm Draw gốc với tọa độ camera nội bộ được ép về 0
	this->Draw(x, y, 0.0f, 0.0f, flipFlag);
}