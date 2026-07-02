/*Tìm hiểu về tác dụng của double buffering: https://www.youtube.com/watch?v=DIh3KlG99LY */

#include <Windows.h>
#include "EngineTest.h"
#include <d3d10.h>
#include <d3dx10.h>

#include "Map.h"

#include "Game.h"
#include "Debug.h"

#include "resource.h"
#include "Textures.h"
#include "GameSprite.h"
#include "GameSprites.h"	
#include "GameObject.h"
#include "Animations.h"
#include "SampleKeyEventHandler.h"
#include "Camera.h"
#include "Peach.h"
#include "Mario.h"
using namespace std;

#define APP_CLASS L"PeachGameWindow"
#define WINDOW_TITLE L"Peach's Adventure"
#define BACKGROUND_COLOR D3DXCOLOR(235.0f/255.0f, 143.0f/255.0f, 201.0f/255.0f, 1.0f)

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600


CPeach* peach = NULL;
#define PEACH_START_X 10.0f
#define PEACH_START_Y 100.0f
#define PEACH_START_VX 0.1f
#define PEACH_START_VY 0.1f
#define ID_TEX_PEACH 0
#define ID_ASSETS_PEACH 136
CMario* mario;
#define MARIO_START_X 200.0f
#define MARIO_START_Y 200.0f
#define MARIO_START_VX 0.2f
#define MARIO_START_VY 0.5f

CSampleKeyEventHandler* keyHandler;


LPTEXTURE texPeach = NULL;
LPTEXTURE texMario = NULL;


CMap* gameMap = NULL;
#define ID_TEX_MAP 10

//Test class Window Procedure
LRESULT CALLBACK WinProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message) // Check xem trong hàng đợi có message nào cần xử lý không
	{
	case WM_DESTROY: // Khi người dùng bấm nút X trên cửa sổ
		PostQuitMessage(0); // Gửi tin nhắn "Nghỉ chơi" (WM_QUIT)
		break;

	case WM_KEYDOWN: //trường hợp người dùng ấn phím xuống
		switch (wParam) //cái tham số được đưa vào kiểm tra chính là phím đã nhấn xuống
		{
		case VK_ESCAPE: //phím ấn xuống là escape
			PostQuitMessage(0); //thoát
			break;
		default:
			break;
		}

		// Sau này muốn xử lý chuột, phím thì viết thêm case vào đây

	default: // Những tin nhắn khác (resize, minimize...) để Windows tự lo
		return DefWindowProc(hWnd, message, wParam, lParam); // Luôn để hàm này ở cuối để window tự xử lý những phím khác không được trong code
	}
}

void LoadResources()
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
	// --- KẾT THÚC PHẦN LOAD MAP ---

	peach = new CPeach(PEACH_START_X, PEACH_START_Y);


	DebugOut((wchar_t*)L"[INFO] Texture loaded Successfully.\n");
}

