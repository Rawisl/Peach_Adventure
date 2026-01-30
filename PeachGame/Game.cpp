#include "debug.h"
#include "Game.h"

CGame* CGame::__instance = NULL;

/* Initialize DirectX, create a Direct3D device for rendering within the window, initial Sprite library for rendering 2D images - hWnd: Application window handle */
bool CGame::Init(HWND hWnd, HINSTANCE hInstance)
{
	this->hWnd = hWnd;
	this->hInstance = hInstance;

	//lấy kích thước của cửa sổ gắn vào backbuffer
	RECT r;
	GetClientRect(hWnd, &r); //VD: 800x600 thì hàm này trả về (0,0,800,600) với (left,top,right,bottom). Sau viết vòng lặp quét pixel thì ghi <right, <bottom.

	backBufferWidth = r.right - r.left;
	backBufferHeight = r.bottom - r.top;

	// Create & clear the DXGI_SWAP_CHAIN_DESC structure
	DXGI_SWAP_CHAIN_DESC swapChainDesc;
	ZeroMemory(&swapChainDesc, sizeof(swapChainDesc));

	// Fill in the needed values
	swapChainDesc.BufferCount = 1; // Số lượng back buffer

	//kích thước back buffer	
	swapChainDesc.BufferDesc.Width = backBufferWidth;
	swapChainDesc.BufferDesc.Height = backBufferHeight;

	//dùng loại màu RGBA 8bit mỗi thứ
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;

	//sử dụng tần số quét 60Hz
	swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
	swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;

	//set mục đích dùng là để render
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

	//lệnh yêu cầu vẽ lên cửa sổ hWnd
	swapChainDesc.OutputWindow = hWnd;

	//SampleDesc: Khử răng cưa (Multisampling)
	swapChainDesc.SampleDesc.Count = 1;  // = 1 để tắt khử răng cưa
	swapChainDesc.SampleDesc.Quality = 0;

	//cho chạy chế độ cửa sổ thay vì full màn hình cho dễ debug
	swapChainDesc.Windowed = TRUE;

	// Create the D3D device and the swap chain
	HRESULT hr = D3D10CreateDeviceAndSwapChain(NULL,
		D3D10_DRIVER_TYPE_HARDWARE,
		NULL,
		0,
		D3D10_SDK_VERSION,
		&swapChainDesc,
		&pSwapChain,
		&pD3DDevice);

	if (hr != S_OK)
	{
		_com_error err(hr);
		LPCTSTR errMsg = err.ErrorMessage();

		DebugOut((wchar_t*)L"[ERROR] D3D10CreateDeviceAndSwapChain has failed %s %d %d %s\n", _W(__FILE__), __LINE__, hr, errMsg);
		return false;
	}

	// Get the back buffer from the swapchain
	ID3D10Texture2D* pBackBuffer;
	hr = pSwapChain->GetBuffer(0, __uuidof(ID3D10Texture2D), (LPVOID*)&pBackBuffer);
	if (hr != S_OK)
	{
		_com_error err(hr);
		LPCTSTR errMsg = err.ErrorMessage();
		DebugOut((wchar_t*)L"[ERROR] pSwapChain->GetBuffer has failed %s %d", _W(__FILE__), __LINE__, hr, errMsg);
		return false;
	}

	// create the render target view
	hr = pD3DDevice->CreateRenderTargetView(pBackBuffer, NULL, &pRenderTargetView);

	pBackBuffer->Release();

	if (hr != S_OK)
	{
		_com_error err(hr);
		LPCTSTR errMsg = err.ErrorMessage();
		DebugOut((wchar_t*)L"[ERROR] CreateRenderTargetView has failed %s %d", _W(__FILE__), __LINE__, hr, errMsg);
		return false;
	}

	// set the render target
	pD3DDevice->OMSetRenderTargets(1, &pRenderTargetView, NULL);

	// create and set the viewport
	D3D10_VIEWPORT viewPort;
	viewPort.Width = backBufferWidth;
	viewPort.Height = backBufferHeight;
	viewPort.MinDepth = 0.0f;
	viewPort.MaxDepth = 1.0f;
	viewPort.TopLeftX = 0;
	viewPort.TopLeftY = 0;
	pD3DDevice->RSSetViewports(1, &viewPort);


	// create the sprite object to handle sprite drawing 
	hr = D3DX10CreateSprite(pD3DDevice, 0, &spriteObject);

	if (hr != S_OK)
	{
		_com_error err(hr);
		LPCTSTR errMsg = err.ErrorMessage();
		DebugOut((wchar_t*)L"[ERROR] D3DX10CreateSprite has failed %s %d", _W(__FILE__), __LINE__, hr, errMsg);
		return false;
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


	// alpha blendesc này để tách màu giữa cái màu áo với màu nền, nếu không có thì n sẽ giữ nguyên màu nên là màu đen hoặc xanh (dù đã remove bg .png). Thử tắt cái này cho dễ hình dung
	D3D10_BLEND_DESC StateDesc;
	ZeroMemory(&StateDesc, sizeof(StateDesc));
	StateDesc.AlphaToCoverageEnable = FALSE;
	StateDesc.BlendEnable[0] = TRUE;
	StateDesc.SrcBlend = D3D10_BLEND_SRC_ALPHA;
	StateDesc.DestBlend = D3D10_BLEND_INV_SRC_ALPHA;
	StateDesc.BlendOp = D3D10_BLEND_OP_ADD;
	StateDesc.SrcBlendAlpha = D3D10_BLEND_ZERO;
	StateDesc.DestBlendAlpha = D3D10_BLEND_ZERO;
	StateDesc.BlendOpAlpha = D3D10_BLEND_OP_ADD;
	StateDesc.RenderTargetWriteMask[0] = D3D10_COLOR_WRITE_ENABLE_ALL;

	hr = pD3DDevice->CreateBlendState(&StateDesc, &this->pBlendStateAlpha);
	if (hr != S_OK)
	{
		_com_error err(hr);
		LPCTSTR errMsg = err.ErrorMessage();
		DebugOut((wchar_t*)L"[ERROR] CreateBlendState failed! %s %d", _W(__FILE__), __LINE__, hr, errMsg);
		return false;
	}
	DebugOut((wchar_t*)L"[INFO] InitDirectX has been successful\n");

	return true;
}

/*
	Utility function to wrap D3DX10CreateTextureFromFileEx
*/
LPTEXTURE CGame::LoadTexture(int ResourceID)
{
	//không làm hàm load theo cách trong sách vì cách load resource từ đường dẫn bên ngoài vào khác với load resource được nhúng thẳng vào trong project

	//tìm xem có tồn tại ID resource không
	HRSRC hResInfo = FindResource(GetModuleHandle(NULL), MAKEINTRESOURCE(ResourceID), L"PNG");
	if (!hResInfo)
	{
		DebugOut((wchar_t*)L"[ERROR] FindResource failed! Check the ", ResourceID, " or type 'PNG'\n", _W(__FILE__), __LINE__);
		return NULL;
	}

	//tồn tại thì nạp vào RAM
	HGLOBAL hResData = LoadResource(GetModuleHandle(NULL), hResInfo);
	if (!hResData)
	{
		DebugOut((wchar_t*)L"[ERROR] LoadResource failed!\n", _W(__FILE__), __LINE__);
		return NULL;
	}

	//nạp xong rồi khóa con trỏ chỉ tới dữ liệu đó trong RAM
	void* pData = LockResource(hResData);
	DWORD Size = SizeofResource(GetModuleHandle(NULL), hResInfo);

	//Nạp dữ liệu thô đó vào Card màn hình (tạo Texture)
	D3DX10_IMAGE_LOAD_INFO LoadInfo;
	ZeroMemory(&LoadInfo, sizeof(LoadInfo));
	LoadInfo.BindFlags = D3D10_BIND_SHADER_RESOURCE;
	LoadInfo.Format = DXGI_FORMAT_FROM_FILE;

	//Tạo Texture từ vùng nhớ đó (FromMemory), dùng hàm này để không quan tâm Resource Type là gì
	//Lưu trực tiếp vào biến _rsview của class
	ID3D10ShaderResourceView* gSpriteTextureRV = NULL;
	HRESULT hr = D3DX10CreateShaderResourceViewFromMemory(
		pD3DDevice,
		pData,
		Size,
		&LoadInfo,
		NULL,
		&gSpriteTextureRV,
		NULL
	);

	if (FAILED(hr))
	{
		DebugOut((wchar_t*)L"[ERROR] Failed to create texture from memory\n", _W(__FILE__), __LINE__);
		return NULL;
	}

	ID3D10Texture2D* tex = NULL;
	ID3D10Resource* pRes = NULL;
	gSpriteTextureRV->GetResource(&pRes); // Hàm này trả về ID3D10Resource*

	tex = (ID3D10Texture2D*)pRes; //-> Ép kiểu pRes về Texture2D để gán cho tex

	DebugOut((wchar_t*)L"[INFO] Texture loaded successfully!\n");

	return new CTexture(tex, gSpriteTextureRV);
}

CGame::~CGame()
{
	if (pD3DDevice) pD3DDevice->Release();
	if (pSwapChain) pSwapChain->Release();
	if (pRenderTargetView) pRenderTargetView->Release();
	if (pBlendStateAlpha) pBlendStateAlpha->Release();
	if (spriteObject) spriteObject->Release();
}

CGame* CGame::GetInstance()
{
	if (__instance == NULL) __instance = new CGame();
	return __instance;
}


int CGame::IsKeyDown(int KeyCode)
{
	return (keyStates[KeyCode] & 0x80) > 0;
}

void CGame::InitKeyboard(LPKEYEVENTHANDLER handler)
{
	HRESULT hr = DirectInput8Create(this->hInstance, DIRECTINPUT_VERSION, IID_IDirectInput8, (VOID**)&di, NULL);
	if (hr != DI_OK)
	{
		DebugOut(L"[ERROR] DirectInput8Create failed!\n");
		return;
	}

	hr = di->CreateDevice(GUID_SysKeyboard, &didv, NULL);
	if (hr != DI_OK)
	{
		DebugOut(L"[ERROR] CreateDevice failed!\n");
		return;
	}

	// Set the data format to "keyboard format" - a predefined data format 
	//
	// A data format specifies which controls on a device we
	// are interested in, and how they should be reported.
	//
	// This tells DirectInput that we will be passing an array
	// of 256 bytes to IDirectInputDevice::GetDeviceState.

	hr = didv->SetDataFormat(&c_dfDIKeyboard);

	hr = didv->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);


	// IMPORTANT STEP TO USE BUFFERED DEVICE DATA!
	//
	// DirectInput uses unbuffered I/O (buffer size = 0) by default.
	// If you want to read buffered data, you need to set a nonzero
	// buffer size.
	//
	// Set the buffer size to DINPUT_BUFFERSIZE (defined above) elements.
	//
	// The buffer size is a DWORD property associated with the device.
	DIPROPDWORD dipdw;

	dipdw.diph.dwSize = sizeof(DIPROPDWORD);
	dipdw.diph.dwHeaderSize = sizeof(DIPROPHEADER);
	dipdw.diph.dwObj = 0;
	dipdw.diph.dwHow = DIPH_DEVICE;
	dipdw.dwData = KEYBOARD_BUFFER_SIZE;

	hr = didv->SetProperty(DIPROP_BUFFERSIZE, &dipdw.diph);

	hr = didv->Acquire();
	if (hr != DI_OK)
	{
		DebugOut(L"[ERROR] DINPUT8::Acquire failed!\n");
		return;
	}

	this->keyHandler = handler;

	DebugOut(L"[INFO] Keyboard has been initialized successfully\n");
}

