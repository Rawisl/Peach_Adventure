/*Tìm hiểu về tác dụng của double buffering: https://www.youtube.com/watch?v=DIh3KlG99LY */

#include <Windows.h>
#include "resource.h"
#include "Debug.h"
#include "GameSprite.h"

#include <d3d10.h>
#include <d3dx10.h>

#include <signal.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include <stdlib.h>

#include <comdef.h>


#define APP_CLASS L"PeachGameWindow"
#define WINDOW_TITLE L"Peach's Adventure"
#define BACKGROUND_COLOR D3DXCOLOR(235.0f/255.0f, 143.0f/255.0f, 201.0f/255.0f, 1.0f)

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define MAX_FRAME_RATE 100

HWND hWnd = 0;

int BackBufferWidth = 0;
int BackBufferHeight = 0;
// --- KHAI BÁO BIẾN TOÀN CỤC ---
ID3D10Device* pD3DDevice = NULL; // con trỏ chỉ đến device
IDXGISwapChain* pSwapChain = NULL; //quản lý BackBuffer và FrontBuffer (Double buffering cho hình không nhấp nháy)
ID3D10RenderTargetView* pRenderTargetView = NULL; //giá vẽ lên vùng mục tiêu
ID3DX10Sprite* spriteObject = NULL;				// Sprite handling object 


#define PEACH_START_X 8.0f
#define PEACH_START_Y 200.0f
#define PEACH_START_VX 5.0f
#define PEACH_WIDTH 144.0f
#define PEACH_HEIGHT 144.0f

ID3D10Texture2D* texPeach = NULL;				// Texture object để lấy texture của Peach
D3DX10_SPRITE spritePeach;
ID3D10ShaderResourceView* pTexturePeach = NULL; // Biến chứa ảnh Peach
float peach_x = PEACH_START_X;
float peach_vx = PEACH_START_VX;
float peach_y = PEACH_START_Y;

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
	wc.hIconSm = NULL;

	RegisterClassEx(&wc); //đăng ký cái cửa sổ đó

	HWND hWnd =
		CreateWindow(
			APP_CLASS,
			WINDOW_TITLE,
			WS_OVERLAPPEDWINDOW, // Kiểu hiển thị khi mới chạy cửa sổ: WS_EX_TOPMOST | WS_VISIBLE | WS_POPUP,... <- thử để hiểu
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			ScreenWidth,
			ScreenHeight,
			NULL,
			NULL,
			hInstance,
			NULL);

	if (!hWnd) //không tạo được thì xuất lỗi
	{
		OutputDebugString(L"[ERROR] CreateWindow failed");
		DWORD ErrCode = GetLastError();
		return FALSE;
	}

	//hiển thị và cập nhật cửa sổ
	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	return hWnd;
}

void LoadResources()
{
	// BƯỚC 1: Tìm vị trí cục dữ liệu trong file .exe
		// Lưu ý tham số thứ 3: L"PNG". Đây là tên cái thư mục bạn thấy trong Resource View (cột bên phải)
	HRSRC hResInfo = FindResource(GetModuleHandle(NULL), MAKEINTRESOURCE(IDB_PEACHHEAD_PNG), L"PNG");

	if (!hResInfo)
	{
		DebugOut((wchar_t*)L"[ERROR] FindResource failed! Kiểm tra lại IDB_PNG1 hoặc Type 'PNG'\n");
		return;
	}

	// BƯỚC 2: Nạp dữ liệu vào bộ nhớ RAM
	HGLOBAL hResData = LoadResource(GetModuleHandle(NULL), hResInfo);
	if (!hResData)
	{
		DebugOut((wchar_t*)L"[ERROR] LoadResource failed!\n");
		return;
	}

	// BƯỚC 3: Khóa và lấy con trỏ trỏ tới dữ liệu đó
	void* pData = LockResource(hResData);
	DWORD size = SizeofResource(GetModuleHandle(NULL), hResInfo);

	// BƯỚC 4: Tạo Texture từ vùng nhớ đó (FromMemory)
	// Hàm này xịn hơn FromResource vì nó nhận dữ liệu thô, không quan tâm Resource Type là gì
	HRESULT hr = D3DX10CreateShaderResourceViewFromMemory(
		pD3DDevice,
		pData,
		size,
		NULL,
		NULL,
		&pTexturePeach,
		NULL
	);

	if (FAILED(hr))
	{
		DebugOut((wchar_t*)L"[ERROR] Failed to create texture from memory\n");
		return;
	}

	// Lấy kích thước ảnh để dùng sau này
	ID3D10Resource* res = NULL;
	pTexturePeach->GetResource(&res);

	ID3D10Texture2D* tex2D = (ID3D10Texture2D*)res;
	D3D10_TEXTURE2D_DESC desc;
	tex2D->GetDesc(&desc);

	res->Release();

	// Thiết lập Sprite
	spritePeach.pTexture = pTexturePeach;
	spritePeach.TexCoord.x = 0; spritePeach.TexCoord.y = 0; //lấy ảnh từ tọa độ (0,0)
	spritePeach.TexSize.x = 1.0f; spritePeach.TexSize.y = 1.0f; //lấy full ảnh, tỉ lệ 1:1
	spritePeach.TextureIndex = 0;
	spritePeach.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f); //giữ nguyên m

	DebugOut((wchar_t*)L"[INFO] Texture loaded Successfully. Size: %d x %d\n", desc.Width, desc.Height);
}

