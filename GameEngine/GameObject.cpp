#include"pch.h"
#include "GameObject.h"

/*
	Initialize game object
*/
CGameObject::CGameObject(float x, float y)
{
	this->x = x;
	this->y = y;
	this->state = -1;

	this->isDeleted = false;
	this->isActivated = false;
	this->objType = OBJECT_TYPE_UNKNOWN;
	this->isStatic = false;
}