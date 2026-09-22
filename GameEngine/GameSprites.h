#pragma once
#include <Windows.h>
#include <unordered_map>
#include <d3dx10.h>

#include "Texture.h"
#include "GameSprite.h"
/*
	Manage sprites
*/
class CSprites
{
	static CSprites* __instance;
	std::unordered_map<int, LPSPRITE> sprites;

public:
	void Add(int id, int left, int top, int right, int bottom, LPTEXTURE tex);
	LPSPRITE Get(int id);
	void Clear();
	static CSprites* GetInstance();
};

// Everything that defines how one text looks. Each CTextSprite has its own copy.
struct TextStyle
{
	std::wstring face = L"Arial";
	int size = 16;
	int weight = FW_NORMAL;
	bool italic = false;
	D3DXCOLOR color = D3DXCOLOR(1, 1, 1, 1);

	bool outline = false;
	D3DXCOLOR outlineColor = D3DXCOLOR(0, 0, 0, 1);
	int outlineThickness = 1;      // whole pixels, clamped to [1, 8]

	int maxWidth = 0;              // 0 = single line, no wrap; > 0 = word wrap at this width (pixels)
	UINT align = DT_LEFT;          // DT_LEFT / DT_CENTER / DT_RIGHT, only meaningful with maxWidth > 0
};

// Text rendered once into its own texture, then drawn as a normal sprite.
//
// Usage contract:
//   SetText / SetStyle   -> mark dirty, no GPU work
//   Prepare()            -> re-bake if dirty. MUST be called outside any sprite Begin/End
//   DrawScreen/DrawWorld -> only draws, never bakes
//   GetWidth/GetHeight   -> size of the last bake (valid after Prepare)
class CTextSprite
{
private:
	std::wstring text;
	TextStyle style;
	float alpha;

	LPTEXTURE cachedTexture;         // owned
	ID3D10RenderTargetView* rtv;     // owned
	int width, height;               // used region inside cachedTexture
	bool isDirty;

	int OutlineWidth() const;
	bool CreateTarget(int w, int h);
	void ReleaseGPU();
	void Bake();
	D3DX10_SPRITE MakeSprite();

public:
	CTextSprite(const std::wstring& text, const TextStyle& style);
	~CTextSprite() { ReleaseGPU(); }

	CTextSprite(const CTextSprite&) = delete;
	CTextSprite& operator=(const CTextSprite&) = delete;

	void SetText(const std::wstring& t) { if (text != t) { text = t; isDirty = true; } }
	const std::wstring& GetText() const { return text; }

	void SetStyle(const TextStyle& s) { style = s; isDirty = true; }
	const TextStyle& GetStyle() const { return style; }

	// alpha is applied at draw time, no re-bake (free fade in/out)
	void SetAlpha(float a) { alpha = a; }

	void Prepare() { if (isDirty) Bake(); }

	int GetWidth() const { return width; }
	int GetHeight() const { return height; }

	// x, y = top-left. Screen space: ignores the camera.
	void DrawScreen(float x, float y);
	// x, y = top-left in world space: goes through the camera matrix.
	void DrawWorld(float x, float y);
};

typedef CTextSprite* LPTEXTSPRITE;