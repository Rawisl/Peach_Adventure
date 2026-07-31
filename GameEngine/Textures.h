#pragma once
#include <unordered_map>
#include <string>
#include <d3dx10.h>

#include "Texture.h"

/*
	Manage texture database
*/
class CTextures
{
private:
	static CTextures* __instance;

	std::unordered_map<std::string, LPTEXTURE> textures;
public:
	CTextures();
	void Add(std::string id, LPCWSTR filePath, int ResourceID);
	LPTEXTURE Get(std::string id);
	void Clear();

	static CTextures* GetInstance();
};