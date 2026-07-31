#pragma once
#include <vector>
#include <string>
#include "GameSprites.h"
#include "Camera.h"

// Cấu trúc thô của một ô gạch
struct MapTile
{
	std::string spriteId;  // ID của ô gạch đã được cắt trong CSprites
	float x;               // Tọa độ World X
	float y;               // Tọa độ World Y
	int flipFlag;          // Cờ lật (0, 1, 2, 3)
};

class CLayer
{
private:
	std::vector<MapTile> tiles;
	bool isVisible; // Tắt bật hiển thị layer

public:
	CLayer();

	// Thêm 1 ô gạch vào layer
	void AddTile(std::string spriteId, float x, float y, int flipFlag);

	void SetVisible(bool visible) { this->isVisible = visible; }
	bool GetVisible() { return isVisible; }

	// Render toàn bộ gạch trong layer
	void Render(CCamera* cam);

	~CLayer();
};

typedef CLayer* LPLAYER;