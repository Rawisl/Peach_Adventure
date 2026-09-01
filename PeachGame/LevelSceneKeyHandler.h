#pragma once
#include <Windows.h>
#include "KeyEventHandler.h"

class CLevelScene; // Forward declaration

class CLevelSceneKeyHandler : public CKeyEventHandler
{
protected:
	CLevelScene* scene;

public:
	CLevelSceneKeyHandler(CLevelScene* s) : scene(s) {}

	virtual void KeyState(BYTE* states) override;
	virtual void OnKeyDown(int KeyCode) override;
	virtual void OnKeyUp(int KeyCode) override;
};