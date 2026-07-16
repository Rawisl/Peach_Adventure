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
//CPeach* peach = NULL;

#define PEACH_START_X 10.0f

#define PEACH_START_Y 100.0f

#define PEACH_START_VX 0.1f

#define PEACH_START_VY 0.1f

#define ID_TEX_PEACH 0

#define ID_ASSETS_PEACH 136

//CMap* gameMap = NULL;

#define ID_TEX_MAP 10

#define BACKGROUND_COLOR D3DXCOLOR(235.0f/255.0f, 143.0f/255.0f, 201.0f/255.0f, 1.0f)

CPlayScene::CPlayScene(int id, LPCWSTR filePath) : CScene(id, filePath)
{
	peach = NULL;
	gameMap = NULL;
}
void CPlayScene::Load()
{

	CTextures* textures = CTextures::GetInstance(); //tạo textures

	textures->Add(ID_TEX_PEACH, L"Resources\\Peach\\Princess_Peach.png", IDB_PRINCESS_PEACH); //thêm vào 1 texture, cái texture được thêm chính là asset sheet của Peach. (ID texture: tự định nghĩa, ID của resource muốn nạp: Ở trong resource.h có định nghĩa)

	CSprites* sprites = CSprites::GetInstance(); //tạo sprites
	CAnimations* animations = CAnimations::GetInstance();

	LPTEXTURE texPeach = textures->Get(ID_TEX_PEACH); //texture của Peach chỉ Get tới ID Texture mà nó cần

	//giai đoạn cắt ảo tấm texture thành sprite và add vào sprites
	// ID đầu tiên thì tự đặt, 4 thông số tọa độ, cuối cùng là cái tấm texture mà sẽ bị cắt ảo theo các tọa độ đã nhập
// Cũ: 10, 13, 22, 30 -> Mới: 10, 13, 23, 31 (Right + 1, Bottom + 1)

	//Peach idle
	sprites->Add(100000, 10, 13, 23, 31, texPeach);

	//Peach walk
	sprites->Add(100100, 102, 13, 114, 31, texPeach);
	sprites->Add(100101, 118, 13, 131, 31, texPeach);

	//Peach skid
	sprites->Add(100400, 138, 13, 151, 31, texPeach);

	//Peach jump
	sprites->Add(100200, 66, 13, 79, 31, texPeach);

	//Peach fall
	sprites->Add(100201, 82, 13, 95, 31, texPeach);

	//Peach die
	sprites->Add(100700, 639, 35, 653, 53, texPeach);

	LPANIMATION ani;

	//Peach Idle
	ani = new CAnimation(100); //tạo ra 1 hành động với ttl của mỗi frame = 100
	ani->Add(100000);
	animations->Add(ID_ANI_PEACH_IDLE, ani);

	//Peach walk
	ani = new CAnimation(100);
	ani->Add(100100);
	ani->Add(100101);
	animations->Add(ID_ANI_PEACH_WALKING, ani);

	//Peach run -> tll bé hơn khi walk để speed nhìn nhanh hơn
	ani = new CAnimation(50);
	ani->Add(100100);
	ani->Add(100101);
	animations->Add(ID_ANI_PEACH_RUNNING, ani);

	//Peach skid
	ani = new CAnimation(100);
	ani->Add(100400);
	animations->Add(ID_ANI_PEACH_SKID, ani);

	//Peach jump
	ani = new CAnimation(100);
	ani->Add(100200);
	animations->Add(ID_ANI_PEACH_JUMP, ani);

	//peach fall
	ani = new CAnimation(100);
	ani->Add(100201);
	animations->Add(ID_ANI_PEACH_FALL, ani);

	//peach die
	ani = new CAnimation(100);
	ani->Add(100700);
	animations->Add(ID_ANI_PEACH_DIE, ani);

	// --- BẮT ĐẦU PHẦN LOAD MAP ---
	// Tham số thứ 3 (ResourceID) tạm thời để 0 vì đang đọc bằng filePath ở chế độ _DEBUG
	textures->Add(ID_TEX_MAP, L"Resources\\TileSet\\super-tilesets.png", 0);
	LPTEXTURE texMap = textures->Get(ID_TEX_MAP);

	// Tự động cắt tấm ảnh nền của Mario thành hàng trăm tile nhỏ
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

			// Áp dụng công thức cộng bù viền và khoảng cách
			int left = padding + c * (tileSize + spacing);
			int top = padding + r * (tileSize + spacing);
			int right = left + tileSize;
			int bottom = top + tileSize;

			sprites->Add(tileId, left, top, right, bottom, texMap);
		}
	}

	// Yêu cầu CMap đọc JSON và lắp ráp thế giới
	gameMap = new CMap();
	gameMap->LoadMap("Resources\\Map\\Level_0.json", texBaseId);
	// TỰ ĐỘNG HÓA SPAWN COLLISION & THỰC THỂ
	std::vector<EntityConfig> mapEntities = gameMap->GetEntities();
	for (size_t i = 0; i < mapEntities.size(); i++)
	{
		EntityConfig cfg = mapEntities[i];

		if (cfg.id == "SolidBlock") // Cờ này do CMap tự sinh ra từ IntGrid
		{
			CBrick* brick = new CBrick(cfg.x, cfg.y, (float)cfg.width, (float)cfg.height);
			objects.push_back(brick);
		}
		// Sau này thêm Goomba, Nấm, Ống nước... thì chỉ việc nhét if-else vào đây
		else if (cfg.id == "Goomba")
		{
			// objects.push_back(new CGoomba(cfg.x, cfg.y));
		}
	}
	// --- KẾT THÚC PHẦN LOAD MAP ---

	peach = new CPeach(PEACH_START_X, PEACH_START_Y);
	objects.push_back(peach);


	// Gắn bộ xử lý phím ĐỘC QUYỀN cho Scene này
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

	// (Tùy chọn): Nếu muốn camera lùi được khi quay lại cạnh trái màn hình thì mở comment ra
	/*
	if (peach->GetX() < cx)
	{
		cx = peach->GetX();
	}
	*/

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

		// PASS 1: Vẽ toàn bộ thực thể trong thế giới
		for (size_t i = 0; i < objects.size(); i++)
		{
			objects[i]->Render(CCamera::GetInstance());
		}

		// PASS 2: Vẽ giao diện đè lên trên cùng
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

	// Xóa mọi thứ thông qua list, không gọi delete peach thủ công nữa để tránh Double Free
	for (size_t i = 0; i < objects.size(); i++)
	{
		delete objects[i];
	}
	objects.clear();
	peach = NULL;

	// Giải phóng toàn bộ tài nguyên màn cũ
	CSprites::GetInstance()->Clear();
	CAnimations::GetInstance()->Clear();
	CTextures::GetInstance()->Clear();
}