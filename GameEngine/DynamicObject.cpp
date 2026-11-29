#include "pch.h"
#include "DynamicObject.h"

CDynamicObject::CDynamicObject(float x, float y, float vx, float vy, int nx) : CGameObject(x, y)
{
	this->vx = vx;
	this->vy = vy;
	this->nx = nx;

	this->dt = 0;
}

void CDynamicObject::Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects)
{
	this->dt = dt;
}