#include "pch.h"
#include "ResourceManager.h"
#include <fstream>
#include <sstream>
#include "Debug.h"

CResourceManager* CResourceManager::__instance = NULL;

CResourceManager* CResourceManager::GetInstance()
{
	if (__instance == NULL) __instance = new CResourceManager();
	return __instance;
}

std::string CResourceManager::GetTextData(const std::string& filePath, int resourceId)
{
#ifdef _DEBUG
	// Luồng 1: Đọc từ ổ cứng khi đang code
	std::ifstream f(filePath);
	if (f.is_open())
	{
		std::stringstream buffer;
		buffer << f.rdbuf();
		return buffer.str();
	}
	DebugOut(L"[WARNING] Failed to load file from path, falling back to Resource ID\n");
#endif

	// Luồng 2: Đọc từ bộ nhớ RAM khi build Release hoặc lỗi ổ cứng
	HRSRC hResInfo = FindResourceW(GetModuleHandle(NULL), MAKEINTRESOURCEW(resourceId), RT_RCDATA);
	if (!hResInfo)
	{
		DebugOut(L"[ERROR] Resource ID not found\n");
		return "";
	}

	HGLOBAL hResData = LoadResource(GetModuleHandle(NULL), hResInfo);
	DWORD size = SizeofResource(GetModuleHandle(NULL), hResInfo);
	const char* data = (const char*)LockResource(hResData);

	if (data && size > 0)
	{
		return std::string(data, size);
	}

	return "";
}