#include "pch.h"
#include "Layer.h"
#include "Game.h"
#include <cmath>
#include <algorithm>

//pre-allocates a contiguous 1D array to maximize CPU cache locality for fast indexing
CLayer::CLayer(int cols, int rows)
{
	this->cols = cols;
	this->rows = rows;
	isVisible = true;

	if (cols <= 0 || rows <= 0)
	{
		DebugOut(L"[ERROR] Invalid CLayer dimensions: Cols=%d, Rows=%d\n", cols, rows);
	}

	MapTile emptyTile = { 0, 0.0f, 0.0f, 0, true };
	tileGrid.assign(cols * rows, emptyTile);
}

void CLayer::AddTile(int spriteId, float x, float y, int flipFlag, int col, int row)
{
	if (col < 0 || col >= cols || row < 0 || row >= rows) return;

	int index = row * cols + col;
	tileGrid[index].spriteId = spriteId;
	tileGrid[index].x = x;
	tileGrid[index].y = y;
	tileGrid[index].flipFlag = flipFlag;
	tileGrid[index].isEmpty = false;
}

//calculates camera frustum bounds in tile units with a 1-tile margin to eliminate pop-in artifacts
void CLayer::Render(CCamera* cam)
{
	if (!isVisible) return;

	CSprites* sprites = CSprites::GetInstance();
	CGame* game = CGame::GetInstance();

	//culling
	float cx = cam->GetCamX();
	float cy = cam->GetCamY();

	//how much of the world is visible (screen size / zoom)
	int screenW = (int)std::ceil(cam->GetViewWidth());
	int screenH = (int)std::ceil(cam->GetViewHeight());

	int startCol = std::floor(cx / TILE_SIZE) - 1;
	int endCol = std::floor((cx + screenW) / TILE_SIZE) + 1;
	int startRow = std::floor(cy / TILE_SIZE) - 1;
	int endRow = std::floor((cy + screenH) / TILE_SIZE) + 1;

	//clamp to prevent access violations when the camera's at the map edges
	startCol = (std::max)(0, startCol);
	endCol = (std::min)(cols - 1, endCol);
	startRow = (std::max)(0, startRow);
	endRow = (std::min)(rows - 1, endRow);

	for (int r = startRow; r <= endRow; r++)
	{
		for (int c = startCol; c <= endCol; c++)
		{
			int index = r * cols + c;
			MapTile& tile = tileGrid[index];

			if (!tile.isEmpty)
			{
				LPSPRITE sprite = sprites->Get(tile.spriteId);
				if (sprite != NULL)
				{
					sprite->Draw(tile.x, tile.y, cx, cy, tile.flipFlag);
				}
			}
		}
	}
}

CLayer::~CLayer()
{
	tileGrid.clear();
}