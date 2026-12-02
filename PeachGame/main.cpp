/*Tìm hiểu về tác dụng của double buffering: https://www.youtube.com/watch?v=DIh3KlG99LY */
#include <Windows.h>
#include <d3d10.h>
#include <d3dx10.h>

#include "Game.h"
#include "Debug.h"
#include "resource.h"
#include "SceneManager.h"
#include "AudioManager.h"
#include "Camera.h"

#include "World1_1.h"

#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

#define APP_CLASS L"PeachGameWindow"
#define WINDOW_TITLE L"Peach's Adventure"

//The world is always seen through a VIEW_WIDTH x VIEW_HEIGHT window (in world pixels), whatever the screen.
//The game window is that view magnified by a whole number (see CreateGameWindow), so pixel art stays sharp
//and every player sees the same amount of the level.
#define VIEW_WIDTH 400
#define VIEW_HEIGHT 300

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

HWND CreateGameWindow(HINSTANCE hInstance, int nCmdShow)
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
	// 1. Độ phân giải màn hình thật
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	// 2. Cửa sổ cố định, không kéo giãn/phóng to.
	const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;

	//    Viền + thanh tiêu đề chiếm bao nhiêu pixel (AdjustWindowRect của một vùng client rỗng)
	RECT frame = { 0, 0, 0, 0 };
	AdjustWindowRect(&frame, style, FALSE);

	// 3. Hệ số phóng to NGUYÊN lớn nhất mà vùng chơi (400x300) vừa CẢ chiều rộng lẫn chiều cao:
	//    tối đa ~80% màn hình mỗi chiều, và cộng thêm viền vẫn không tràn ra ngoài.
	//    Chỉ dùng số nguyên: mỗi pixel game thành k x k pixel thật nên không bị nhoè hay lệch pixel.
	int maxClientWidth = min((int)(screenWidth * 0.8f), screenWidth - (int)(frame.right - frame.left));
	int maxClientHeight = min((int)(screenHeight * 0.8f), screenHeight - (int)(frame.bottom - frame.top));
	int zoom = min(maxClientWidth / VIEW_WIDTH, maxClientHeight / VIEW_HEIGHT);
	if (zoom < 1) zoom = 1;

	// 4. Vùng client đúng bằng (400k x 300k) nên backbuffer = client.
	RECT rc = { 0, 0, VIEW_WIDTH * zoom, VIEW_HEIGHT * zoom };
	AdjustWindowRect(&rc, style, FALSE);	//thêm viền + thanh tiêu đề vào kích thước cửa sổ
	int windowWidth = rc.right - rc.left;
	int windowHeight = rc.bottom - rc.top;

	// 5. Spawn cửa sổ ngay chính giữa màn hình
	int windowX = (screenWidth - windowWidth) / 2;
	int windowY = (screenHeight - windowHeight) / 2;

	// 6. Khởi tạo Window
	HWND hWnd = CreateWindow(
		L"PeachGameWindow", // Tên class
		L"Peach's Adventure", // Tiêu đề cửa sổ
		style, // Style cửa sổ
		windowX, windowY,    // Tọa độ spawn
		windowWidth, windowHeight,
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

/*
	Fixed timestep: gameplay/physics always advance in FIXED_STEP_MS slices, so a jump or a collision
	gives the same result at any frame rate. Real elapsed time goes into an accumulator and is spent
	one slice at a time; a hitch is caught up with several slices (capped by MAX_DT_MS to avoid a
	"spiral of death"). Rendering happens once per loop pass, after the slices.
*/
int GameRun()
{
	MSG msg;
	int done = 0;

	LARGE_INTEGER timeFreq;
	LARGE_INTEGER timeLast;
	LARGE_INTEGER timeNow;
	QueryPerformanceFrequency(&timeFreq);
	QueryPerformanceCounter(&timeLast);

	const LONGLONG stepTicks = timeFreq.QuadPart * FIXED_STEP_MS / 1000;
	const LONGLONG maxAccTicks = timeFreq.QuadPart * MAX_DT_MS / 1000;
	LONGLONG accTicks = 0;

	//FPS counter for the window title
	LONGLONG fpsWindowStart = timeLast.QuadPart;
	int fpsFrames = 0;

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
		accTicks += timeNow.QuadPart - timeLast.QuadPart;
		timeLast = timeNow;
		if (accTicks > maxAccTicks) accTicks = maxAccTicks;

		if (accTicks >= stepTicks)
		{
			//input first, so this frame's steps already see it
			CGame::GetInstance()->ProcessKeyboard();

			while (accTicks >= stepTicks)
			{
				CSceneManager::GetInstance()->Update(FIXED_STEP_MS);
				CAudioManager::GetInstance()->Update(FIXED_STEP_MS);
				accTicks -= stepTicks;
			}

			CSceneManager::GetInstance()->Render();

			fpsFrames++;
			if (timeNow.QuadPart - fpsWindowStart >= timeFreq.QuadPart)
			{
				DebugOutTitle(L"FPS: %d", fpsFrames);
				fpsFrames = 0;
				fpsWindowStart = timeNow.QuadPart;
			}
		}
		else
		{
			DWORD remainingMs = (DWORD)(((stepTicks - accTicks) * 1000) / timeFreq.QuadPart);
			if (remainingMs > 0) Sleep(remainingMs);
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

	//Without this, Windows with display scaling (125%, 150%...) quietly stretches the window by a non-whole factor,
	//which blurs the pixel art. Being DPI aware makes the window's pixels real screen pixels, so the whole-number
	//zoom chosen in CreateGameWindow is exactly what ends up on screen. Must run before any window is created.
	SetProcessDPIAware();

	HWND hWnd = CreateGameWindow(hInstance, nCmdShow);
	if (hWnd == 0) return 0;

	CGame* game = CGame::GetInstance();
	if (!game->Init(hWnd, hInstance)) return 0;

	//backbuffer = 400k x 300k, so this is exactly the whole number k chosen for the window
	CCamera::GetInstance()->SetSize(game->GetBackBufferWidth(), game->GetBackBufferHeight());
	CCamera::GetInstance()->SetZoom((float)(game->GetBackBufferHeight() / VIEW_HEIGHT));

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