#pragma once
#include "KeyEventHandler.h"
class CPlayScene; // Forward declaration để tránh include chéo

class CPlaySceneKeyHandler : public CKeyEventHandler
{
protected:
	CPlayScene* scene;

public:
	CPlaySceneKeyHandler(CPlayScene* s) : scene(s) {}

	virtual void KeyState(BYTE* states);
	virtual void OnKeyDown(int KeyCode);
	virtual void OnKeyUp(int KeyCode);
};