#include "pch.h"
#include "Peach.h"
#include "Animation.h"
#include "Animations.h"
#include "Collision.h"
#include "PhysicsController.h"
#include "Debug.h"

void CPeach::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	this->dt = dt;

	vy += PEACH_GRAVITY * dt;
	vx += ax * dt;

	float limit = abs(maxVx);
	if (vx > limit) vx = limit;
	if (vx < -limit) vx = -limit;

	int col_nx = 0, col_ny = 0;

	// KCC tiếp quản hoàn toàn việc di chuyển, trả về thông tin va chạm
	CPhysicsController::MoveAndSlide(this, dt, coObjects, isOnGround, col_nx, col_ny);

	// Xử lý Gameplay Logic dựa trên kết quả của KCC
	if (isOnGround)
	{
		if (state == PEACH_STATE_FALL || state == PEACH_STATE_JUMP)
			SetState(PEACH_STATE_IDLE);

	}

	// Cập nhật lại dx, dy nội bộ phòng hờ các lớp UI cần dùng
	this->dx = this->vx * dt;
	this->dy = this->vy * dt;
}

void CPeach::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x;
	top = y;

	if (this->state == PEACH_STATE_CROUCH)
	{
		right = x + PEACH_WIDTH;
		bottom = y + (PEACH_HEIGHT - PEACH_SIT_HEIGHT_ADJUST);
	}
	else if (level == PEACH_LEVEL_BIG)
	{
		right = x + BIG_PEACH_WIDTH;
		bottom = y + BIG_PEACH_HEIGHT;
	}
	else
	{
		right = x + PEACH_WIDTH;
		bottom = y + PEACH_HEIGHT;
	}
}

void CPeach::Render(CCamera* cam)
{
	CAnimations* animations = CAnimations::GetInstance();

	int aniId = 0;

	if (!isOnGround)
	{
		if (vy < 0)
			aniId = ID_ANI_PEACH_JUMP;
		else
			aniId = ID_ANI_PEACH_FALL;
	}
	else
	{
		if (this->state == PEACH_STATE_CROUCH)
		{
			aniId = ID_ANI_PEACH_CROUCHING;
		}
		else if (vx != 0 && nx * vx < 0)
		{
			aniId = ID_ANI_PEACH_SKID;
		}
		else
		{
			switch (this->state)
			{
			case PEACH_STATE_RUNNING_RIGHT:
			case PEACH_STATE_RUNNING_LEFT:
				aniId = ID_ANI_PEACH_RUNNING;
				break;
			case PEACH_STATE_WALKING_RIGHT:
			case PEACH_STATE_WALKING_LEFT:
				aniId = ID_ANI_PEACH_WALKING;
				break;
			case PEACH_STATE_IDLE:
			default:
				aniId = ID_ANI_PEACH_IDLE;
				break;
			}
		}
	}

	if (aniId == 0) aniId = ID_ANI_PEACH_IDLE;

	float d = 0;
	if (this->state == PEACH_STATE_CROUCH) d = PEACH_SIT_HEIGHT_ADJUST; // Sửa IDLE thành CROUCH

	animations->Get(aniId)->Render(x, y + d, cam->GetCamX(), cam->GetCamY(), nx);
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
	case PEACH_STATE_JUMP:
		if (isOnGround)
		{
			if (abs(this->vx) > PEACH_WALKING_SPEED + 0.01f)
				vy = -PEACH_JUMP_RUN_SPEED_Y;
			else
				vy = -PEACH_JUMP_SPEED_Y;
		}
		break;

	case PEACH_STATE_JUMP_RELEASE:
		if (vy < 0)
		{
			vy = vy / 2;
		}
		break;

	case PEACH_STATE_CROUCH:
		vx = 0;
		ax = 0;
		if (this->level == PEACH_LEVEL_SMALL)
		{
			state = PEACH_STATE_IDLE;
		}
		break;

	case PEACH_STATE_CROUCH_RELEASE:
		state = PEACH_STATE_IDLE;
		break;

	case PEACH_STATE_IDLE:
		ax = 0.0f;
		if (isOnGround)
		{
			vx = 0.0f;
		}
		break;
	}

	CGameObject::SetState(state);
}