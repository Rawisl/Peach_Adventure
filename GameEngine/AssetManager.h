#pragma once
#include <string>

class CAssetManager
{
private:
	static CAssetManager* __instance;
public:
	CAssetManager();
	static CAssetManager* GetInstance();

	// Đọc và nạp tự động Texture, Sprite, Animation từ file JSON
	void LoadAssets(const std::string& filePath);
};