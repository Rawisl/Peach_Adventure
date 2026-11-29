#include "pch.h"
#include "LevelScene.h"
#include "Textures.h"
#include "GameSprites.h"
#include "UILayer.h"
#include "Animations.h"
#include "Game.h"
#include "Camera.h"
#include "SceneManager.h"
#include "Debug.h"
#include "LevelSceneKeyHandler.h"
#include "Brick.h"
#include "Goomba.h"
#include "AssetManager.h"
#include "AudioManager.h"
#include "Collision.h"
#include <cmath>
#include "resource.h"

#define ID_TEX_MAP "tex_map"
#define BACKGROUND_COLOR D3DXCOLOR(235.0f/255.0f, 143.0f/255.0f, 201.0f/255.0f, 1.0f)

//fall back value when forgeting spawn peach in LDtk
#define PEACH_FALLBACK_X 10.0f
#define PEACH_FALLBACK_Y 100.0f

CLevelScene::CLevelScene(int id, LPCWSTR filePath) : CScene(id, filePath)
{
	player = NULL;
	gameMap = NULL;
	objManager = NULL;	//created in Load, destroyed in Unload, so the scene can be loaded again
	texBaseId = 2000;
	mapFilePath = "";
}

void CLevelScene::Load()
{
	CTextures* textures = CTextures::GetInstance();
	CSprites* sprites = CSprites::GetInstance();

	if (objManager != NULL) delete objManager;
	objManager = new CObjectManager();
	CCamera::GetInstance()->Reset();

	//load global resource
	CAssetManager::GetInstance()->LoadAssets("Resources\\Peach\\peach_data.json");
	CAssetManager::GetInstance()->LoadAssets("Resources\\Enemy\\goomba_data.json");

	textures->Add(ID_TEX_MAP, L"Resources\\TileSet\\super-tilesets.png", 0);
	LPTEXTURE texMap = textures->Get(ID_TEX_MAP);

	int tileSize = 16;
	int padding = 1;
	int spacing = 1;
	int columns = 80;
	int rows = 193;

	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < columns; c++)
		{
			int tileId = texBaseId + (r * columns + c);
			int left = padding + c * (tileSize + spacing);
			int top = padding + r * (tileSize + spacing);
			int right = left + tileSize;
			int bottom = top + tileSize;

			sprites->Add(tileId, left, top, right, bottom, texMap);
		}
	}

	gameMap = new CMap();
	if (mapFilePath != "")
	{
		gameMap->LoadMap(mapFilePath, texBaseId);
		objManager->InitGrid(gameMap->GetMapWidth(), gameMap->GetMapHeight());
	}
	else
	{
		DebugOut(L"[ERROR] mapFilePath is empty! Please set it in child class.\n");
	}

	std::vector<EntityConfig> mapEntities = gameMap->GetEntities();
	for (size_t i = 0; i < mapEntities.size(); i++)
	{
		EntityConfig cfg = mapEntities[i];

		if (cfg.id == "SolidBlock")
		{
			auto brick = std::make_unique<CBrick>(cfg.x, cfg.y, (float)cfg.width, (float)cfg.height);
			brick->SetStatic(true);
			objManager->AddObject(std::move(brick));
		}
		else if (cfg.id == "Goomba")
		{
			auto goomba = std::make_unique<CGoomba>(cfg.x, cfg.y);
			objManager->AddObject(std::move(goomba));
		}
		else if (cfg.id == "Peach")
		{
			auto p = std::make_unique<CPeach>(cfg.x, cfg.y);
			player = p.get();
			objManager->AddObject(std::move(p));
			objManager->SetPlayer(player);
		}
	}

	if (player == NULL)
	{
		DebugOut(L"[WARNING] Peach Entity not found in map! Using fallback spawn.\n");
		auto p = std::make_unique<CPeach>(PEACH_FALLBACK_X, PEACH_FALLBACK_Y);
		player = p.get();
		objManager->AddObject(std::move(p));
		objManager->SetPlayer(player);
	}

	this->keyHandler = new CLevelSceneKeyHandler(this);

	//load common audio of all levelscenes
	CAudioManager* audio = CAudioManager::GetInstance();
	audio->AddClip("kick1", L"Resources\\Audio\\kick1.wav", IDR_KICK1, false);
	audio->AddClip("kick2", L"Resources\\Audio\\kick2.wav", IDR_KICK2, false);
	audio->AddClip("kick3", L"Resources\\Audio\\kick3.wav", IDR_KICK3, false);
	audio->AddClip("kick4", L"Resources\\Audio\\kick4.wav", IDR_KICK4, false);
	audio->AddClip("kick5", L"Resources\\Audio\\kick5.wav", IDR_KICK5, false);
	audio->AddClip("kick6", L"Resources\\Audio\\kick6.wav", IDR_KICK6, false);
	audio->AddClip("kick7", L"Resources\\Audio\\kick7.wav", IDR_KICK7, false);
	audio->AddClip("kick8", L"Resources\\Audio\\kick8.wav", IDR_KICK8, false);
	audio->AddClipsToBank("kick", { "kick1", "kick2", "kick3", "kick4", "kick5", "kick6", "kick7", "kick8" });

	audio->AddClip("jump", L"Resources\\Audio\\Jump.wav", IDR_JUMP, false);
	audio->AddClip("die", L"Resources\\Audio\\Die.wav", IDR_DIE, false);	//TODO: Replace this low-quality audio later
	audio->AddClip("stomp", L"Resources\\Audio\\Stomp.wav", IDR_STOMP, false);
	audio->AddClip("skid", L"Resources\\Audio\\Skid.wav", IDR_SKID, false);

	//UI: base creates the layer, derived world fills it
	ui = std::make_unique<CUILayer>();
	CUILayer::SetCurrent(ui.get());
	LoadUI();

	LoadAudio();

	DebugOut((wchar_t*)L"[INFO] Scene Loaded Successfully.\n");
}

