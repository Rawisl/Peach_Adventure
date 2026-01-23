#include "GameSprite.h"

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

	int spriteWidth = (this->right - this->left + 1);
	int spriteHeight = (this->bottom - this->top + 1);

	// Determine the texture size in U,V coords
	sprite.TexSize.x = spriteWidth / texWidth;
	sprite.TexSize.y = spriteHeight / texHeight;

	// The color to apply to this sprite, full color applies white.
	sprite.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);

	// Set the texture index. Single textures will use 0
	sprite.TextureIndex = 0;

	D3DXMatrixScaling(&this->matScaling, (FLOAT)spriteWidth, (FLOAT)spriteHeight, 1.0f); //để kích thước mặc định bằng với sprite
}

void CGameSprite::Draw(float x, float y)
{
	CGame* g = CGame::GetInstance();

	D3DXMATRIX matTranslation;
	D3DXMatrixTranslation(&matTranslation, x, (g->GetBackBufferHeight() - y), 0.1f);
	this->sprite.matWorld = (this->matScaling * matTranslation); //đúng ra là có Scaling * Translation * Rotation mà trong bản game này thì không dùng rotation làm gì

	g->GetSpriteHandler()->DrawSpritesImmediate(&sprite, 1, 0, 0);
}

