#include <d3dx9.h>
#include "GameObject.h"

/*
	Initialize game object
*/
CGameObject::CGameObject(float x, float y, int nx)
{
	this->x = x;
	this->y = y;
	this->nx = nx;
}
