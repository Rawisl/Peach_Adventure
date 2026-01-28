#include "Peach.h"
#include "Animation.h"
#include "Animations.h"

void CPeach::Update(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;

	// simple fall down
	vy += PEACH_GRAVITY * dt;

	vx += ax * dt;

	if (abs(vx) > abs(maxVx)) vx = maxVx;

	DebugOutTitle(L"vx = %0.5f", this->vx);


	// BAD & sinful platform collision handling, see next sample for correct collision handling
	if (y > GROUND_Y)
	{
		vy = 0; y = GROUND_Y;
	}

	// simple screen edge collision!!!
	if (vx > 0 && x > 290) x = 290;
	if (vx < 0 && x < 0) x = 0;
}

void CPeach::Render()
{
	LPANIMATION ani;

	//[RED FLAG][TODO]: Student needs to think about how to associate this animation/asset to Mario!!

	ani = CAnimations::GetInstance()->Get(500);

	ani->Render(x, y, nx);

}

void CPeach::SetState(int state)
{
	switch (state)
	{
	case PEACH_STATE_RUNNING_RIGHT:
		maxVx = PEACH_RUNNING_SPEED;
		ax = PEACH_ACCEL_RUN_X;
		nx = 1;
		break;
	case PEACH_STATE_RUNNING_LEFT:
		maxVx = -PEACH_RUNNING_SPEED;
		ax = -PEACH_ACCEL_RUN_X;
		nx = -1;
		break;
	case PEACH_STATE_WALKING_RIGHT:
		maxVx = PEACH_WALKING_SPEED;
		ax = PEACH_ACCEL_WALK_X;
		nx = 1;
		break;
	case PEACH_STATE_WALKING_LEFT:
		maxVx = -PEACH_WALKING_SPEED;
		ax = -PEACH_ACCEL_WALK_X;
		nx = -1;
		break;
	case PEACH_STATE_JUMP_RIGHT:
		if (y == GROUND_Y)
		{
			if (abs(this->vx) == PEACH_RUNNING_SPEED)
				vy = -PEACH_JUMP_RUN_SPEED_Y;
			else
				vy = -PEACH_JUMP_SPEED_Y;
		}
		break;

	case PEACH_STATE_RELEASE_JUMP:
		if (vy < 0) vy += PEACH_JUMP_SPEED_Y / 2;
		break;

	case PEACH_STATE_SIT:
		if (y == GROUND_Y)
		{
			state = PEACH_STATE_IDLE;
			isSitting = true;
			vx = 0; vy = 0;
			//y += PEACH_SIT_HEIGHT_ADJUST;
		}
		break;

	case PEACH_STATE_SIT_RELEASE:
		isSitting = false;
		state = PEACH_STATE_IDLE;
		//y -= PEACH_SIT_HEIGHT_ADJUST;
		break;

	case PEACH_STATE_IDLE_RIGHT:
		ax = 0.0f;
		vx = 0.0f;
		nx = 1;
	case PEACH_STATE_IDLE_LEFT:
		nx = -1;
		break;
	}

	CGameObject::SetState(state);
}