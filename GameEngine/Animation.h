#pragma once
#include <Windows.h>
#include <unordered_map>
#include <string>
#include <vector>

#include "GameSprites.h"
#include "AnimationFrame.h"

class CAnimation
{
private:
	ULONGLONG lastFrameTime;
	int defaultTime;
	int currentFrame;
	std::vector<LPANIMATION_FRAME> frames;
public:
	CAnimation(int defaultTime) { this->defaultTime = defaultTime; lastFrameTime = -1; currentFrame = -1; }
	void Add(std::string spriteId, DWORD time = 0);
	void Render(float x, float y, float cx, float cy, int nx);
};

typedef CAnimation* LPANIMATION;