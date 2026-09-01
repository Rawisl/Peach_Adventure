#pragma once
#include <Windows.h>
#include <d3dx10.h>
#include "Camera.h"
#include <vector>

class CGameObject;
typedef CGameObject* LPGAMEOBJECT;

class CGameObject
{
protected:
	float x;
	float y;

	float vx;
	float vy;

	int dt;
	float dx;
	float dy;

	int state;

	int nx; //flip flag

	bool isDeleted;
	bool isStatic;

	bool isActivated;

public:

	//press left -> set nx = -1;
	//press right -> set nx = 1;

	CGameObject(float x = 0.0f, float y = 0.0f, float vx = 0.0f, float vy = 0.0f, int state = -1, int nx = 1);

	void SetStatic(bool s) { isStatic = s; }
	bool IsStatic() { return isStatic; }

	void SetActivated(bool a) { isActivated = a; }
	bool IsActivated() { return isActivated; }

	void Delete() { isDeleted = true; }
	bool IsDeleted() { return isDeleted; }

	void SetPosition(float x, float y) { this->x = x, this->y = y; }
	void SetSpeed(float vx, float vy) { this->vx = vx, this->vy = vy; }
	void SetState(int state) { this->state = state; }

	int GetState() { return state; }
	float GetX() { return x; }
	float GetY() { return y; }
	float GetDx() { return dx; }
	float GetDy() { return dy; }

	void GetSpeed(float& vx, float& vy) { vx = this->vx; vy = this->vy; }

	virtual int IsBlocking() { return 1; }

	//AABB bounding box
	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom) = 0;

	//render world space
	virtual void Render(CCamera* cam = CCamera::GetInstance()) = 0;

	//reder screen space (without camera)
	virtual void RenderUI() {}

	//list of other objects to prepare for collision detection
	virtual void Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects = NULL) = 0;

	virtual ~CGameObject() {}
};
