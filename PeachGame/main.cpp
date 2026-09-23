/*Tìm hiểu về tác dụng của double buffering: https://www.youtube.com/watch?v=DIh3KlG99LY */
#include <Windows.h>
#include "EngineTest.h"
#include <d3d10.h>
#include <d3dx10.h>

#include "Game.h"
#include "Debug.h"
#include "resource.h"
#include "SceneManager.h"
#include "AudioManager.h"

#include "World1_1.h"

#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

#define APP_CLASS L"PeachGameWindow"
#define WINDOW_TITLE L"Peach's Adventure"
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

LRESULT CALLBACK WinProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	case WM_KEYDOWN:
		if (wParam == VK_ESCAPE) { PostQuitMessage(0); return 0; }
		break;
	}
	return DefWindowProc(hWnd, message, wParam, lParam);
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
		L"PeachGameWindow", // Tên class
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

	LARGE_INTEGER timeFreq;
	LARGE_INTEGER timeStart;
	LARGE_INTEGER timeNow;
	QueryPerformanceFrequency(&timeFreq);
	QueryPerformanceCounter(&timeStart);

	LONGLONG ticksPerFrame = timeFreq.QuadPart / MAX_FRAME_RATE;

	timeBeginPeriod(1);

	while (!done)
	{
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				done = 1;
				break;
			}
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		if (done) break;

		QueryPerformanceCounter(&timeNow);
		LONGLONG dtTicks = timeNow.QuadPart - timeStart.QuadPart;

		if (dtTicks >= ticksPerFrame)
		{
			//reverse ticks into mili-secs
			DWORD dt = (DWORD)((dtTicks * 1000) / timeFreq.QuadPart);
			timeStart = timeNow;

			CSceneManager::GetInstance()->Update(dt);
			CAudioManager::GetInstance()->Update(dt);
			CGame::GetInstance()->ProcessKeyboard();
			CSceneManager::GetInstance()->Render();

			if (dt > 0)
			{
				DebugOutTitle(L"FPS: %d", 1000 / dt);
			}
		}
		else
		{
			LONGLONG remainingTicks = ticksPerFrame - dtTicks;
			DWORD remainingMs = (DWORD)((remainingTicks * 1000) / timeFreq.QuadPart);

			if (remainingMs > 0)
			{
				Sleep(remainingMs);
			}
		}
	}

	timeEndPeriod(1);
	return 1;
}

int WINAPI WinMain(
	_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPSTR lpCmdLine,
	_In_ int nCmdShow
)
{
	srand((unsigned int)time(NULL));   // seed once per process run

	HWND hWnd = CreateGameWindow(hInstance, nCmdShow, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (hWnd == 0) return 0;

	CGame* game = CGame::GetInstance();
	if (!game->Init(hWnd, hInstance)) return 0;

	// Truyền NULL vì SceneManager sẽ tự động đắp KeyHandler của Scene vào sau
	game->InitKeyboard(NULL);

	// Khởi tạo SceneManager và nạp màn chơi đầu tiên
	CSceneManager* sceneManager = CSceneManager::GetInstance();

	sceneManager->AddScene(1, new CWorld1_1(1, L"Resources\\Map\\Level_0.json"));
	// Khi gọi hàm này, CPlaySceneKeyHandler sẽ được nạp vào thay thế chỗ NULL ở trên
	sceneManager->SwitchScene(1);

	GameRun();

	CSceneManager::GetInstance()->Shutdown();
	CAudioManager::GetInstance()->Clear();
	delete CGame::GetInstance();

	return 0;
}