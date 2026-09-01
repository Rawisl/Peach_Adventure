#pragma once
#include "Scene.h"
#include "Map.h"
#include "Peach.h"
#include "ObjectManager.h"
#include <string>

class CLevelScene : public CScene
{
protected:
	CPeach* player;
	CMap* gameMap;
	CObjectManager* objManager;

	// Dữ liệu tùy biến cho từng Map
	std::string mapFilePath;
	int texBaseId;

public:
	CLevelScene(int id, LPCWSTR filePath);

	virtual void Load() override;
	virtual void Update(DWORD dt) override;
	virtual void Render() override;
	virtual void Unload() override;

	CPeach* GetPlayer() { return player; }
};