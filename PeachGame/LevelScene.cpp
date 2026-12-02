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
	texBaseId = TILE_SPRITE_BASE_ID;
	mapFilePath = "";
}

void CLevelScene::Load()
{
	CTextures* textures = CTextures::GetInstance();

	if (objManager != NULL) delete objManager;
	objManager = new CObjectManager();
	CCamera* cam = CCamera::GetInstance();
	cam->Reset();
	cam->SetSize(CGame::GetInstance()->GetBackBufferWidth(), CGame::GetInstance()->GetBackBufferHeight());

	//load global resource
	CAssetManager::GetInstance()->LoadAssets("Resources\\Peach\\peach_data.json");
	CAssetManager::GetInstance()->LoadAssets("Resources\\Enemy\\goomba_data.json");

	textures->Add(ID_TEX_MAP, L"Resources\\TileSet\\super-tilesets.png");
	LPTEXTURE texMap = textures->Get(ID_TEX_MAP);

	gameMap = new CMap();
	if (mapFilePath != "")
	{
		gameMap->LoadMap(mapFilePath, texBaseId);
		//the tileset's tile size / padding / spacing / size come from the map file itself
		gameMap->RegisterTileSprites(texBaseId, texMap);
		objManager->InitGrid(gameMap->GetMapWidth(), gameMap->GetMapHeight());
	}
	else
	{
		DebugOut(L"[ERROR] mapFilePath is empty! Please set it in child class.\n");
	}

	CEntityFactory factory;
	RegisterEntities(factory);

	std::vector<EntityConfig> mapEntities = gameMap->GetEntities();
	for (size_t i = 0; i < mapEntities.size(); i++)
	{
		std::unique_ptr<CGameObject> obj = factory.Create(mapEntities[i]);
		if (obj == NULL) continue;	//unknown entity name: the factory already warned

		//the player is recognised by its type, not by the name it had in the map
		if (obj->GetType() == OBJECT_TYPE_PLAYER)
		{
			player = static_cast<CPeach*>(obj.get());
			objManager->SetPlayer(player);
		}
		objManager->AddObject(std::move(obj));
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
	audio->AddClip("kick1", L"Resources\\Audio\\kick1.wav", false);
	audio->AddClip("kick2", L"Resources\\Audio\\kick2.wav", false);
	audio->AddClip("kick3", L"Resources\\Audio\\kick3.wav", false);
	audio->AddClip("kick4", L"Resources\\Audio\\kick4.wav", false);
	audio->AddClip("kick5", L"Resources\\Audio\\kick5.wav", false);
	audio->AddClip("kick6", L"Resources\\Audio\\kick6.wav", false);
	audio->AddClip("kick7", L"Resources\\Audio\\kick7.wav", false);
	audio->AddClip("kick8", L"Resources\\Audio\\kick8.wav", false);
	audio->AddClipsToBank("kick", { "kick1", "kick2", "kick3", "kick4", "kick5", "kick6", "kick7", "kick8" });

	audio->AddClip("jump", L"Resources\\Audio\\Jump.wav", false);
	audio->AddClip("die", L"Resources\\Audio\\Die.wav", false);	//TODO: Replace this low-quality audio later
	audio->AddClip("stomp", L"Resources\\Audio\\Stomp.wav", false);
	audio->AddClip("skid", L"Resources\\Audio\\Skid.wav", false);

	//UI: base creates the layer, derived world fills it
	ui = std::make_unique<CUILayer>();
	CUILayer::SetCurrent(ui.get());
	LoadUI();

	LoadAudio();

	DebugOut((wchar_t*)L"[INFO] Scene Loaded Successfully.\n");
}

void CLevelScene::RegisterEntities(CEntityFactory& factory)
{
	factory.Register("SolidBlock", [](const EntityConfig& c) -> std::unique_ptr<CGameObject> {
		auto brick = std::make_unique<CBrick>(c.x, c.y, (float)c.width, (float)c.height);
		brick->SetStatic(true);
		return brick;
	});
	factory.Register("Goomba", [](const EntityConfig& c) -> std::unique_ptr<CGameObject> {
		return std::make_unique<CGoomba>(c.x, c.y);
	});
	factory.Register("Peach", [](const EntityConfig& c) -> std::unique_ptr<CGameObject> {
		return std::make_unique<CPeach>(c.x, c.y);
	});
}

void CLevelScene::Update(DWORD dt)
{
	CCamera* cam = CCamera::GetInstance();
	//size of the world area the camera sees (== screen size while zoom is 1)
	float viewWidth = cam->GetViewWidth();
	float viewHeight = cam->GetViewHeight();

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
		if (player->GetY() > cy + viewHeight + 50.0f)
		{
			//fell out of view after the death hop: restart the level
			CSceneManager::GetInstance()->ReloadCurrent();
		}
		return;
	}

	float old_cx = cam->GetCamX();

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
		if (cx + viewWidth > mapWidth) cx = (float)mapWidth - viewWidth;

		if (cy < 0) cy = 0;
		if (cy + viewHeight > mapHeight) cy = (float)mapHeight - viewHeight;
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

	//bake every dirty text BEFORE the frame starts: baking swaps render target and viewport
	if (ui) ui->Prepare();

	game->BeginFrame(BACKGROUND_COLOR);

	//world batch: sorted by texture for fewer state changes
	game->BeginSprites(D3DX10_SPRITE_SORT_TEXTURE);

	CCamera* cam = CCamera::GetInstance();

	if (gameMap != NULL) gameMap->Render(cam);
	objManager->Render(cam);

	if (player != NULL && !player->IsDeleted() && player->GetState() == CPeach::STATE_DIE)
	{
		player->Render(cam);
	}

	game->EndSprites();

	//ui batch: no sorting, drawn in submission order, on top of the world
	if (ui)
	{
		game->BeginSprites(0);
		ui->Draw(game->GetBackBufferWidth());
		game->EndSprites();
	}

	game->Present();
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