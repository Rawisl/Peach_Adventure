#pragma once
#include <vector>
#include <string>
#include "Layer.h"

// Cấu trúc lưu trữ data thô của các vật thể/va chạm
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

public:
	CMap() {}

	// texBaseId: Điểm neo ID của tile. Ví dụ set là 2000, nếu JSON nhả ra tile 14, ID thực tế là 2014.
	void LoadMap(const std::string& filePath, int texBaseId);

	void Render(CCamera* cam);

	std::vector<EntityConfig> GetEntities() { return entities; }

	~CMap();
};

typedef CMap* LPMAP;