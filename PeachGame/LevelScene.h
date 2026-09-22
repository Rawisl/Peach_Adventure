#pragma once
#include "Scene.h"
#include "Map.h"
#include "Peach.h"
#include "ObjectManager.h"
#include "UILayer.h"
#include <memory>
#include <string>

class CLevelScene : public CScene
{
protected:
	CPeach* player;
	CMap* gameMap;
	CObjectManager* objManager;
	std::string mapFilePath;
	int texBaseId;

	//UI infrastructure and its lifetime
	std::unique_ptr<CUILayer> ui;

	// Hooks for derived worlds. Default: no UI content.
	virtual void LoadUI() {}	// called once at the end of Load()
	virtual void UpdateUI(DWORD dt) {}	// called every Update(), before objects update

public:
	CLevelScene(int id, LPCWSTR filePath);

	virtual void Load() override;
	virtual void Update(DWORD dt) override;
	virtual void Render() override;
	virtual void Unload() override;

	CPeach* GetPlayer() { return player; }
};