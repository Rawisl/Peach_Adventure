#pragma once
#include "Enemy.h"
#include "Animation.h"

#define GOOMBA_WALKING_SPEED 0.05f
#define GOOMBA_GRAVITY 0.002f
#define GOOMBA_MAX_FALL_SPEED 0.7f

#define GOOMBA_BBOX_WIDTH 16.0f
#define GOOMBA_BBOX_HEIGHT 16.0f
#define GOOMBA_BBOX_HEIGHT_DIE 7.0f

#define GOOMBA_STATE_WALKING 100
#define GOOMBA_STATE_DIE 200
#define GOOMBA_DIE_TIME 500	//ms the squashed body stays before removal

#define ID_ANI_GOOMBA_WALKING 10000
#define ID_ANI_GOOMBA_DIE 20000

class CGoomba : public CEnemy
{
private:
	CAnimationPlayer anim;	//own playback state, so goombas do not step in lockstep

public:
	CGoomba(float x, float y);
	virtual void Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects) override;
	virtual void Render(CCamera* cam) override;
	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom) override;
	virtual void SetState(int state) override;

	virtual void TakeDamage(CGameObject* source) override;
	virtual bool IsHarmful() override { return state != GOOMBA_STATE_DIE; }
};