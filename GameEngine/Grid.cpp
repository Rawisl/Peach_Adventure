#include "pch.h"
#include "Grid.h"
#include <cmath>
#include <algorithm>
#include "Debug.h"

CGrid::CGrid(int mapWidth, int mapHeight)
{
	//calculate required column and row counts to fully enclose the map area
	this->cols = std::ceil(mapWidth / GRID_CELL_SIZE);
	this->rows = std::ceil(mapHeight / GRID_CELL_SIZE);
	if (cols <= 0 || rows <= 0)
	{
		DebugOut(L"[ERROR] Invalid Grid dimensions: Cols=%d, Rows=%d\n", cols, rows);
	}

	cells.resize(this->cols * this->rows);

	//reserve bucket count for the query scratchpad to prevent hash table rehashing at runtime
	querySet.reserve(200);
}

void CGrid::Insert(CGameObject* obj)
{
	if (obj == NULL) return;

	float l, t, r, b;
	obj->GetBoundingBox(l, t, r, b);

	//convert world space coordinates to discrete cell indices
	int startCol = std::floor(l / GRID_CELL_SIZE);
	int endCol = std::floor(r / GRID_CELL_SIZE);
	int startRow = std::floor(t / GRID_CELL_SIZE);
	int endRow = std::floor(b / GRID_CELL_SIZE);
	
	//prevent out-of-bounds array access
	startCol = (std::max)(0, startCol);
	endCol = (std::min)(cols - 1, endCol);
	startRow = (std::max)(0, startRow);
	endRow = (std::min)(rows - 1, endRow);

	for (int row = startRow; row <= endRow; row++)
	{
		for (int col = startCol; col <= endCol; col++)
		{
			//flatten 2D -> 1D
			int index = row * cols + col;
			cells[index].push_back(obj);
		}
	}

	if ((endCol - startCol) > 5 || (endRow - startRow) > 5)
	{
		DebugOut(L"[WARNING] Object inserted into unusually large grid area: [%d,%d] to [%d,%d]\n",
			startCol, startRow, endCol, endRow);
	}
}

void CGrid::GetObjectsInSweptArea(float left, float top, float right, float bottom, float dx, float dy, std::vector<LPGAMEOBJECT>& result)
{
	//construct the expanded swept axis-aligned bounding box enclosing initial position and displacement
	float swept_left = dx > 0 ? left : left + dx;
	float swept_top = dy > 0 ? top : top + dy;
	float swept_right = dx > 0 ? right + dx : right;
	float swept_bottom = dy > 0 ? bottom + dy : bottom;

	//epsilon offset to prevent missing edge-aligned collisions across cell borders
	const float GRID_EPSILON = 1.0f;

	int startCol = std::floor((swept_left - GRID_EPSILON) / GRID_CELL_SIZE);
	int endCol = std::floor((swept_right + GRID_EPSILON) / GRID_CELL_SIZE);
	int startRow = std::floor((swept_top - GRID_EPSILON) / GRID_CELL_SIZE);
	int endRow = std::floor((swept_bottom + GRID_EPSILON) / GRID_CELL_SIZE);

	startCol = (std::max)(0, startCol);
	endCol = (std::min)(cols - 1, endCol);
	startRow = (std::max)(0, startRow);
	endRow = (std::min)(rows - 1, endRow);

	querySet.clear();

	//collect objects and filter duplicate references across multiple cells
	for (int row = startRow; row <= endRow; row++)
	{
		for (int col = startCol; col <= endCol; col++)
		{
			int index = row * cols + col;
			for (CGameObject* obj : cells[index])
			{
				if (!obj->IsDeleted())
				{
					querySet.insert(obj);
				}
			}
		}
	}

	result.assign(querySet.begin(), querySet.end());
}

void CGrid::GetObjectsInCamera(float cam_x, float cam_y, int cam_w, int cam_h, std::vector<LPGAMEOBJECT>& result)
{
	//expand viewport bounds by 1 cell margin to eliminate edge pop-in artifacts
	int startCol = std::floor(cam_x / GRID_CELL_SIZE) - 1;
	int endCol = std::floor((cam_x + cam_w) / GRID_CELL_SIZE) + 1;
	int startRow = std::floor(cam_y / GRID_CELL_SIZE) - 1;
	int endRow = std::floor((cam_y + cam_h) / GRID_CELL_SIZE) + 1;

	startCol = (std::max)(0, startCol);
	endCol = (std::min)(cols - 1, endCol);
	startRow = (std::max)(0, startRow);
	endRow = (std::min)(rows - 1, endRow);

	querySet.clear();

	for (int row = startRow; row <= endRow; row++)
	{
		for (int col = startCol; col <= endCol; col++)
		{
			int index = row * cols + col;
			for (CGameObject* obj : cells[index])
			{
				if (!obj->IsDeleted())
				{
					querySet.insert(obj);
				}
			}
		}
	}
	result.assign(querySet.begin(), querySet.end());
}

void CGrid::PurgeDeletedObjects()
{
	//remove invalid entity pointers from each cell bucket using the erase-remove idiom
	for (auto& cell : cells)
	{
		cell.erase(
			std::remove_if(cell.begin(), cell.end(),
				[](CGameObject* obj) { return obj->IsDeleted(); }),
			cell.end()
		);
	}
}

void CGrid::Clear()
{
	for (auto& cell : cells)
	{
		cell.clear();
	}
}