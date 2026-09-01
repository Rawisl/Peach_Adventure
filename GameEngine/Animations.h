#pragma once
#include "Animation.h"
#include <unordered_map>
/*
	Stores all animations in a Singleton registry using an unordered_map to maximize lookup speed.
*/
class CAnimations
{
	static CAnimations* __instance;
	std::unordered_map<int, LPANIMATION> animations;

public:
	void Add(int id, LPANIMATION ani);
	LPANIMATION Get(int id);
	void Clear();
	static CAnimations* GetInstance();
};