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
	// Chỉ ghi nhận ID cần chuyển, tuyệt đối không xóa vùng nhớ ở đây
	if (current_scene == scene_id) return;
	next_scene_id = scene_id;
}

void CSceneManager::Update(DWORD dt)
{
	// 1. Kiểm tra hàng đợi và thực hiện chuyển cảnh an toàn trước khi update frame
	if (next_scene_id != -1)
	{
		DebugOut(L"[INFO] Executing deferred scene switch to %d\n", next_scene_id);

		// Dọn dẹp màn cũ
		if (current_scene != -1 && scenes.find(current_scene) != scenes.end())
		{
			scenes[current_scene]->Unload();
		}

		// Nạp màn mới
		current_scene = next_scene_id;
		LPSCENE s = scenes[current_scene];

		s->Load();
		CGame::GetInstance()->SetKeyHandler(s->GetKeyEventHandler());

		// Xóa cờ chờ sau khi hoàn tất chuyển cảnh
		next_scene_id = -1;
	}

	// 2. Tiếp tục chu trình Update bình thường của game
	LPSCENE s = GetCurrentScene();
	if (s != NULL) s->Update(dt);
}

void CSceneManager::Render()
{
	LPSCENE s = GetCurrentScene();
	if (s != NULL) s->Render();
}