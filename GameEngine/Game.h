#pragma once
#include <Windows.h>
#include <d3d10.h>
#include <d3dx10.h>
#include "Texture.h"
//gameplay/physics advance in fixed slices of this many ms (see GameRun): same result at any frame rate
#define FIXED_STEP_MS 16
//max real time (ms) one loop pass may catch up on after a hitch (drag/alt-tab/breakpoint); stops a spiral of death
#define MAX_DT_MS 50

#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

#include "KeyEventHandler.h"

#define KEYBOARD_BUFFER_SIZE 1024
#define KEYBOARD_STATE_SIZE 256
//GAME FRAMEWORK
class CGame
{
	static CGame* __instance;
	HWND hWnd;									// Window handle

	int backBufferWidth = 0;					// Backbuffer width & height, will be set during Direct3D initialization
	int backBufferHeight = 0;

	ID3D10Device* pD3DDevice = NULL;
	IDXGISwapChain* pSwapChain = NULL;
	ID3D10RenderTargetView* pRenderTargetView = NULL;
	ID3D10BlendState* pBlendStateAlpha = NULL;			// To store alpha blending state

	ID3D10SamplerState* pPointSamplerState = NULL;

	ID3DX10Sprite* spriteObject = NULL;				// Sprite handling object 


	LPDIRECTINPUT8       di;		// The DirectInput object         
	LPDIRECTINPUTDEVICE8 didv;		// The keyboard device 

	BYTE  keyStates[KEYBOARD_STATE_SIZE];			// DirectInput keyboard state buffer 
	DIDEVICEOBJECTDATA keyEvents[KEYBOARD_BUFFER_SIZE];		// Buffered keyboard data

	LPKEYEVENTHANDLER keyHandler;

	HINSTANCE hInstance;

public:
	// Init DirectX, Sprite Handler
	bool Init(HWND hWnd, HINSTANCE hInstance);

	//
	// Draw a portion or ALL the texture at position (x,y) on the screen
	// rect : if NULL, the whole texture will be drawn
	//        if NOT NULL, only draw that portion of the texture 
	void Draw(float x, float y, LPTEXTURE tex, RECT* rect = NULL);

	void Draw(float x, float y, LPTEXTURE tex, int l, int t, int r, int b)
	{
		RECT rect;
		rect.left = l;
		rect.top = t;
		rect.right = r;
		rect.bottom = b;
		this->Draw(x, y, tex, &rect);
	}

	LPTEXTURE LoadTexture(LPCWSTR filePath);

	//
	// Frame helpers: the D3D calls every frame needs, in one place.
	//   BeginFrame   : alpha blending on + clear the back buffer
	//   BeginSprites : start a sprite batch with the point sampler (crisp pixel art)
	//   EndSprites   : flush that batch
	//   Present      : show the finished frame
	// Anything that bakes into another render target (CUILayer::Prepare) must run BEFORE BeginFrame.
	//
	void BeginFrame(const D3DXCOLOR& clearColor);
	void BeginSprites(UINT sortFlags = 0);
	void EndSprites();
	void Present();

	void SetKeyHandler(LPKEYEVENTHANDLER handler) { this->keyHandler = handler; }

	ID3D10Device* GetDirect3DDevice() { return this->pD3DDevice; }
	IDXGISwapChain* GetSwapChain() { return this->pSwapChain; }
	ID3D10RenderTargetView* GetRenderTargetView() { return this->pRenderTargetView; }
	ID3DX10Sprite* GetSpriteHandler() { return this->spriteObject; }
	ID3D10BlendState* GetAlphaBlending() { return pBlendStateAlpha; };
	ID3D10SamplerState* GetPointSamplerState() { return pPointSamplerState; } //getter for sampler

	int GetBackBufferWidth() { return backBufferWidth; }
	int GetBackBufferHeight() { return backBufferHeight; }

	static CGame* GetInstance();

	// Keyboard related functions 
	void InitKeyboard(LPKEYEVENTHANDLER handler);
	int IsKeyDown(int KeyCode);
	void ProcessKeyboard();

	~CGame();
};

