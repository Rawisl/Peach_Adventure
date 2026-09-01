#pragma once
#include <vector>
#include <unordered_set>
#include "GameObject.h"

//dimension of a single spatial partition cell in world space pixels
#define GRID_CELL_SIZE 64.0f

/*
	Simple Spatial Partitioning
*/
class CGrid
{
private:
	int cols;
	int rows;

	//flattened 1D array representing 2D grid cells for optimal cache locality
	std::vector<std::vector<CGameObject*>> cells;

	//reusable query buffer to deduplicate multi-cell objects without per-frame heap allocations
	std::unordered_set<CGameObject*> querySet;

public:
	CGrid(int mapWidth, int mapHeight);
	~CGrid() { Clear(); }

	void Insert(CGameObject* obj);
	void GetObjectsInSweptArea(float left, float top, float right, float bottom, float dx, float dy, std::vector<LPGAMEOBJECT>& result);
	void GetObjectsInCamera(float cam_x, float cam_y, int cam_w, int cam_h, std::vector<LPGAMEOBJECT>& result);

	void PurgeDeletedObjects();
	void Clear();
};