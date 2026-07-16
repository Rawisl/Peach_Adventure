#pragma once

#include "Animation.h"
#include "GameSprite.h"
#include <string>
#include <unordered_map>

class CAnimations
{
	static CAnimations* __instance;

	std::unordered_map<std::string, LPANIMATION> animations;

public:
	void Add(std::string id, LPANIMATION ani);
	LPANIMATION Get(std::string id);
	void Clear();
	static CAnimations* GetInstance();
};