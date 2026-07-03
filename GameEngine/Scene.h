#pragma once
#include <Windows.h>
#include "KeyEventHandler.h"

class CScene
{
protected:
	int id;
	LPCWSTR sceneFilePath;
	LPKEYEVENTHANDLER keyHandler;

public:
	CScene(int id, LPCWSTR filePath)
	{
		this->id = id;
		this->sceneFilePath = filePath;
		this->keyHandler = NULL;
	}

	int GetId() { return id; }
	LPCWSTR GetSceneFilePath() { return sceneFilePath; }
	LPKEYEVENTHANDLER GetKeyEventHandler() { return keyHandler; }

	virtual void Load() = 0;
	virtual void Unload() = 0;
	virtual void Update(DWORD dt) = 0;
	virtual void Render() = 0;
};

typedef CScene* LPSCENE;