void CGame::ProcessKeyboard()
{
	HRESULT hr;

	// Collect all key states first
	hr = didv->GetDeviceState(sizeof(keyStates), keyStates);
	if (FAILED(hr))
	{
		// If the keyboard lost focus or was not acquired then try to get control back.
		if ((hr == DIERR_INPUTLOST) || (hr == DIERR_NOTACQUIRED))
		{
			HRESULT h = didv->Acquire();
			if (h == DI_OK)
			{
				DebugOut(L"[INFO] Keyboard re-acquired!\n");
			}
			else return;
		}
		else
		{
			DebugOut(L"[ERROR] DINPUT::GetDeviceState failed. Error: %d\n", hr);
			return;
		}
	}

	keyHandler->KeyState((BYTE*)&keyStates);

	// Collect all buffered events
	DWORD dwElements = KEYBOARD_BUFFER_SIZE;
	hr = didv->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), keyEvents, &dwElements, 0);
	if (FAILED(hr))
	{
		DebugOut(L"[ERROR] DINPUT::GetDeviceData failed. Error: %d\n", hr);
		return;
	}

	// Scan through all buffered events, check if the key is pressed or released
	for (DWORD i = 0; i < dwElements; i++)
	{
		int KeyCode = keyEvents[i].dwOfs;
		int KeyState = keyEvents[i].dwData;
		if ((KeyState & 0x80) > 0)
			keyHandler->OnKeyDown(KeyCode);
		else
			keyHandler->OnKeyUp(KeyCode);
	}
}