void InitDirectX(HWND hWnd)
{
	//lấy kích thước của cửa sổ gắn vào backbuffer
	RECT r;
	GetClientRect(hWnd, &r); //VD: 800x600 thì hàm này trả về (0,0,800,600) với (left,top,right,bottom). Sau viết vòng lặp quét pixel thì ghi <right, <bottom.

	BackBufferWidth = r.right - r.left;
	BackBufferHeight = r.bottom - r.top;

	// Create & clear the DXGI_SWAP_CHAIN_DESC structure
	DXGI_SWAP_CHAIN_DESC swapChainDesc;
	ZeroMemory(&swapChainDesc, sizeof(swapChainDesc));

	//----FILL IN THE NEEDED VALUES----///
	swapChainDesc.BufferCount = 1; // Số lượng back buffer

	//kích thước back buffer	
	swapChainDesc.BufferDesc.Width = BackBufferWidth;
	swapChainDesc.BufferDesc.Height = BackBufferHeight;

	//dùng loại màu RGBA 8bit mỗi thứ
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;

	//sử dụng tần số quét 60Hz
	swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
	swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;

	//set mục đích dùng là để render
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

	//lệnh yêu cầu vẽ lên cửa sổ hWnd
	swapChainDesc.OutputWindow = hWnd;

	// SampleDesc: Khử răng cưa (Multisampling)
	swapChainDesc.SampleDesc.Count = 1; // = 1 để tắt khử răng cưa
	swapChainDesc.SampleDesc.Quality = 0;

	//cho chạy chế độ cửa sổ thay vì full màn hình cho dễ debug
	swapChainDesc.Windowed = TRUE;

	HRESULT hr = S_OK;

	// Create the D3D device and the swap chain
	hr = D3D10CreateDeviceAndSwapChain(NULL,
		D3D10_DRIVER_TYPE_HARDWARE,
		NULL,
		0,
		D3D10_SDK_VERSION,
		&swapChainDesc,
		&pSwapChain,
		&pD3DDevice);
	if (FAILED(hr)) return;

	// Get the back buffer from the swapchain
	ID3D10Texture2D* pBackBuffer;
	hr = pSwapChain->GetBuffer(0, __uuidof(ID3D10Texture2D), (LPVOID*)&pBackBuffer);
	if (hr != S_OK)
	{
		DebugOut((wchar_t*)L"[ERROR] pSwapChain->GetBuffer has failed %s %d", _W(__FILE__), __LINE__);
		return;
	}

	// create the render target view (Để tô màu được)
	hr = pD3DDevice->CreateRenderTargetView(pBackBuffer, NULL, &pRenderTargetView);

	// release the back buffer
	pBackBuffer->Release();

	// Make sure the render target view was created successfully
	if (hr != S_OK)
	{
		DebugOut((wchar_t*)L"[ERROR] CreateRenderTargetView has failed %s %d", _W(__FILE__), __LINE__);
		return;
	}

	// set the render target
	pD3DDevice->OMSetRenderTargets(1, &pRenderTargetView, NULL);
	// create and set the viewport
	D3D10_VIEWPORT viewPort;
	viewPort.Width = BackBufferWidth;
	viewPort.Height = BackBufferHeight;
	viewPort.MinDepth = 0.0f;
	viewPort.MaxDepth = 1.0f;
	viewPort.TopLeftX = 0;
	viewPort.TopLeftY = 0;
	pD3DDevice->RSSetViewports(1, &viewPort);


	// create the sprite object to handle sprite drawing 
	hr = D3DX10CreateSprite(pD3DDevice, 0, &spriteObject);

	// Make sure the sprite creation was successful
	if (hr != S_OK)
	{
		DebugOut((wchar_t*)L"[ERROR] D3DX10CreateSprite has failed %s %d", _W(__FILE__), __LINE__);
		return;
	}

	D3DXMATRIX matProjection;

	// Create the projection matrix using the values in the viewport
	D3DXMatrixOrthoOffCenterLH(&matProjection,
		(float)viewPort.TopLeftX,
		(float)viewPort.Width,
		(float)viewPort.TopLeftY,
		(float)viewPort.Height,
		0.1f,
		10);
	hr = spriteObject->SetProjectionTransform(&matProjection);




	DebugOut((wchar_t*)L"[INFO] InitDirectX has been successful\n");

	return;
}

