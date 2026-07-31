#include "pch.h"
#include "GameSprites.h"
#include "Game.h"
#include "debug.h"

CSprites* CSprites::__instance = NULL;

CSprites* CSprites::GetInstance()
{
	if (__instance == NULL) __instance = new CSprites();
	return __instance;
}

void CSprites::Add(std::string id, int left, int top, int right, int bottom, LPTEXTURE tex)
{
	LPSPRITE s = new CGameSprite(id, left, top, right, bottom, tex);
	sprites[id] = s;
}

LPSPRITE CSprites::Get(std::string id)
{
	return sprites[id];
}

/*
	Clear all loaded sprites
*/
void CSprites::Clear() //có thể gây leak memory nếu không clear đống này
{
	for (auto x : sprites)
	{
		LPSPRITE s = x.second;
		delete s;
	}

	sprites.clear();
}