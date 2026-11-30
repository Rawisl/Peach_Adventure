#include "pch.h"
#include "Peach.h"
#include "Animation.h"
#include "Animations.h"
#include "Collision.h"
#include "PhysicsController.h"
#include "Debug.h"
#include <dinput.h>
#include "AudioManager.h"
#include "Enemy.h"

CPeach::CPeach(float x, float y, int level) : CDynamicObject(x, y)
{
	this->level = level;
	this->state = STATE_IDLE;
	this->ax = 0.0f;
	this->isOnGround = false;
	this->target_nx = 0;
	this->isHoldingRun = false;
	this->isCrouching = false;
	this->untouchableTimer = 0;
	this->transformTimer = 0;
	SetType(OBJECT_TYPE_PLAYER);
}

void CPeach::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	//advance the animation in every state (dying and transforming too)
	animPlayer.Update(dt);

	if (state == STATE_DIE)
	{
		vy += PEACH_GRAVITY * dt;
		x += vx * dt;
		y += vy * dt;
		return;
	}

	//timers run on game time (dt), not wall-clock, so they stay in step with the fixed timestep
	if (untouchableTimer > 0)
	{
		untouchableTimer -= (int)dt;
		if (untouchableTimer < 0) untouchableTimer = 0;
	}

	if (state == STATE_TRANSFORMING)
	{
		transformTimer -= (int)dt;
		if (transformTimer <= 0)
		{
			//transformation finished: hand control back, normal Update picks the real state next frame
			transformTimer = 0;
			CGameObject::SetState(STATE_IDLE);
		}
		return;
	}

	this->dt = dt;
	vy += PEACH_GRAVITY * dt;
	if (vy > PEACH_MAX_FALL_SPEED) vy = PEACH_MAX_FALL_SPEED;

	//smooth skidding logic
	if (isOnGround && isCrouching && level != LEVEL_SMALL)
	{
		ax = 0.0f;
	}
	else if (target_nx != 0)
	{
		nx = target_nx;

		if (vx * target_nx < 0) {
			ax = PEACH_ACCEL_SKID_X * target_nx;
		}
		else {
			ax = (isHoldingRun ? PEACH_ACCEL_RUN_X : PEACH_ACCEL_WALK_X) * target_nx;
		}
	}
	else
	{
		ax = 0.0f;
	}

	vx += ax * dt;

	if (isOnGround && (target_nx == 0 || isCrouching))
	{
		float friction = PEACH_FRICTION * dt;
		if (vx > 0) { vx -= friction; if (vx < 0) vx = 0; }
		else if (vx < 0) { vx += friction; if (vx > 0) vx = 0; }
	}

	float limit = isHoldingRun ? PEACH_RUNNING_SPEED : PEACH_WALKING_SPEED;
	if (abs(vx) > limit)
	{
		float drag = PEACH_FRICTION * dt;
		if (vx > 0) { vx -= drag; if (vx < limit) vx = limit; }
		else if (vx < 0) { vx += drag; if (vx > -limit) vx = -limit; }
	}

	//collisions
	int col_nx = 0, col_ny = 0;
	CPhysicsController::MoveAndSlide(this, dt, coObjects, isOnGround, col_nx, col_ny);

	if (state == STATE_DIE)
	{
		vy = -PEACH_JUMP_SPEED_Y;
		vx = 0.0f;
		return;
	}
	if (state == STATE_TRANSFORMING) return;
	//wall jitter fix
	if (col_nx != 0 && target_nx == col_nx)
	{
		vx = 0.0f;
	}

	if (!isOnGround)
	{
		SetState(vy < 0 ? STATE_JUMPING : STATE_FALLING);
	}
	else
	{
		if (isCrouching && level != LEVEL_SMALL) {
			SetState(STATE_CROUCHING);
		}
		else if (target_nx == 0 && vx == 0.0f) {
			SetState(STATE_IDLE);
		}
		else if (vx * target_nx < 0) {
			SetState(STATE_SKIDDING);
		}
		else {
			SetState(abs(vx) >= PEACH_WALKING_SPEED ? STATE_RUNNING : STATE_WALKING);
		}
	}
}

void CPeach::SetState(int state)
{
	if (this->state == STATE_DIE) return;

	int oldState = this->state;

	switch (state)
	{
	case STATE_JUMPING:
		if (isOnGround) {
			vy = (abs(vx) > PEACH_WALKING_SPEED) ? -PEACH_JUMP_RUN_SPEED_Y : -PEACH_JUMP_SPEED_Y;
			isOnGround = false;
			CAudioManager::GetInstance()->PlaySFX("jump");
		}
		break;
	case STATE_DIE:
		vy = -PEACH_JUMP_SPEED_Y;
		vx = ax = 0.0f;
		CAudioManager::GetInstance()->PlaySFX("die");
		break;

	case STATE_SKIDDING:
		if (oldState != STATE_SKIDDING)
			CAudioManager::GetInstance()->PlaySFX("skid");
		break;
	}
	CGameObject::SetState(state);
}

