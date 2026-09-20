#pragma once
#include "StaticObject.h"

class CBrick : public CStaticObject
{
	float width;
	float height;
public:
	CBrick(float x, float y, float w, float h) : CStaticObject(x, y)
	{
		this->width = w;
		this->height = h;
	}

	void Render(CCamera* cam) override;
	void GetBoundingBox(float& l, float& t, float& r, float& b) override;
};