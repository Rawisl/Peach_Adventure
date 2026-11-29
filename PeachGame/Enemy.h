#pragma once
#include "DynamicObject.h"

class CEnemy : public CDynamicObject
{
protected:
	float ay; //global gravity for enemies
	ULONGLONG die_start;

public:
	CEnemy(float x, float y) : CDynamicObject(x, y)
	{
		this->objType = OBJECT_TYPE_ENEMY;
		this->ay = 0.002f;
		this->die_start = 0;
	}

	virtual int IsBlocking() override { return 0; } //enemies don't block player's way

	//false once the enemy can no longer hurt the player (e.g. squashed): Peach checks this instead of enemy-specific states
	virtual bool IsHarmful() { return true; }

	//enemies must implement their own death logic
	virtual void TakeDamage(CGameObject* source) override = 0;

	virtual ~CEnemy() {}
};