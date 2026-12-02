#include "pch.h"
#include "Textures.h"

#include <Windows.h>
#include "Debug.h"
#include "Game.h"

CTextures* CTextures::__instance = NULL;

CTextures::CTextures()
{

}

CTextures* CTextures::GetInstance()
{
	if (__instance == NULL) __instance = new CTextures();
	return __instance;
}

void CTextures::Add(std::string id, LPCWSTR filePath)
{
	if (textures.find(id) != textures.end())
	{
		DebugOut(L"[ERROR] Id in CTextures was used, please change id!\n");
		return;
	}
	else
	{
		//bytes come from disk (Debug) or from the exe, see CResourceManager
		LPTEXTURE tex = CGame::GetInstance()->LoadTexture(filePath);
		if (tex != NULL)
		{
			textures[id] = tex;
		}
	}
}
LPTEXTURE CTextures::Get(std::string id)
{
	LPTEXTURE t = textures[id];
	if (t == NULL)
		DebugOut(L"[ERROR] Texture Id not found !\n");

	return t;
}

/*
	Clear all loaded textures
*/
void CTextures::Clear()
{
	for (auto x : textures)
	{
		LPTEXTURE tex = x.second;
		if (tex != NULL) delete tex;
	}

	textures.clear();
}