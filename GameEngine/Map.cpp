#include "pch.h"
#include "Map.h"
#include <fstream>
#include "json.hpp"
#include "Debug.h"
#include "ResourceManager.h"

using json = nlohmann::json;

void CMap::LoadMap(const std::string& filePath, int texBaseId)
{
	std::string jsonData = CResourceManager::GetInstance()->GetTextData(filePath, 0);
	if (jsonData == "")
	{
		DebugOut(L"[ERROR] Failed to load map data\n");
		return;
	}

	json data = json::parse(jsonData);

	auto& level = data["levels"][0];
	auto& layerInstances = level["layerInstances"];

	// Duyệt NGƯỢC mảng layer để render đúng thứ tự (Z-Index)
	for (auto it = layerInstances.rbegin(); it != layerInstances.rend(); ++it)
	{
		auto& layer = *it;
		std::string type = layer["__type"];

		// --- LUỒNG 1: XỬ LÝ ẢNH HIỂN THỊ ---
		if (type == "Tiles" || type == "AutoLayer")
		{
			LPLAYER newLayer = new CLayer();
			std::string tileArrayName = (type == "Tiles") ? "gridTiles" : "autoLayerTiles";

			for (auto& tile : layer[tileArrayName])
			{
				int t = tile["t"];
				int flipFlag = tile["f"];
				float px = tile["px"][0];
				float py = tile["px"][1];

				// Map ID gạch trên LDtk sang ID Sprite của GameEngine
				int spriteId = texBaseId + t;

				// Ép kiểu sang chuỗi để đồng bộ với cấu trúc Layer mới
				newLayer->AddTile(std::to_string(spriteId), px, py, flipFlag);
			}
			layers.push_back(newLayer);
		}

		// --- LUỒNG 2: XỬ LÝ ENTITIES (Nhân vật, Item) ---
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

		// --- LUỒNG 3: XỬ LÝ VA CHẠM (IntGrid) ---
		else if (type == "IntGrid")
		{
			int cWid = layer["__cWid"];
			int gridSize = layer["__gridSize"];
			auto& csv = layer["intGridCsv"];

			for (size_t i = 0; i < csv.size(); i++)
			{
				int val = csv[i];
				if (val > 0) // Lọc các ô có gạch/đất
				{
					EntityConfig cfg;
					cfg.id = "SolidBlock"; // Tên tự quy ước cho đất cứng
					cfg.x = (float)((i % cWid) * gridSize);
					cfg.y = (float)((i / cWid) * gridSize);
					cfg.width = gridSize;
					cfg.height = gridSize;
					entities.push_back(cfg);
				}
			}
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