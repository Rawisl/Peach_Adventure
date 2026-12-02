#include "pch.h"
#include "ResourceManager.h"
#include <fstream>
#include <algorithm>
#include "Debug.h"

CResourceManager* CResourceManager::__instance = NULL;

CResourceManager* CResourceManager::GetInstance()
{
	if (__instance == NULL) __instance = new CResourceManager();
	return __instance;
}

namespace
{
	//Resources\Peach\Peach_Idle.png  ->  "RESOURCES/PEACH/PEACH_IDLE.PNG"  (the key used in embedded_resources.rc).
	//The surrounding double quotes are part of the name: rc.exe keeps them when a resource is named by a quoted
	//string, so the lookup has to include them too (checked by listing the exe's resources).
	std::wstring MakeResourceName(std::wstring path)
	{
		for (wchar_t& c : path)
		{
			if (c == L'\\') c = L'/';
			else c = (wchar_t)towupper(c);
		}
		return L"\"" + path + L"\"";
	}
}

bool CResourceManager::GetBlob(const std::wstring& filePath, std::vector<BYTE>& out)
{
	out.clear();

#ifdef _DEBUG
	//read straight from disk: lets assets be edited and re-run without recompiling
	{
		std::ifstream f(filePath, std::ios::binary | std::ios::ate);
		if (f.is_open())
		{
			std::streamsize size = f.tellg();
			f.seekg(0, std::ios::beg);
			out.resize((size_t)size);
			if (size == 0 || f.read((char*)out.data(), size)) return true;
			out.clear();
		}
		DebugOut(L"[WARNING] Could not read %s from disk, trying the embedded copy.\n", filePath.c_str());
	}
#endif

	return GetEmbeddedBlob(filePath, out);
}

bool CResourceManager::GetEmbeddedBlob(const std::wstring& filePath, std::vector<BYTE>& out)
{
	out.clear();

	//the copy embedded in the exe (RT_RCDATA)
	std::wstring name = MakeResourceName(filePath);
	HMODULE module = GetModuleHandle(NULL);
	HRSRC hResInfo = FindResourceW(module, name.c_str(), RT_RCDATA);
	if (!hResInfo)
	{
		DebugOut(L"[ERROR] Asset not found on disk or embedded in the exe: %s (resource name %s)\n",
			filePath.c_str(), name.c_str());
		return false;
	}

	HGLOBAL hResData = LoadResource(module, hResInfo);
	const BYTE* data = (const BYTE*)LockResource(hResData);
	DWORD size = SizeofResource(module, hResInfo);
	if (data == NULL || size == 0)
	{
		DebugOut(L"[ERROR] Embedded asset is empty: %s\n", filePath.c_str());
		return false;
	}

	out.assign(data, data + size);
	return true;
}

std::string CResourceManager::GetTextData(const std::string& filePath)
{
	std::vector<BYTE> blob;
	if (!GetBlob(std::wstring(filePath.begin(), filePath.end()), blob)) return "";
	return std::string((const char*)blob.data(), blob.size());
}
