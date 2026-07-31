#include "pch.h"
#include "Layer.h"
#include "Game.h"

CLayer::CLayer()
{
	isVisible = true;
}

void CLayer::AddTile(std::string spriteId, float x, float y, int flipFlag)
{
	MapTile tile;
	tile.spriteId = spriteId;
	tile.x = x;
	tile.y = y;
	tile.flipFlag = flipFlag;

	tiles.push_back(tile);
}

void CLayer::Render(CCamera* cam)
{
	if (!isVisible) return;

	CSprites* sprites = CSprites::GetInstance();

	float cx = cam->GetCamX();
	float cy = cam->GetCamY();

	// Tối ưu hóa sơ bộ: Nếu sau này cần Culling không vẽ những gạch ngoài màn hình
	// thì chèn logic kiểm tra x, y so với cx, cy ở ngay trong vòng lặp này.
	for (size_t i = 0; i < tiles.size(); i++)
	{
		LPSPRITE sprite = sprites->Get(tiles[i].spriteId);
		if (sprite != NULL)
		{
			sprite->Draw(tiles[i].x, tiles[i].y, cx, cy, tiles[i].flipFlag);
		}
	}
}

CLayer::~CLayer()
{
	tiles.clear();
}