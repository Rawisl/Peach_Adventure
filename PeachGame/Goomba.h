#pragma once
#include "GameObject.h"

#define GOOMBA_WALKING_SPEED 0.05f
#define GOOMBA_GRAVITY 0.002f

#define GOOMBA_BBOX_WIDTH 16.0f
#define GOOMBA_BBOX_HEIGHT 16.0f
#define GOOMBA_BBOX_HEIGHT_DIE 7.0f

#define GOOMBA_STATE_WALKING 100
#define GOOMBA_STATE_DIE 200

#define ID_ANI_GOOMBA_WALKING 10000
// Tạm thời để trống ID die cho đến khi có sprite bẹp
// #define ID_ANI_GOOMBA_DIE "ani_goomba_die" 

class CGoomba : public CGameObject
{
protected:
	float ax;
	float ay;
	ULONGLONG die_start;

public:
	CGoomba(float x, float y);
	virtual ~CGoomba();
	virtual int IsBlocking() { return 0; }
	virtual void Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects);
	virtual void Render(CCamera* cam);
	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void SetState(int state);

	bool IsDeleted() { return isDeleted; }
};