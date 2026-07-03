#pragma once
#include "Scene.h"
#include "Map.h"
#include "Peach.h"
class CPlayScene : public CScene
{
protected:
	CPeach* peach;
	CMap* gameMap;

public:
	CPlayScene(int id, LPCWSTR filePath);

	virtual void Load() override;
	virtual void Update(DWORD dt) override;
	virtual void Render() override;
	virtual void Unload() override;

	CPeach* GetPlayer() { return peach; }
};