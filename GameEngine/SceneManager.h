#pragma once
#include <unordered_map>
#include "Scene.h"

//TODO: Might need to update this later, we need to fade in/out scene vro
class CSceneManager
{
	static CSceneManager* __instance;

	std::unordered_map<int, LPSCENE> scenes;
	int current_scene;

	//Queues the scene transition to execute at the start of the next frame to prevent access violation crashes during mid-update logic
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

	//flags the target scene for loading. Actual memory unloading/loading is deferred to the main loop to safely clear the active call stack
	void SwitchScene(int id);
	//unload and load the current scene again (restart level); deferred like SwitchScene
	void ReloadCurrent();

	void Update(DWORD dt);
	void Render();

	// Unloads the current scene, deletes all registered scenes, and resets transition state.
	void Shutdown();
};