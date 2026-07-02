#include"pch.h"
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

void CTextures::Add(int id, LPCWSTR filePath, int ResourceID)
{
	if (textures.find(id) != textures.end())
	{
		DebugOut(L"[ERROR] Id number %d in CTextures was used, please change id!\n", id);
		return;
	}
	else
	{
		// Cập nhật lời gọi hàm
		LPTEXTURE tex = CGame::GetInstance()->LoadTexture(filePath, ResourceID);
		if (tex != NULL)
		{
			textures[id] = tex;
		}
	}
}
LPTEXTURE CTextures::Get(unsigned int i)
{
	LPTEXTURE t = textures[i];
	if (t == NULL)
		DebugOut(L"[ERROR] Texture Id %d not found !\n", i);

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


