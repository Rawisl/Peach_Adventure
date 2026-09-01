#pragma once
#include <vector>
#include <memory>
#include "GameObject.h"
#include "Camera.h"
#include "Map.h"
#include "Grid.h"

class CObjectManager
{
private:
	//use unique_ptr to automatically free RAM when an object is removed
	std::vector<std::unique_ptr<CGameObject>> objects;
	CGameObject* player;
	//spatial grid to quickly find static objects
	CGrid* grid;

public:
	CObjectManager() {
		player = NULL;
		grid = NULL;
	}

	~CObjectManager() {
		if (grid != NULL) delete grid;
	}

	//creates the grid after we know the map size
	void InitGrid(int mapWidth, int mapHeight);

	void AddObject(std::unique_ptr<CGameObject> obj);
	void SetPlayer(CGameObject* p) { player = p; }
	CGameObject* GetPlayer() { return player; }

	void Update(DWORD dt, CCamera* cam, CMap* gameMap);
	void Render(CCamera* cam);
	void Clear();
};