#include "pch.h"
#include "AssetManager.h"
#include "Textures.h"
#include "GameSprites.h"
#include "Animations.h"
#include "ResourceManager.h"
#include "Debug.h"
#include "json.hpp"

using json = nlohmann::json;

CAssetManager* CAssetManager::__instance = NULL;

CAssetManager::CAssetManager() {}

CAssetManager* CAssetManager::GetInstance()
{
	if (__instance == NULL) __instance = new CAssetManager();
	return __instance;
}

void CAssetManager::LoadAssets(const std::string& filePath)
{
	std::string jsonData = CResourceManager::GetInstance()->GetTextData(filePath, 0);
	if (jsonData == "")
	{
		DebugOut(L"[ERROR] Failed to load asset data from %s\n", std::wstring(filePath.begin(), filePath.end()).c_str());
		return;
	}

	json data = json::parse(jsonData);

	//load textures
	if (data.contains("textures"))
	{
		for (auto& tex : data["textures"])
		{
			std::string id = tex["id"];
			std::string pathStr = tex["path"];
			std::wstring path(pathStr.begin(), pathStr.end());

			CTextures::GetInstance()->Add(id, path.c_str(), 0);
		}
	}

	//load sprites
	//previously looked up IDs by string, but switched to int for faster lookups and easier management
	if (data.contains("sprites"))
	{
		for (auto& spr : data["sprites"])
		{
			int id = spr["id"];
			int l = spr["l"];
			int t = spr["t"];
			int r = spr["r"];
			int b = spr["b"];
			std::string tex_id = spr["textureId"];

			LPTEXTURE tex = CTextures::GetInstance()->Get(tex_id);
			if (tex != NULL)
			{
				CSprites::GetInstance()->Add(id, l, t, r, b, tex);
			}
		}
	}

	//load anims
	if (data.contains("animations"))
	{
		for (auto& aniData : data["animations"])
		{
			int id = aniData["id"];
			int defaultTime = aniData["defaultTime"];

			LPANIMATION ani = new CAnimation(defaultTime);

			for (auto& frame : aniData["frames"])
			{
				int spriteId = frame["spriteId"];
				int time = frame.value("time", 0);
				ani->Add(spriteId, time);
			}

			CAnimations::GetInstance()->Add(id, ani);
		}
	}

	DebugOut(L"[INFO] Assets loaded successfully from %s\n", std::wstring(filePath.begin(), filePath.end()).c_str());
}