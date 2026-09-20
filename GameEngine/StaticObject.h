#pragma once
#include "GameObject.h"

class CStaticObject : public CGameObject
{
public:
	CStaticObject(float x = 0.0f, float y = 0.0f) : CGameObject(x, y)
	{
		this->objType = OBJECT_TYPE_TERRAIN;

		this->isStatic = true;
	}

	virtual void Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects = NULL) override {}
	virtual ~CStaticObject() {}
};