void CPeach::SetLevel(int l)
{
	//offset Y for big level
	if (this->level == LEVEL_SMALL && l != LEVEL_SMALL)
	{
		y -= (PEACH_BBOX_HEIGHT_BIG - PEACH_BBOX_HEIGHT_SMALL);
	}
	else if (this->level != LEVEL_SMALL && l == LEVEL_SMALL)
	{
		y += (PEACH_BBOX_HEIGHT_BIG - PEACH_BBOX_HEIGHT_SMALL);
	}

	this->level = l;
	transformTimer = PEACH_TRANSFORM_TIME;
	SetState(STATE_TRANSFORMING);
}

int CPeach::GetAnimationId()
{
	int baseId = 1000;
	switch (state)
	{
	case STATE_JUMPING:		baseId = 4000; break;
	case STATE_FALLING:		baseId = 5000; break;
	case STATE_CROUCHING:	baseId = 6000; break;
	case STATE_SKIDDING:	baseId = 7000; break;
	case STATE_RUNNING:		baseId = 3000; break;
	case STATE_DIE:			baseId = 8000; break;
	case STATE_WALKING:
		baseId = 2000;
		break;
	default:
		baseId = 1000;
		break;
	}

	//flicking effect when transforming
	if (state == STATE_TRANSFORMING)
	{
		return ((transformTimer / 50) % 2 == 0) ? 1000 : 1100;
	}

	// Offset Level (Small: +0, Big: +100, Fire: +200)
	return baseId + ((level - 1) * 100);
}

void CPeach::Render(CCamera* cam)
{
	if (untouchableTimer > 0 && ((untouchableTimer / 50) % 2 == 0)) return;

	int aniId = GetAnimationId();
	LPANIMATION ani = CAnimations::GetInstance()->Get(aniId);

	if (ani == NULL) ani = CAnimations::GetInstance()->Get(1000);

	float d = (state == STATE_CROUCHING) ? PEACH_SIT_HEIGHT_ADJUST : 0;
	animPlayer.Play(ani);	//no-op while the same animation keeps playing; a new one starts at frame 0
	animPlayer.Render(x, y + d, cam->GetCamX(), cam->GetCamY(), nx);
}

void CPeach::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x;
	top = y;

	if (level == LEVEL_SMALL)
	{
		right = x + PEACH_BBOX_WIDTH_SMALL;
		bottom = y + PEACH_BBOX_HEIGHT_SMALL;
	}
	else
	{
		right = x + PEACH_BBOX_WIDTH_BIG;
		bottom = y + PEACH_BBOX_HEIGHT_BIG - ((state == STATE_CROUCHING) ? PEACH_SIT_HEIGHT_ADJUST : 0);
	}
}


void CPeach::OnKeyDown(int KeyCode)
{
	if (state == STATE_DIE || state == STATE_TRANSFORMING)
		return;

	if (KeyCode == DIK_S || KeyCode == DIK_UPARROW)
		SetState(STATE_JUMPING);

	//test playbank
	//if (KeyCode == DIK_F)
	//	CAudioManager::GetInstance()->PlayBank("kick");
}

void CPeach::OnKeyUp(int KeyCode)
{
	if (state == STATE_DIE || state == STATE_TRANSFORMING) 
		return;

	if (KeyCode == DIK_S || KeyCode == DIK_UPARROW)
		if (vy < 0) vy = vy / 2.0f;
}

void CPeach::OnCollisionWith(CCollisionEvent* e)
{
	if (e->obj->IsDeleted()) return;
	if (state == STATE_DIE || state == STATE_TRANSFORMING || untouchableTimer > 0) return;

	if (e->obj->GetType() == OBJECT_TYPE_ENEMY)
	{
		//ignore enemies that can no longer hurt us (e.g. already squashed)
		if (!static_cast<CEnemy*>(e->obj)->IsHarmful()) return;

		//step on enemies's head
		if (e->ny < 0)
		{
			vy = -PEACH_JUMP_SPEED_Y;
			e->obj->TakeDamage(this);
			CAudioManager::GetInstance()->PlaySFX("stomp");
		}
		else if (e->nx != 0 || e->ny > 0)
		{
			if (level > LEVEL_SMALL)
			{
				SetLevel(LEVEL_SMALL);
				StartUntouchable();
			}
			else
			{
				SetState(STATE_DIE);
			}
		}
	}
}