void CLevelScene::Update(DWORD dt)
{
	CCamera* cam = CCamera::GetInstance();
	int screenWidth = CGame::GetInstance()->GetBackBufferWidth();
	int screenHeight = CGame::GetInstance()->GetBackBufferHeight();

	//ui first: it must keep running when the early returns below are hit
	if (ui)
	{
		UpdateUI(dt);
		ui->Update(dt);
	}

	//update objects's physic
	objManager->Update(dt, cam, gameMap);
	if (player == NULL || player->IsDeleted()) return;

	//the zones never despawn the player, so a fall below the map has to be turned into a death here
	if (gameMap != NULL && player->GetState() != CPeach::STATE_DIE && player->GetY() > (float)gameMap->GetMapHeight())
	{
		player->SetState(CPeach::STATE_DIE);
	}

	if (player->GetState() == CPeach::STATE_DIE)
	{
		float cy = cam->GetCamY();
		if (player->GetY() > cy + screenHeight + 50.0f)
		{
			//fell out of view after the death hop: restart the level
			CSceneManager::GetInstance()->ReloadCurrent();
		}
		return;
	}

	float old_cx = cam->GetCamX();
	cam->SetSize(screenWidth, screenHeight);

	float pl, pt, pr, pb;
	player->GetBoundingBox(pl, pt, pr, pb);
	float peach_cx = (pl + pr) / 2.0f;
	float peach_cy = (pt + pb) / 2.0f;

	cam->SmoothFollow(peach_cx, peach_cy, dt);

	float cx = cam->GetCamX();
	float cy = cam->GetCamY();

	//camera clamping
	if (cx < old_cx) cx = old_cx;

	if (gameMap != NULL)
	{
		int mapWidth = gameMap->GetMapWidth();
		int mapHeight = gameMap->GetMapHeight();

		if (cx < 0) cx = 0;
		if (cx + screenWidth > mapWidth) cx = (float)(mapWidth - screenWidth);

		if (cy < 0) cy = 0;
		if (cy + screenHeight > mapHeight) cy = (float)(mapHeight - screenHeight);
	}

	cam->SetCamPos(cx, cy);

	//block player in camera
	if (player->GetX() < cx)
	{
		player->SetPosition(cx, player->GetY());
	}
}

void CLevelScene::Render()
{
	CGame* game = CGame::GetInstance();
	ID3D10Device* pD3DDevice = game->GetDirect3DDevice();
	IDXGISwapChain* pSwapChain = game->GetSwapChain();
	ID3D10RenderTargetView* pRenderTargetView = game->GetRenderTargetView();
	ID3DX10Sprite* spriteHandler = game->GetSpriteHandler();

	if (pD3DDevice)
	{
		FLOAT NewBlendFactor[4] = { 0,0,0,0 };
		pD3DDevice->OMSetBlendState(game->GetAlphaBlending(), NewBlendFactor, 0xffffffff);

		//bake every dirty text BEFORE any Begin: baking swaps render target and viewport
		if (ui) ui->Prepare();

		pD3DDevice->ClearRenderTargetView(pRenderTargetView, BACKGROUND_COLOR);

		ID3D10SamplerState* pPointSampler = game->GetPointSamplerState();

		//world batch: sorted by texture for fewer state changes
		spriteHandler->Begin(D3DX10_SPRITE_SORT_TEXTURE);
		pD3DDevice->PSSetSamplers(0, 1, &pPointSampler);

		CCamera* cam = CCamera::GetInstance();

		if (gameMap != NULL) gameMap->Render(cam);
		objManager->Render(cam);

		if (player != NULL && !player->IsDeleted() && player->GetState() == CPeach::STATE_DIE)
		{
			player->Render(cam);
		}

		spriteHandler->End();

		//ui batch: no sorting, drawn in submission order, on top of the world
		if (ui)
		{
			spriteHandler->Begin(0);
			pD3DDevice->PSSetSamplers(0, 1, &pPointSampler);
			ui->Draw(game->GetBackBufferWidth());
			spriteHandler->End();
		}

		pSwapChain->Present(0, 0);
	}
}

// Releases the level's UI, input handler, map, and objects, including the player.
// Stops all SFX and music, clears scene audio, and clears the shared sprite,
// animation, and texture caches. Callers must stop using the released resources.
void CLevelScene::Unload()
{
	DebugOut(L"[INFO] Scene %d unloaded!\n", this->id);

	ui.reset();
	CAudioManager::GetInstance()->ClearSceneAudio();

	if (keyHandler != NULL)
	{
		delete keyHandler;
		keyHandler = NULL;
	}

	if (gameMap != NULL) delete gameMap;
	gameMap = NULL;

	if (objManager != NULL)
	{
		objManager->Clear();
		delete objManager;
		objManager = NULL;
	}
	player = NULL;

	CSprites::GetInstance()->Clear();
	CAnimations::GetInstance()->Clear();
	CTextures::GetInstance()->Clear();
}