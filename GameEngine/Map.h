#pragma once
#include <vector>
#include <string>
#include "Layer.h"
#include "Texture.h"

//storing raw data of objects/collisions
struct EntityConfig
{
	std::string id;
	float x;
	float y;
	int width;
	int height;
};

//how a tileset image is sliced into tiles; read from the LDtk file (defs.tilesets[0]) instead of being hardcoded
struct TilesetInfo
{
	bool valid = false;
	int tileSize = 16;
	int padding = 0;	//empty border around the whole image
	int spacing = 0;	//gap between two neighbouring tiles
	int columns = 0;
	int rows = 0;
};

class CMap
{
private:
	std::vector<LPLAYER> layers;
	std::vector<EntityConfig> entities;
	int mapWidth = 0;
	int mapHeight = 0;
	TilesetInfo tileset;

public:
	CMap() {}

	// texBaseId: the base anchor ID for tiles. For example, if set to 2000 and the JSON yields tile 14, the actual ID will be 2014
	void LoadMap(const std::string& filePath, int texBaseId);

	//registers one sprite per tile of the tileset image: sprite id = texBaseId + tile index (row * columns + col)
	void RegisterTileSprites(int texBaseId, LPTEXTURE texture);
	const TilesetInfo& GetTileset() { return tileset; }

	void Render(CCamera* cam);

	std::vector<EntityConfig> GetEntities() { return entities; }

	int GetMapWidth() { return mapWidth; }
	int GetMapHeight() { return mapHeight; }

	~CMap();
};

typedef CMap* LPMAP;