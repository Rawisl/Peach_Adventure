#include "GameSprite.h"

GameSprite::GameSprite()
{
	pTexture = NULL;
	Width = 0;
	Height = 0;
}

GameSprite::~GameSprite()
{
	if (pTexture)
		pTexture->Release(); //tồn tại dữ liệu ảnh thì phải giải phóng
}


	//// Setup sprite cơ bản
	//SpriteInfo.pTexture = pTexture;
	//SpriteInfo.TexCoord.x = 0.0f; // Cắt từ góc 0
	//SpriteInfo.TexCoord.y = 0.0f;
	//SpriteInfo.TexSize.x = 1.0f;  // Lấy hết ảnh
	//SpriteInfo.TexSize.y = 1.0f;
	//SpriteInfo.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f); // Giữ nguyên màu

void GameSprite::Draw(ID3DX10Sprite* SpriteObject, float x, float y)
{
	if (SpriteObject && pTexture)
	{
		//Tạo ma trận dịch chuyển đến vị trí x, y
		D3DXMATRIX matProjection;

		//DirectX 10 vẽ từ tâm hoặc góc tùy setup, nhưng công thức này sẽ đưa ảnh đến đúng tọa độ x,y pixel
		D3DXMatrixTranslation(&matProjection, x, y, 0.1f);

		//Áp dụng ma trận vào sprite
		SpriteInfo.matWorld = matProjection;

		//Vẽ ngay lập tức
		SpriteObject->DrawSpritesImmediate(&SpriteInfo, 1, 0, 0);
	}
}