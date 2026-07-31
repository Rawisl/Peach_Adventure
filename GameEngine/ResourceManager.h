#pragma once
#include <string>
#include <Windows.h>

class CResourceManager
{
private:
	static CResourceManager* __instance;
	CResourceManager() {}

public:
	static CResourceManager* GetInstance();

	// Hàm ??c d? li?u chu?i ph?c v? cho JSON
	std::string GetTextData(const std::string& filePath, int resourceId);
};