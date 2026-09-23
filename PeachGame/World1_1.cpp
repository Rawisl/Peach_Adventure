#include "pch.h"
#include "World1_1.h"
#include "AudioManager.h"
#include "resource.h"
CWorld1_1::CWorld1_1(int id, LPCWSTR filePath) : CLevelScene(id, filePath)
{
	//load .json map file
	this->mapFilePath = "Resources\\Map\\Level_0.json";
	this->texBaseId = 2000;
}

void CWorld1_1::LoadUI()
{
	elapsedMs = 0;

	TextStyle banner;
	banner.face = L"Arial";
	banner.size = 40;
	banner.weight = FW_BOLD;
	banner.color = D3DXCOLOR(1.0f, 0.9f, 0.2f, 1.0f);
	banner.outline = true;
	banner.outlineColor = D3DXCOLOR(0.4f, 0.1f, 0.0f, 1.0f);
	banner.outlineThickness = 2;
	ui->Add("banner", L"WORLD 1-1", banner, 0.0f, 40.0f, UIAnchor::TOP_CENTER);

	TextStyle hud;
	hud.face = L"Consolas";
	hud.size = 18;
	hud.outline = true;
	ui->Add("time", L"TIME 0", hud, 8.0f, 8.0f);
}

void CWorld1_1::LoadAudio()
{
	CAudioManager* audio = CAudioManager::GetInstance();
	audio->AddClip("music_world1", L"Resources\\Audio\\bassline-loop.wav", IDR_BASSLINE_LOOP, false);
	audio->PlayMusic("music_world1", true, 1.0f, 500);
}

void CWorld1_1::UpdateUI(DWORD dt)
{
	elapsedMs += dt;

	// SetText ignores an unchanged string, so this re-bakes only once per second
	if (CTextSprite* t = ui->Get("time"))
		t->SetText(L"TIME " + std::to_wstring(elapsedMs / 1000));
}