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

//loads text data (e.g., JSON maps). Prioritizes disk I/O in Debug mode for rapid iteration, 
// and falls back to embedded Win32 binary resources for standalone Release builds.
std::string CResourceManager::GetTextData(const std::string& filePath, int resourceId)
{
#ifdef _DEBUG
	//read directly from disk. Allows hot-swapping assets without recompiling the game
	std::ifstream f(filePath);
	if (f.is_open())
	{
		std::stringstream buffer;
		buffer << f.rdbuf();
		return buffer.str();
	}
	DebugOut(L"[WARNING] Failed to load JSON from disk: %s. Falling back to embedded Resource ID: %d\n",
		std::wstring(filePath.begin(), filePath.end()).c_str(), resourceId);
#endif

	//load data embedded within the .exe binary (RT_RCDATA) to prevent tampering and optimize load times
	HRSRC hResInfo = FindResourceW(GetModuleHandle(NULL), MAKEINTRESOURCEW(resourceId), RT_RCDATA);
	if (!hResInfo)
	{
		DebugOut(L"[ERROR] Embedded Resource ID %d not found in executable (%s).\n",
			resourceId, std::wstring(filePath.begin(), filePath.end()).c_str());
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