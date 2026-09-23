#pragma once
#include "LevelScene.h"

class CWorld1_1 : public CLevelScene
{
private:
	DWORD elapsedMs = 0;
protected:
	void LoadUI() override;
	void UpdateUI(DWORD dt) override;
	void LoadAudio() override;
public:
	CWorld1_1(int id, LPCWSTR filePath);
};