void Update(DWORD dt)
{
	peach->Update(dt);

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

void Render()
{
	CGame* game = CGame::GetInstance();

	ID3D10Device* pD3DDevice = game->GetDirect3DDevice();
	IDXGISwapChain* pSwapChain = game->GetSwapChain();
	ID3D10RenderTargetView* pRenderTargetView = game->GetRenderTargetView();
	ID3DX10Sprite* spriteHandler = game->GetSpriteHandler();

	if (pD3DDevice)
	{
		// Use Alpha blending for transparent sprites
		FLOAT NewBlendFactor[4] = { 0,0,0,0 };
		pD3DDevice->OMSetBlendState(game->GetAlphaBlending(), NewBlendFactor, 0xffffffff);

		// clear the background 
		pD3DDevice->ClearRenderTargetView(pRenderTargetView, BACKGROUND_COLOR);

		// start drawing the sprites
		spriteHandler->Begin(D3DX10_SPRITE_SORT_TEXTURE);



		peach->Render(CCamera::GetInstance()); // Dùng camera thật. gọi render ở gameobject, từ đó gọi về hàm draw trong CGame, cái DrawSpritesImmediate nằm trong cGame, render ra 1 frame
		//Việc chuyển động ra sao thì ở hàm update, update frame rồi render frame đó lên, kiểu v

		//mario->Render();

		 //Uncomment this line to see how to draw a porttion of a texture  
		//game->Draw(10, 10, texPeach, 215, 120, 234, 137);

		if (gameMap != NULL)
		{
			gameMap->Render(CCamera::GetInstance());
		}


		// Finish up and send the sprites to the hardware
		spriteHandler->End();

		// display the next item in the swap chain
		pSwapChain->Present(0, 0);
	}
}

HWND CreateGameWindow(HINSTANCE hInstance, int nCmdShow, int ScreenWidth, int ScreenHeight)
{
	WNDCLASSEX wc;
	wc.cbSize = sizeof(WNDCLASSEX);

	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.hInstance = hInstance;

	wc.lpfnWndProc = (WNDPROC)WinProc; //Class xử lý hành vi của người dùng

	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_PEACHHEAD_ICON)); // Icon lớn (Taskbar + Alt-Tab)
	wc.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_PEACHHEAD_ICON)); // Icon nhỏ (Góc trái cửa sổ)
	wc.hCursor = LoadCursor(hInstance, MAKEINTRESOURCE(IDC_CURSOR)); //load trỏ chuột cho cửa sổ
	wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wc.lpszMenuName = NULL;
	wc.lpszClassName = APP_CLASS; //tên Window class

	RegisterClassEx(&wc); //đăng ký cái cửa sổ đó
	// 1. Lấy độ phân giải của màn hình máy tính đang chạy game
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	// 2. Chốt chiều cao cửa sổ game (chiếm 80% màn hình thật để không bị lẹm Taskbar)
	int windowHeight = (int)(screenHeight * 0.8f);

	// 3. Ép chiều rộng theo đúng tỉ lệ 4:3 của Mario
	int windowWidth = (int)(windowHeight * (4.0f / 3.0f));

	// 4. Tính toán tọa độ X, Y để spawn cửa sổ ngay chính giữa màn hình
	int windowX = (screenWidth - windowWidth) / 2;
	int windowY = (screenHeight - windowHeight) / 2;

	// 5. Khởi tạo Window với các biến vừa tính toán
	HWND hWnd = CreateWindow(
		L"PeachGameWindow", // Tên class (tùy ông định nghĩa)
		L"Peach's Adventure", // Tiêu đề cửa sổ
		WS_OVERLAPPEDWINDOW, // Style cửa sổ
		windowX, windowY,    // Tọa độ spawn
		windowWidth, windowHeight, // Kích thước ép chuẩn 4:3
		NULL, NULL, hInstance, NULL);

	if (!hWnd) //không tạo được thì xuất lỗi
	{
		OutputDebugString(L"[ERROR] CreateWindow failed");
		DWORD ErrCode = GetLastError();
		return FALSE;
	}

	//hiển thị và cập nhật cửa sổ
	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	SetDebugWindow(hWnd);

	return hWnd;
}

int GameRun()
{
	MSG msg;
	int done = 0;
	ULONGLONG frameStart = GetTickCount64();
	ULONGLONG tickPerFrame = 1000 / MAX_FRAME_RATE;	//set 100 max frame thì mỗi frame có 1000/100 = 10ms để sống

	//--GAME LOOP HERE--//
	while (!done)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) //kiểm tra xem có "tin nhắn" nào không, không thì chạy lệnh ở đằng sau chứ không chờ như GetMessage
		{
			if (msg.message == WM_QUIT) done = 1;

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		ULONGLONG now = GetTickCount64(); //lấy tgian hiện tại

		// dt: the time between (beginning of last frame) and now
		// this frame: the frame we are about to render
		ULONGLONG dt = now - frameStart;

		if (dt >= tickPerFrame) //nếu đã qua đủ tgian cho 1 khung hình => Tức là qua 10ms rồi thì vẽ frame mới các kiểu
		{
			frameStart = now;
			Update((DWORD)dt);

			CGame::GetInstance()->ProcessKeyboard();

			Render();
		}
		else
			Sleep((DWORD)(tickPerFrame - dt)); //nếu vẽ xong sớm quá => <10ms thì cho ngủ, đỡ tốn tài nguyên máy
	}

	return 1;
}

//REGISTER A NEW WINDOW CLASS
int WINAPI WinMain(
	//Calling Convention, must add WINAPI to avoid bugs; _In_: input tag, must have a value; _In_opt_: Input but can be NULL
	_In_ HINSTANCE hInstance, //Handle of a program instance, like an ID of Game program
	_In_opt_ HINSTANCE hPrevInstance, // prevent app from being run more than once
	_In_ LPSTR lpCmdLine, //Alias for char* (?)
	_In_ int nCmdShow //How the window's state when display for the first time - Example: 0 = Running in background, 1 = Normal,2 = Minimize, 3 = Maximize
)
{
	HWND hWnd = CreateGameWindow(hInstance, nCmdShow, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (hWnd == 0) return 0;

	CGame* game = CGame::GetInstance();
	game->Init(hWnd, hInstance);


	keyHandler = new CSampleKeyEventHandler();
	game->InitKeyboard(keyHandler);

	LoadResources();
	GameRun();

	return 0;
}

