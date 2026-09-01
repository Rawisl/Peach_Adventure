#include "pch.h"
#include "LevelSceneKeyHandler.h"
#include "LevelScene.h"
#include "Debug.h"
#include "Game.h"
#include "Peach.h"
#include <dinput.h>

void CLevelSceneKeyHandler::OnKeyDown(int KeyCode)
{
	CPeach* peach = scene->GetPlayer();
	if (peach == NULL) return;

	DebugOut(L"[INFO] KeyDown: %d\n", KeyCode);

	switch (KeyCode)
	{
	case DIK_S:
	case DIK_UPARROW:
		peach->SetState(CPeach::PEACH_STATE_JUMP);
		break;
	}
}

void CLevelSceneKeyHandler::OnKeyUp(int KeyCode)
{
	CPeach* peach = scene->GetPlayer();
	if (peach == NULL) return;

	switch (KeyCode)
	{
	case DIK_S:
	case DIK_UPARROW:
	{
		float vx, vy;
		peach->GetSpeed(vx, vy);
		if (vy < 0)
		{
			peach->SetState(CPeach::PEACH_STATE_JUMP_RELEASE);
		}
		break;
	}
	case DIK_DOWN:
		peach->SetState(CPeach::PEACH_STATE_CROUCH_RELEASE);
		break;
	}
}

void CLevelSceneKeyHandler::KeyState(BYTE* states)
{
	CPeach* peach = scene->GetPlayer();
	if (peach == NULL) return;

	CGame* game = CGame::GetInstance();

	bool isHoldingRun = game->IsKeyDown(DIK_A);

	if (game->IsKeyDown(DIK_DOWN))
	{
		peach->SetState(CPeach::PEACH_STATE_CROUCH);
	}
	else if (game->IsKeyDown(DIK_RIGHT))
	{
		if (isHoldingRun)
			peach->SetState(CPeach::PEACH_STATE_RUNNING_RIGHT);
		else
			peach->SetState(CPeach::PEACH_STATE_WALKING_RIGHT);
	}
	else if (game->IsKeyDown(DIK_LEFT))
	{
		if (isHoldingRun)
			peach->SetState(CPeach::PEACH_STATE_RUNNING_LEFT);
		else
			peach->SetState(CPeach::PEACH_STATE_WALKING_LEFT);
	}
	else
	{
		peach->SetState(CPeach::PEACH_STATE_IDLE);
	}
}