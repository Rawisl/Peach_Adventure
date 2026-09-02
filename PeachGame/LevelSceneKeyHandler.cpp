#include "pch.h"
#include "LevelSceneKeyHandler.h"
#include "LevelScene.h"
#include "Game.h"
#include "Peach.h"
#include <dinput.h>

void CLevelSceneKeyHandler::OnKeyDown(int KeyCode)
{
	CPeach* peach = scene->GetPlayer();
	if (peach != NULL) peach->OnKeyDown(KeyCode);
}

void CLevelSceneKeyHandler::OnKeyUp(int KeyCode)
{
	CPeach* peach = scene->GetPlayer();
	if (peach != NULL) peach->OnKeyUp(KeyCode);
}

void CLevelSceneKeyHandler::KeyState(BYTE* states)
{
	CPeach* peach = scene->GetPlayer();
	if (peach == NULL) return;

	CGame* game = CGame::GetInstance();

	//set player's intent by key press
	peach->SetIntentRun(game->IsKeyDown(DIK_A));
	peach->SetIntentCrouch(game->IsKeyDown(DIK_DOWN));
	if (game->IsKeyDown(DIK_RIGHT))
	{
		peach->SetIntentDirection(1);
	}
	else if (game->IsKeyDown(DIK_LEFT))
	{
		peach->SetIntentDirection(-1);
	}
	else
	{
		peach->SetIntentDirection(0);
	}
}