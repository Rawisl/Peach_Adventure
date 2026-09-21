#pragma once
#include <Windows.h>
#include <memory>
#include <string>
#include <vector>
#include "GameSprites.h"

enum class UIAnchor { TOP_LEFT, TOP_CENTER, TOP_RIGHT };
enum class UISpace { SCREEN, WORLD };

// A UI piece that owns its own sprites (dialogue box, menu, ...).
// The layer calls Update, then Prepare (outside Begin/End), then Draw (inside the UI batch).
class IUIElement
{
public:
	virtual ~IUIElement() {}
	virtual void Update(DWORD dt) {}
	virtual void Prepare() = 0;
	virtual void Draw(int screenWidth) = 0;
};

// Owns all texts and widgets of the current scene. Destroying the layer frees everything.
class CUILayer
{
	struct Item
	{
		std::string name;                      // empty for temporary texts
		std::unique_ptr<CTextSprite> sprite;
		float x, y;                            // offset from the anchor (SCREEN) or world top-left (WORLD)
		UIAnchor anchor;
		UISpace space;
		int ttlMs;                             // < 0 = permanent
		bool visible;

		Item(const std::string& n, std::unique_ptr<CTextSprite> s, float px, float py,
			UIAnchor a, UISpace sp, int ttl)
			: name(n), sprite(std::move(s)), x(px), y(py), anchor(a), space(sp), ttlMs(ttl), visible(true) {
		}
	};

	std::vector<Item> items;                   // draw order = add order
	std::vector<std::unique_ptr<IUIElement>> widgets;

	static CUILayer* current;

	Item* Find(const std::string& name);

public:
	CUILayer() {}
	~CUILayer();

	CUILayer(const CUILayer&) = delete;
	CUILayer& operator=(const CUILayer&) = delete;

	// Layer of the running scene, so any class can add text. Always check for NULL:
	// it is empty between scenes.
	static CUILayer* Current() { return current; }
	static void SetCurrent(CUILayer* l) { current = l; }

	// Named text. Adding an existing name replaces it.
	// Do NOT store the returned pointer across frames: Remove/Clear/replace invalidates it.
	// Call Get(name) again when needed.
	CTextSprite* Add(const std::string& name, const std::wstring& text, const TextStyle& style,
		float x, float y, UIAnchor anchor = UIAnchor::TOP_LEFT);

	// Fire-and-forget text that removes itself after ttlMs (damage numbers, notifications).
	void AddTemp(const std::wstring& text, const TextStyle& style, float x, float y,
		int ttlMs, UISpace space = UISpace::SCREEN);

	CTextSprite* Get(const std::string& name);
	void SetVisible(const std::string& name, bool visible);
	void SetPosition(const std::string& name, float x, float y);
	void Remove(const std::string& name);

	IUIElement* AddWidget(std::unique_ptr<IUIElement> widget);
	void Clear();

	void Update(DWORD dt);              // expire temp texts, update widgets
	void Prepare();                     // bake everything dirty. MUST be outside Begin/End
	void Draw(int screenWidth);         // draw only, no GPU state changes
};