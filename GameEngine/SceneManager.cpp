#include "pch.h"
#include "SceneManager.h"
#include "Game.h"
#include "Debug.h"

CSceneManager* CSceneManager::__instance = NULL;

CSceneManager* CSceneManager::GetInstance()
{
	if (__instance == NULL) __instance = new CSceneManager();
	return __instance;
}

void CSceneManager::AddScene(int id, LPSCENE scene)
{
	scenes[id] = scene;
}

LPSCENE CSceneManager::GetCurrentScene()
{
	if (current_scene == -1 || scenes.find(current_scene) == scenes.end()) return NULL;
	return scenes[current_scene];
}

void CSceneManager::SwitchScene(int scene_id)
{
	if (current_scene == scene_id) return;
	next_scene_id = scene_id;
}

void CSceneManager::ReloadCurrent()
{
	//SwitchScene ignores the current id on purpose, so a reload sets the target directly
	if (current_scene != -1) next_scene_id = current_scene;
}

void CSceneManager::Update(DWORD dt)
{
	//safely execute deferred scene transition before processing gameplay logic
	if (next_scene_id != -1)
	{
		auto it = scenes.find(next_scene_id);
		if (it == scenes.end())
		{
			DebugOut(L"[ERROR] Scene %d not found\n", next_scene_id);
			next_scene_id = -1;
		}
		else
		{
			DebugOut(L"[INFO] Executing deferred scene switch to %d\n", next_scene_id);

			//drop the key handler before the scene that owns it is unloaded
			CGame::GetInstance()->SetKeyHandler(NULL);

			LPSCENE old = GetCurrentScene();
			if (old != NULL) old->Unload();

			current_scene = next_scene_id;
			next_scene_id = -1;

			it->second->Load();
			CGame::GetInstance()->SetKeyHandler(it->second->GetKeyEventHandler());
		}
	}

	LPSCENE s = GetCurrentScene();
	if (s != NULL) s->Update(dt);
}

void CSceneManager::Render()
{
	LPSCENE s = GetCurrentScene();
	if (s != NULL) s->Render();
}

void CSceneManager::Shutdown()
{
	LPSCENE s = GetCurrentScene();
	if (s != NULL) s->Unload();
	current_scene = -1;
	next_scene_id = -1;

	for (auto& kv : scenes) delete kv.second;
	scenes.clear();
}