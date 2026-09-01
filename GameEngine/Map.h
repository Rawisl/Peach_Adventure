#pragma once
#include <vector>
#include <string>
#include "Layer.h"

//storing raw data of objects/collisions
struct EntityConfig
{
	std::string id;
	float x;
	float y;
	int width;
	int height;
};

class CMap
{
private:
	std::vector<LPLAYER> layers;
	std::vector<EntityConfig> entities;
	int mapWidth;
	int mapHeight;

public:
	CMap() {}

	// texBaseId: the base anchor ID for tiles. For example, if set to 2000 and the JSON yields tile 14, the actual ID will be 2014
	void LoadMap(const std::string& filePath, int texBaseId);

	void Render(CCamera* cam);

	std::vector<EntityConfig> GetEntities() { return entities; }

	int GetMapWidth() { return mapWidth; }
	int GetMapHeight() { return mapHeight; }

	~CMap();
};

typedef CMap* LPMAP;