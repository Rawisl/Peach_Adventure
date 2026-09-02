#pragma once
#include "GameObject.h"

/*
 Base class for dynamic objects (player, enemy,.etc..)
*/
class CDynamicObject : public CGameObject
{
protected:
	float vx;
	float vy;
	float dx;
	float dy;
	DWORD dt;
	int nx;	//1 = right, -1 = left

public:
	CDynamicObject(float x = 0.0f, float y = 0.0f, float vx = 0.0f, float vy = 0.0f, int nx = 1);

	virtual void SetSpeed(float vx, float vy) override { this->vx = vx; this->vy = vy; }
	virtual void GetSpeed(float& vx, float& vy) override { vx = this->vx; vy = this->vy; }

	virtual float GetDx() override { return dx; }
	virtual float GetDy() override { return dy; }

	virtual int GetNx() override { return nx; }
	virtual void SetNx(int nx) override { this->nx = nx; }

	virtual void Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects = NULL) override;

	virtual ~CDynamicObject() {}
};