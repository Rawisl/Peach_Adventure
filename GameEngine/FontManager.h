#pragma once
#include <Windows.h>
#include <d3d10.h>
#include <d3dx10.h>
#include <map>
#include <string>
#include <tuple>

struct FontKey
{
	std::wstring face;
	int size;
	int weight;
	bool italic;

	bool operator<(const FontKey& o) const
	{
		return std::tie(face, size, weight, italic) < std::tie(o.face, o.size, o.weight, o.italic);
	}
};

class CFontManager
{
	static CFontManager* __instance;

	std::map<FontKey, ID3DX10Font*> fonts;
	ID3DX10Sprite* bakeHandler;
	ID3D10BlendState* bakeBlend;

	CFontManager() : bakeHandler(NULL), bakeBlend(NULL) {}

public:
	static CFontManager* GetInstance();

	// Returns a manager-owned cached font, or NULL if Direct3D cannot create it.
	// The returned pointer is invalidated by Clear().
	ID3DX10Font* Get(const std::wstring& face, int size, int weight = FW_NORMAL, bool italic = false);

	// Return manager-owned baking resources, or NULL if Direct3D cannot create them.
	// The returned pointers are invalidated by Clear().
	ID3DX10Sprite* GetBakeHandler();
	ID3D10BlendState* GetBakeBlend();

	// Releases all cached fonts and baking resources.
	void Clear();
};