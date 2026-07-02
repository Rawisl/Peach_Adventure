#pragma once
#include <string>
#include <Windows.h>

using namespace std;

class CResourceManager
{
private:
	static CResourceManager* __instance;
	CResourceManager() {}

public:
	static CResourceManager* GetInstance();

	// Hàm ??c d? li?u chu?i ph?c v? cho JSON
	string GetTextData(const string& filePath, int resourceId);
};