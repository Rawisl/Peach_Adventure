#pragma once
#include "Scene.h"
#include "Map.h"
#include "Peach.h"
#include "ObjectManager.h"
#include "UILayer.h"
#include "EntityFactory.h"
#include <memory>
#include <string>

//tile sprites get ids from this base upwards. Hand-written sprite ids (peach_data.json, goomba_data.json) stay far below it,
//otherwise a tile and a character would fight over the same id (CSprites::Add keeps the first and drops the second)
#define TILE_SPRITE_BASE_ID 100000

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
	virtual void LoadUI() {}
	virtual void UpdateUI(DWORD dt) {}
	virtual void LoadAudio() {}

	//what each LDtk entity name builds. Override (and call the base) to add world-specific entities.
	virtual void RegisterEntities(CEntityFactory& factory);

public:
	CLevelScene(int id, LPCWSTR filePath);

	virtual void Load() override;
	virtual void Update(DWORD dt) override;
	virtual void Render() override;
	virtual void Unload() override;

	CPeach* GetPlayer() { return player; }
};