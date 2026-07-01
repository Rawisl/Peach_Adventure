#include"pch.h"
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

void CGameSprite::Draw(float x, float y, int nx)
{
	CGame* g = CGame::GetInstance();

	//tạo bản sao cục bộ của sprite để sau khi out hàm thì tự xóa, thao tác trên bản sao này ko ảnh hưởng đến sprite
	D3DX10_SPRITE spriteToDraw = this->sprite;

	//xử lý lật UV. Dời điểm bắt đầu cắt sang mép phải, cho độ rộng thành số âm để vẽ ngược từ phải sang trái
	if (nx < 0)
	{
		spriteToDraw.TexCoord.x = this->sprite.TexCoord.x + this->sprite.TexSize.x;
		spriteToDraw.TexSize.x = -this->sprite.TexSize.x;
	}

	//tính ma trận tọa độ
	// 1. Tính một nửa kích thước (Bán kính)
	float pivotX = this->spriteWidth / 2.0f;
	float pivotY = this->spriteHeight / 2.0f;

	// 2. Tính tọa độ CẠNH TRÁI và CẠNH TRÊN (Raw)
	// (Đây là vị trí thực sự mà pixel đầu tiên được vẽ)
	float rawLeft = x - pivotX;
	float rawTop = (g->GetBackBufferHeight() - y) - pivotY;

	// 3. LÀM TRÒN CẠNH (Snap to Pixel Grid)
	// Bắt buộc cạnh trái phải nằm ở số nguyên (ví dụ 89.5 -> 89.0 hoặc 90.0)
	float snapLeft = floor(rawLeft);
	float snapTop = floor(rawTop);

	// 4. TÍNH LẠI TÂM MỚI TỪ CẠNH ĐÃ LÀM TRÒN
	// Dịch ngược lại để lấy tâm vẽ
	float newCenterX = snapLeft + pivotX;
	float newCenterY = snapTop + pivotY;

	// 5. Tạo ma trận từ TÂM MỚI này
	D3DXMATRIX matTranslation;
	D3DXMatrixTranslation(&matTranslation, newCenterX, newCenterY, 0.1f);

	//D3DXMATRIX matTranslation;
	//D3DXMatrixTranslation(&matTranslation, x, (g->GetBackBufferHeight() - y), 0.1f);

	// matScaling bây giờ mặc định là (width, height) dương, lấy từ sprite gốc
	D3DXMATRIX matScaling;
	D3DXMatrixScaling(&matScaling, (float)this->spriteWidth, (float)this->spriteHeight, 1.0f);

	//cập nhật lại ma trận cho bản sao
	spriteToDraw.matWorld = (matScaling * matTranslation);

	//vẽ bản sao ra màn hình
	g->GetSpriteHandler()->DrawSpritesImmediate(&spriteToDraw, 1, 0, 0);
}

