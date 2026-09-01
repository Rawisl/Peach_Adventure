#pragma once
#include <vector>
#include "GameSprites.h"
#include "Camera.h"

//default tile size
#define TILE_SIZE 16.0f 

struct MapTile
{
	int spriteId;
	float x;
	float y;
	int flipFlag;
	bool isEmpty;
};

class CLayer
{
private:
	std::vector<MapTile> tileGrid;
	int cols;
	int rows;
	bool isVisible;

public:
	CLayer(int cols, int rows);

	void AddTile(int spriteId, float x, float y, int flipFlag, int col, int row);

	void SetVisible(bool visible) { this->isVisible = visible; }
	bool GetVisible() { return isVisible; }

	void Render(CCamera* cam);

	~CLayer();
};

typedef CLayer* LPLAYER;