void Render()
{
	if (pD3DDevice)
	{
		// clear the target buffer and set background color
		pD3DDevice->ClearRenderTargetView(pRenderTargetView, BACKGROUND_COLOR);

		// --Sau vẽ mario với peach ở đây-- //
		// --- 1. LOGIC DI CHUYỂN (Thêm đoạn này vào) ---
		peach_x += peach_vx; // Cộng vận tốc vào vị trí

		// Xử lý đụng tường (Bounce)
		// Trừ đi chiều rộng ảnh (PEACH_WIDTH) để nó không chạy lố ra ngoài mới quay đầu
		if (peach_x > BackBufferWidth - PEACH_WIDTH || peach_x < 0)
		{
			peach_vx = -peach_vx; // Đảo chiều
		}
		// --- 2. VẼ ---
		if (spriteObject && pTexturePeach) // Chỉ vẽ khi đã load được ảnh
		{
			spriteObject->Begin(D3DX10_SPRITE_SORT_TEXTURE);

			D3DX10_SPRITE spriteToDraw = spritePeach; // Copy thông số ra biến tạm để vẽ

			// Tạo ma trận vị trí
			D3DXMATRIX matTranslation;
			// Lưu ý: Tọa độ Y trong code ông đang để (BackBufferHeight - peach_y)
			// Nghĩa là gốc 0 nằm ở dưới đáy màn hình.
			D3DXMatrixTranslation(&matTranslation, peach_x, (BackBufferHeight - peach_y), 0.1f);

			// Tạo ma trận kích thước
			D3DXMATRIX matScaling;
			D3DXMatrixScaling(&matScaling, PEACH_WIDTH, PEACH_HEIGHT, 1.0f);

			// Nhân 2 ma trận: Kích thước trước -> Vị trí sau
			spriteToDraw.matWorld = (matScaling * matTranslation);

			spriteObject->DrawSpritesImmediate(&spriteToDraw, 1, 0, 0);

			spriteObject->End();
		}
		//Đưa hình lên màn hình
		pSwapChain->Present(0, 0);
	}
}

void Cleanup() //dọn dẹp sau khi tắt game
{
	if (pRenderTargetView) pRenderTargetView->Release();
	if (pSwapChain) pSwapChain->Release();
	if (pD3DDevice) pD3DDevice->Release();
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
			//Update((DWORD)dt);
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
	hWnd = CreateGameWindow(hInstance, nCmdShow, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (hWnd == 0) return 0;

	InitDirectX(hWnd);

	LoadResources();
	GameRun();
	Cleanup();
	// Initialize the window

	return 0;
}

