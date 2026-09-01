#pragma once
#include <string>

class CAssetManager
{
private:
	static CAssetManager* __instance;
public:
	CAssetManager();
	static CAssetManager* GetInstance();

	//automatically read and load textures, sprites, and animations from a JSON file
	void LoadAssets(const std::string& filePath);
};