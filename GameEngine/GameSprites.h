#pragma once
#include <Windows.h>
#include <unordered_map>
#include <string>
#include <d3dx10.h>

#include "Texture.h"
#include "GameSprite.h"

/*
	Manage sprite database
*/
class CSprites
{
	static CSprites* __instance;

	std::unordered_map<std::string, LPSPRITE> sprites;

public:
	void Add(std::string id, int left, int top, int right, int bottom, LPTEXTURE tex);
	LPSPRITE Get(std::string id);
	void Clear();

	static CSprites* GetInstance();
};