#include "pch.h"
#include "UILayer.h"

CUILayer* CUILayer::current = NULL;

namespace
{
	const int FADE_OUT_MS = 250;   // temp texts fade during their last 250 ms
}

CUILayer::~CUILayer()
{
	if (current == this) current = NULL;
}

CUILayer::Item* CUILayer::Find(const std::string& name)
{
	if (name.empty()) return NULL;
	for (auto& it : items)
		if (it.name == name) return &it;
	return NULL;
}

CTextSprite* CUILayer::Add(const std::string& name, const std::wstring& text, const TextStyle& style,
	float x, float y, UIAnchor anchor)
{
	if (name.empty()) return NULL;

	Remove(name);   // same name replaces, so no duplicate stays alive
	items.emplace_back(name, std::make_unique<CTextSprite>(text, style), x, y,
		anchor, UISpace::SCREEN, -1);
	return items.back().sprite.get();
}

void CUILayer::AddTemp(const std::wstring& text, const TextStyle& style, float x, float y,
	int ttlMs, UISpace space)
{
	if (ttlMs <= 0) return;

	items.emplace_back(std::string(), std::make_unique<CTextSprite>(text, style), x, y,
		UIAnchor::TOP_LEFT, space, ttlMs);
}

CTextSprite* CUILayer::Get(const std::string& name)
{
	Item* it = Find(name);
	return it ? it->sprite.get() : NULL;
}

void CUILayer::SetVisible(const std::string& name, bool visible)
{
	if (Item* it = Find(name)) it->visible = visible;
}

void CUILayer::SetPosition(const std::string& name, float x, float y)
{
	if (Item* it = Find(name)) { it->x = x; it->y = y; }
}

void CUILayer::Remove(const std::string& name)
{
	if (name.empty()) return;
	for (size_t i = 0; i < items.size(); i++)
	{
		if (items[i].name == name)
		{
			items.erase(items.begin() + i);   // unique_ptr frees the CTextSprite and its GPU resources
			return;
		}
	}
}

IUIElement* CUILayer::AddWidget(std::unique_ptr<IUIElement> widget)
{
	widgets.push_back(std::move(widget));
	return widgets.back().get();
}

void CUILayer::Clear()
{
	items.clear();
	widgets.clear();
}

void CUILayer::Update(DWORD dt)
{
	for (size_t i = 0; i < items.size(); )
	{
		Item& it = items[i];
		if (it.ttlMs >= 0)
		{
			it.ttlMs -= (int)dt;
			if (it.ttlMs <= 0)
			{
				items.erase(items.begin() + i);
				continue;
			}
			if (it.ttlMs < FADE_OUT_MS)
				it.sprite->SetAlpha((float)it.ttlMs / (float)FADE_OUT_MS);
		}
		i++;
	}

	for (auto& w : widgets) w->Update(dt);
}

void CUILayer::Prepare()
{
	for (auto& it : items) it.sprite->Prepare();
	for (auto& w : widgets) w->Prepare();
}

void CUILayer::Draw(int screenWidth)
{
	for (auto& it : items)
	{
		if (!it.visible) continue;

		if (it.space == UISpace::WORLD)
		{
			it.sprite->DrawWorld(it.x, it.y);
			continue;
		}

		float px = it.x;
		float w = (float)it.sprite->GetWidth();
		if (it.anchor == UIAnchor::TOP_CENTER) px += (screenWidth - w) / 2.0f;
		else if (it.anchor == UIAnchor::TOP_RIGHT) px += screenWidth - w;

		it.sprite->DrawScreen(px, it.y);
	}

	// widgets after texts, so a dialogue box ends up on top
	for (auto& w : widgets) w->Draw(screenWidth);
}