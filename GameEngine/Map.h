#pragma once
#include <vector>
#include <string>
#include "Layer.h"

using namespace std;

// Cấu trúc lưu trữ data thô của các vật thể/va chạm
struct EntityConfig
{
	string id;
	float x;
	float y;
	int width;
	int height;
};

class CMap
{
private:
	vector<LPLAYER> layers;
	vector<EntityConfig> entities;

public:
	CMap() {}

	// texBaseId: Điểm neo ID của tile. Ví dụ set là 2000, nếu JSON nhả ra tile 14, ID thực tế là 2014.
	void LoadMap(const string& filePath, int texBaseId);

	void Render(CCamera* cam);

	vector<EntityConfig> GetEntities() { return entities; }

	~CMap();
};

typedef CMap* LPMAP;