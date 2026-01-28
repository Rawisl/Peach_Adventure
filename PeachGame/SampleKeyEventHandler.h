#pragma once
#include "KeyEventHandler.h"
class CSampleKeyEventHandler : public CKeyEventHandler
{
public:
	virtual void KeyState(BYTE* states);
	virtual void OnKeyDown(int KeyCode);
	virtual void OnKeyUp(int KeyCode);
};

