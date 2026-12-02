#include "pch.h"
#include "Map.h"
#include <fstream>
#include "json.hpp"
#include "Debug.h"
#include "ResourceManager.h"
#include "GameSprites.h"

using json = nlohmann::json;

void CMap::LoadMap(const std::string& filePath, int texBaseId)
{
	std::string jsonData = CResourceManager::GetInstance()->GetTextData(filePath);
	if (jsonData == "")
	{
		DebugOut(L"[ERROR] Failed to load map data\n");
		return;
	}

	json data = json::parse(jsonData);

	//tileset slicing parameters (first tileset only: the map uses a single one)
	if (data.contains("defs") && data["defs"].contains("tilesets") && !data["defs"]["tilesets"].empty())
	{
		auto& ts = data["defs"]["tilesets"][0];
		tileset.tileSize = ts.value("tileGridSize", 16);
		tileset.padding = ts.value("padding", 0);
		tileset.spacing = ts.value("spacing", 0);
		tileset.columns = ts.value("__cWid", 0);
		tileset.rows = ts.value("__cHei", 0);
		tileset.valid = tileset.columns > 0 && tileset.rows > 0 && tileset.tileSize > 0;
	}
	if (!tileset.valid) DebugOut(L"[ERROR] Map has no usable tileset definition (defs.tilesets[0])\n");

	auto& level = data["levels"][0];

	//store the actual size of the map
	this->mapWidth = level["pxWid"];
	this->mapHeight = level["pxHei"];

	auto& layerInstances = level["layerInstances"];

	//since LDtk stores the top layer at index 0, iterate layers in reverse order to ensure correct back-to-front renderings
	for (auto it = layerInstances.rbegin(); it != layerInstances.rend(); ++it)
	{
		auto& layer = *it;
		std::string type = layer["__type"];

		if (type == "Tiles" || type == "AutoLayer")
		{
			int cWid = layer.value("__cWid", mapWidth / 16);
			int cHei = layer.value("__cHei", mapHeight / 16);
			int gridSize = layer.value("__gridSize", 16);

			LPLAYER newLayer = new CLayer(cWid, cHei);
			std::string tileArrayName = (type == "Tiles") ? "gridTiles" : "autoLayerTiles";

			for (auto& tile : layer[tileArrayName])
			{
				int t = tile["t"];
				int flipFlag = tile["f"];
				float px = tile["px"][0];
				float py = tile["px"][1];

				int spriteId = texBaseId + t;

				//convert px coords to row/col
				int col = std::floor(px / gridSize);
				int row = std::floor(py / gridSize);

				newLayer->AddTile(spriteId, px, py, flipFlag, col, row);
			}
			layers.push_back(newLayer);
		}

		else if (type == "Entities")
		{
			for (auto& ent : layer["entityInstances"])
			{
				EntityConfig cfg;
				cfg.id = ent["__identifier"];
				cfg.x = ent["px"][0];
				cfg.y = ent["px"][1];
				cfg.width = ent["width"];
				cfg.height = ent["height"];
				entities.push_back(cfg);
			}
		}

		// Decode 1D CSV array into 2D world coordinates with layer offsets for static block collision
		else if (type == "IntGrid")
		{
			int cWid = layer["__cWid"];
			int gridSize = layer["__gridSize"];

			int offsetX = layer["__pxTotalOffsetX"];
			int offsetY = layer["__pxTotalOffsetY"];

			auto& csv = layer["intGridCsv"];

			for (size_t i = 0; i < csv.size(); i++)
			{
				int val = csv[i];
				if (val > 0)
				{
					EntityConfig cfg;
					cfg.id = "SolidBlock";
					cfg.x = (float)((i % cWid) * gridSize) + offsetX;
					cfg.y = (float)((i / cWid) * gridSize) + offsetY;
					cfg.width = gridSize;
					cfg.height = gridSize;
					entities.push_back(cfg);
				}
			}
		}
	}
	DebugOut(L"[INFO] Map loaded: %dx%d px | Layers: %d | Entities: %d\n",
		mapWidth, mapHeight, (int)layers.size(), (int)entities.size());
}

void CMap::RegisterTileSprites(int texBaseId, LPTEXTURE texture)
{
	if (!tileset.valid || texture == NULL) return;

	CSprites* sprites = CSprites::GetInstance();
	int step = tileset.tileSize + tileset.spacing;

	for (int r = 0; r < tileset.rows; r++)
	{
		for (int c = 0; c < tileset.columns; c++)
		{
			int left = tileset.padding + c * step;
			int top = tileset.padding + r * step;
			sprites->Add(texBaseId + r * tileset.columns + c, left, top, left + tileset.tileSize, top + tileset.tileSize, texture);
		}
	}
}

void CMap::Render(CCamera* cam)
{
	for (LPLAYER layer : layers)
	{
		layer->Render(cam);
	}
}

CMap::~CMap()
{
	for (LPLAYER layer : layers)
	{
		delete layer;
	}
	layers.clear();
	entities.clear();
}