#include"pch.h"
#include "GameObject.h"

/*
	Initialize game object
*/
CGameObject::CGameObject(float x, float y, float vx, float vy, int state, int nx)
{
	this->x = x;
	this->y = y;
	this->vx = vx;
	this->vy = vy;
	this->state = state;
	this->nx = nx;

	this->dt = 0;
	this->dx = 0.0f;
	this->dy = 0.0f;

	this->isDeleted = false;
	this->isStatic = false;
	this->isActivated = false;
}