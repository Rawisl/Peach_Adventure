#include "Peach.h"
#include "Animation.h"
#include "Animations.h"
#include "Collision.h"

void CPeach::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	isOnGround = false;

	this->dt = dt;

	vy += PEACH_GRAVITY * dt;
	vx += ax * dt;

	float limit = abs(maxVx);
	if (vx > limit) vx = limit;
	if (vx < -limit) vx = -limit;

	dx = vx * dt;
	dy = vy * dt;

	vector<LPCOLLISIONEVENT> coEvents;
	coEvents.clear();

	if (coObjects != NULL)
	{
		CCollision::GetInstance()->Scan(this, dt, coObjects, coEvents);
	}

	if (coEvents.size() == 0)
	{
		x += dx;
		y += dy;
	}
	else
	{
		LPCOLLISIONEVENT colX = NULL;
		LPCOLLISIONEVENT colY = NULL;

		CCollision::GetInstance()->Filter(this, coEvents, colX, colY, 1, 1, 1);

		if (colX != NULL)
		{
			x += colX->t * dx + colX->nx * 0.4f;
			vx = 0;
		}
		else
		{
			x += dx;
		}

		if (colY != NULL)
		{
			y += colY->t * dy + colY->ny * 0.4f;
			vy = 0;

			if (colY->ny < 0)
			{
				isOnGround = true;

				if (state == PEACH_STATE_FALL || state == PEACH_STATE_JUMP)
				{
					SetState(PEACH_STATE_IDLE);
				}
			}
		}
		else
		{
			y += dy;
		}
	}

	CCollision::GetInstance()->ClearDeleted(coEvents);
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

	// Khởi tạo aniId dưới dạng chuỗi rỗng
	std::string aniId = "";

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

	// Gán giá trị mặc định nếu chuỗi vẫn rỗng
	if (aniId == "") aniId = ID_ANI_PEACH_IDLE;

	float d = 0;
	if (this->state == PEACH_STATE_IDLE) d = PEACH_SIT_HEIGHT_ADJUST;

	animations->Get(aniId)->Render(floor(x), floor(y + d), cam->GetCamX(), cam->GetCamY(), nx);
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