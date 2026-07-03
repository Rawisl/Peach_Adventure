#pragma once
#include <unordered_map>
#include "Scene.h"

using namespace std;

class CSceneManager
{
	static CSceneManager* __instance;

	unordered_map<int, LPSCENE> scenes;
	int current_scene;

	// Cờ đánh dấu màn chơi cần chuyển đổi ở frame tiếp theo
	int next_scene_id;

public:
	CSceneManager()
	{
		current_scene = -1;
		next_scene_id = -1;
	}

	static CSceneManager* GetInstance();

	void AddScene(int id, LPSCENE scene);
	LPSCENE GetCurrentScene();

	// Đưa lệnh chuyển cảnh vào hàng đợi
	void SwitchScene(int id);

	void Update(DWORD dt);
	void Render();
};