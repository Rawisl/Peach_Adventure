#pragma once
#include <Windows.h>
#include <d3dx10.h>
#include "Camera.h"
#include <vector>

class CGameObject;
typedef CGameObject* LPGAMEOBJECT;
struct CCollisionEvent;

enum EObjectType
{
	OBJECT_TYPE_UNKNOWN = 0,
	OBJECT_TYPE_PLAYER = 1,
	OBJECT_TYPE_ENEMY = 2,
	OBJECT_TYPE_ITEM = 3,
	OBJECT_TYPE_TERRAIN = 4
};

class CGameObject
{
protected:
	float x;
	float y;
	int state;

	bool isDeleted;
	bool isActivated;
	int objType;

	bool isStatic;
public:

	//press left -> set nx = -1;
	//press right -> set nx = 1;

	CGameObject(float x = 0.0f, float y = 0.0f);

	//init & event
	void SetType(int type) { this->objType = type; }
	int GetType() { return this->objType; }
	virtual void OnCollisionWith(CCollisionEvent* e) {}
	virtual void TakeDamage(CGameObject* source) {}
	void SetStatic(bool s) { isStatic = s; }
	bool IsStatic() { return isStatic; }

	//lifetime & state
	void SetActivated(bool a) { isActivated = a; }
	bool IsActivated() { return isActivated; }
	void Delete() { isDeleted = true; }
	bool IsDeleted() { return isDeleted; }

	void SetPosition(float x, float y) { this->x = x, this->y = y; }
	virtual void SetState(int state) { this->state = state; }
	int GetState() { return state; }
	float GetX() { return x; }
	float GetY() { return y; }

	//physics
	virtual void SetSpeed(float vx, float vy) {}
	virtual void GetSpeed(float& vx, float& vy) { vx = 0.0f; vy = 0.0f; }
	virtual float GetDx() { return 0.0f; }
	virtual float GetDy() { return 0.0f; }
	virtual int GetNx() { return 1; }
	virtual void SetNx(int nx) {}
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
