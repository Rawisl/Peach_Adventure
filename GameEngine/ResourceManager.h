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

	//loads text data
	std::string GetTextData(const std::string& filePath, int resourceId);
};