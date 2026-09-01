#pragma once
#include <unordered_map>
#include <string>
#include <d3dx10.h>

#include "Texture.h"

/*
	Manages texture database. Singleton pattern ensures a single instance and global access across the project.
*/
class CTextures
{
private:
	static CTextures* __instance;
	//unordered_map sp cache loaded GPU textures by semantic string IDs to prevent redundant file I/O and VRAM allocations
	std::unordered_map<std::string, LPTEXTURE> textures;
public:
	CTextures();
	void Add(std::string id, LPCWSTR filePath, int ResourceID);
	LPTEXTURE Get(std::string id);
	void Clear();

	static CTextures* GetInstance();
};