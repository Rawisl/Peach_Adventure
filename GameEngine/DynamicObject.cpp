#include "pch.h"
#include "DynamicObject.h"

CDynamicObject::CDynamicObject(float x, float y, float vx, float vy, int nx) : CGameObject(x, y)
{
	this->vx = vx;
	this->vy = vy;
	this->nx = nx;

	this->dx = 0.0f;
	this->dy = 0.0f;
	this->dt = 0;
}

void CDynamicObject::Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects)
{
	this->dt = dt;
	this->dx = vx * dt;
	this->dy = vy * dt;
}