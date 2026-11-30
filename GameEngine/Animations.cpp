#include "pch.h"
#include "Animations.h"

CAnimations* CAnimations::__instance = NULL;

CAnimations* CAnimations::GetInstance()
{
	if (__instance == NULL) __instance = new CAnimations();
	return __instance;
}

void CAnimations::Add(int id, LPANIMATION ani)
{
	animations[id] = ani;
}

LPANIMATION CAnimations::Get(int id)
{
	//find, not operator[]: a miss must not insert a NULL entry
	auto it = animations.find(id);
	if (it == animations.end())
	{
		DebugOut(L"[ERROR] Failed to find animation id: %d\n", id);
		return NULL;
	}
	return it->second;
}

void CAnimations::Clear()
{
	for (auto x : animations)
	{
		LPANIMATION ani = x.second;
		delete ani;
	}

	animations.clear();
}