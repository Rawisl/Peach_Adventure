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

	// Returns the running scene's layer, or NULL between scenes.
	static CUILayer* Current() { return current; }
	static void SetCurrent(CUILayer* l) { current = l; }

	// Adds named screen-space text, replacing an item with the same name.
	// Returns NULL for an empty name. Remove, Clear, or replacement invalidates the returned pointer.
	CTextSprite* Add(const std::string& name, const std::wstring& text, const TextStyle& style,
		float x, float y, UIAnchor anchor = UIAnchor::TOP_LEFT);

	// Adds text that removes itself after ttlMs; non-positive lifetimes are ignored.
	void AddTemp(const std::wstring& text, const TextStyle& style, float x, float y,
		int ttlMs, UISpace space = UISpace::SCREEN);

	// Returns the named text, or NULL when the name is empty or not found.
	CTextSprite* Get(const std::string& name);
	void SetVisible(const std::string& name, bool visible);
	void SetPosition(const std::string& name, float x, float y);
	void Remove(const std::string& name);

	// Transfers ownership to the layer and returns a pointer valid until Clear or destruction.
	IUIElement* AddWidget(std::unique_ptr<IUIElement> widget);
	void Clear();

	void Update(DWORD dt);              // expire temp texts, update widgets
	void Prepare();                     // prepare texts and widgets outside sprite Begin/End
	void Draw(int screenWidth);         // submit visible texts in item order, then widgets, inside the UI batch
};