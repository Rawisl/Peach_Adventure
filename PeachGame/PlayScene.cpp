#include "pch.h"
#include "PlayScene.h"

#include "Textures.h"
#include "GameSprites.h"
#include "Animations.h"
#include "Game.h"
#include "Camera.h"
#include "Debug.h"
#include "resource.h"
#include "PlaySceneKeyHandler.h"
#include "Brick.h"
#include "Goomba.h" // Thêm include Goomba
#include <string>
#include "AssetManager.h"

#define PEACH_START_X 10.0f
#define PEACH_START_Y 100.0f
#define PEACH_START_VX 0.1f
#define PEACH_START_VY 0.1f

// Cập nhật ID sang dạng chuỗi
#define ID_TEX_PEACH "tex_peach"
#define ID_ASSETS_PEACH 136

#define ID_TEX_MAP "tex_map"

#define BACKGROUND_COLOR D3DXCOLOR(235.0f/255.0f, 143.0f/255.0f, 201.0f/255.0f, 1.0f)

CPlayScene::CPlayScene(int id, LPCWSTR filePath) : CScene(id, filePath)
{
	peach = NULL;
	gameMap = NULL;
}

void CPlayScene::Load()
{
	CTextures* textures = CTextures::GetInstance();

	CSprites* sprites = CSprites::GetInstance();
	CAnimations* animations = CAnimations::GetInstance();

	// Load toàn bộ dữ liệu Peach và Goomba từ JSON
	CAssetManager::GetInstance()->LoadAssets("Resources\\Peach\\peach_data.json");
	CAssetManager::GetInstance()->LoadAssets("Resources\\Enemy\\goomba_data.json");

	// --- BẮT ĐẦU PHẦN LOAD MAP ---
	textures->Add(ID_TEX_MAP, L"Resources\\TileSet\\super-tilesets.png", 0);
	LPTEXTURE texMap = textures->Get(ID_TEX_MAP);

	int texBaseId = 2000;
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

			// Ép kiểu tileId sang chuỗi để tương thích với CSprites
			sprites->Add(std::to_string(tileId), left, top, right, bottom, texMap);
		}
	}

	gameMap = new CMap();
	gameMap->LoadMap("Resources\\Map\\Level_0.json", texBaseId);

	std::vector<EntityConfig> mapEntities = gameMap->GetEntities();
	for (size_t i = 0; i < mapEntities.size(); i++)
	{
		EntityConfig cfg = mapEntities[i];

		if (cfg.id == "SolidBlock")
		{
			CBrick* brick = new CBrick(cfg.x, cfg.y, (float)cfg.width, (float)cfg.height);
			objects.push_back(brick);
		}
		else if (cfg.id == "Goomba")
		{
			CGoomba* goomba = new CGoomba(cfg.x, cfg.y);
			objects.push_back(goomba);
		}
	}
	// --- KẾT THÚC PHẦN LOAD MAP ---

	peach = new CPeach(PEACH_START_X, PEACH_START_Y);
	objects.push_back(peach);

	this->keyHandler = new CPlaySceneKeyHandler(this);

	DebugOut((wchar_t*)L"[INFO] Texture loaded Successfully.\n");
}

void CPlayScene::Update(DWORD dt)
{
	//Duyệt qua TẤT CẢ object và truyền mảng objects vào cho chúng nó tự xét va chạm
	for (size_t i = 0; i < objects.size(); i++)
	{
		objects[i]->Update(dt, &objects);
	}

	// --- THUẬT TOÁN CAMERA PUSH BOX ---
	CCamera* cam = CCamera::GetInstance();
	float cx = cam->GetCamX();
	float cy = cam->GetCamY();

	// 1. Lấy chiều rộng màn hình THẬT đã render (tránh dùng hardcode 800)
	int screenWidth = CGame::GetInstance()->GetBackBufferWidth();

	// 2. Xác định điểm chốt (Push Line) - nằm ngay giữa màn hình
	float push_line = cx + (screenWidth / 2.0f);

	// 3. Logic đẩy (Chỉ đẩy tới, giống Mario Bros gốc)
	if (peach->GetX() > push_line)
	{
		cx = peach->GetX() - (screenWidth / 2.0f);
	}

	// 4. Khóa trục Y (chỉ bám theo khi cần thiết, tạm thời set 0)
	cy = 0.0f;

	cam->SetCamPos(cx, cy);
}

void CPlayScene::Render()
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

		pD3DDevice->ClearRenderTargetView(pRenderTargetView, BACKGROUND_COLOR);

		spriteHandler->Begin(D3DX10_SPRITE_SORT_TEXTURE);

		if (gameMap != NULL) gameMap->Render(CCamera::GetInstance());

		for (size_t i = 0; i < objects.size(); i++)
		{
			objects[i]->Render(CCamera::GetInstance());
		}

		for (size_t i = 0; i < objects.size(); i++)
		{
			objects[i]->RenderUI();
		}

		spriteHandler->End();
		pSwapChain->Present(0, 0);
	}
}

void CPlayScene::Unload()
{
	DebugOut(L"[INFO] Scene %d unloaded!\n", this->id);
	if (gameMap != NULL) delete gameMap;
	gameMap = NULL;

	for (size_t i = 0; i < objects.size(); i++)
	{
		delete objects[i];
	}
	objects.clear();
	peach = NULL;

	CSprites::GetInstance()->Clear();
	CAnimations::GetInstance()->Clear();
	CTextures::GetInstance()->Clear();
}