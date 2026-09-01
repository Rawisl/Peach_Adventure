#pragma once
#include "GameObject.h"

class CBrick : public CGameObject
{
	float width;
	float height;
public:
	CBrick(float x, float y, float w, float h) : CGameObject(x, y)
	{
		this->width = w;
		this->height = h;
	}

	void Render(CCamera* cam) override;
	void Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects) override {}
	void GetBoundingBox(float& l, float& t, float& r, float& b) override;
};