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

void CSceneManager::Update(DWORD dt)
{
	//safely execute deferred scene transition before processing gameplay logic
	if (next_scene_id != -1)
	{
		DebugOut(L"[INFO] Executing deferred scene switch to %d\n", next_scene_id);

		if (current_scene != -1 && scenes.find(current_scene) != scenes.end())
		{
			scenes[current_scene]->Unload();
		}

		current_scene = next_scene_id;
		LPSCENE s = scenes[current_scene];

		s->Load();
		CGame::GetInstance()->SetKeyHandler(s->GetKeyEventHandler());

		next_scene_id = -1;
	}

	LPSCENE s = GetCurrentScene();
	if (s != NULL) s->Update(dt);
}

void CSceneManager::Render()
{
	LPSCENE s = GetCurrentScene();
	if (s != NULL) s->Render();
}