#include "SampleKeyEventHandler.h"
#include "Debug.h"

void CSampleKeyEventHandler::OnKeyDown(int KeyCode)
{
	DebugOut(L"[INFO] KeyDown: %d\n", KeyCode);
}

void CSampleKeyEventHandler::OnKeyUp(int KeyCode)
{
	DebugOut(L"[INFO] KeyUp: %d\n", KeyCode);

}

void CSampleKeyEventHandler::KeyState(BYTE* states)
{
	DebugOut(L"[INFO] Holding key\n");
}