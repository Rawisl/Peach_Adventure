#pragma once
#include <unordered_map>
#include <d3dx10.h>

#include "Texture.h"

/*
	Manage texture database
*/
class CTextures
{
private:
	static CTextures* __instance;

	std::unordered_map<int, LPTEXTURE> textures;
public:
	CTextures();
	void Add(int id, LPCWSTR filePath, int ResourceID);
	LPTEXTURE Get(unsigned int i);
	void Clear();

	static CTextures* GetInstance();
};

