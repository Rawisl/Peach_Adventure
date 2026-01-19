#pragma once
#include <d3d10.h>
#include <d3dx10.h>
#include "Debug.h"
class GameSprite
{
private:
	//chứa dữ liệu ảnh thực tế (VRAM)
	ID3D10ShaderResourceView* pTexture;

	//struct chứa thông tin để vẽ (Tọa độ cắt ảnh, màu sắc...)
	D3DX10_SPRITE SpriteInfo;

	//kích thước ảnh gốc để làm collision
	float Width;
	float Height;
public:
	GameSprite();
	~GameSprite();

	// Hàm 1: Nạp ảnh từ Resource ID (Ví dụ IDB_PEACH)
	// Cần pDevice để xin cấp phát bộ nhớ GPU
	HRESULT Load(ID3D10Device* pDevice, int ResourceID);

	// Hàm 2: Vẽ ảnh lên màn hình
	// Cần spriteObject (cọ vẽ) và tọa độ X, Y muốn vẽ
	void Draw(ID3DX10Sprite* SpriteObject, float x, float y);

	float getWidth() { return Width; }
	float getHeight() { return Height; }
};

