#include "Peach.h"
#include "Animation.h"
#include "Animations.h"
// Cập nhật tham số cho Update
void CPeach::Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects)
{
	// Tạm thời giữ nguyên logic vật lý cũ, chưa đụng tới coObjects
	x += vx * dt;
	y += vy * dt;
	vy += PEACH_GRAVITY * dt;
	vx += ax * dt;

	if (abs(vx) > abs(maxVx)) vx = maxVx;

	if (y > GROUND_Y)
	{
		vy = 0; y = GROUND_Y;
	}
}

// Cung cấp tọa độ khung chữ nhật bao quanh Peach
void CPeach::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x;
	top = y;

	// Kích thước tùy thuộc vào level (To, Nhỏ, Ngồi...)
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
	int aniId = -1;

	// PEACH is still on air check, this will not work when PEACH is just stand up
	if (y < GROUND_Y)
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
		else
		{
			//check ngồi
			if (vx == 0)
			{
				aniId = ID_ANI_PEACH_IDLE;
			}
			// Check đứng yên
			else if (vx == 0)
			{
				aniId = ID_ANI_PEACH_IDLE;
			}
			//check di chuyển (vx != 0)
			else
			{
				if (nx * vx < 0) //nếu hướng mặt ngược với hướng đi
				{
					aniId = ID_ANI_PEACH_SKID;
				}
				else
				{
					// Check CHẠY vs ĐI BỘ
					// Dựa vào State là chuẩn nhất (vì state do ông set lúc bấm phím)
					if (state == PEACH_STATE_RUNNING_RIGHT || state == PEACH_STATE_RUNNING_LEFT)
						aniId = ID_ANI_PEACH_RUNNING;
					else
						aniId = ID_ANI_PEACH_WALKING;
				}
			}
		}
	}

	if (aniId == -1) aniId = ID_ANI_PEACH_IDLE;

	// Xử lý lệch tọa độ khi ngồi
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
		if (y == GROUND_Y) //sau khi có collision thì thay vào đây biến check OnGround
		{
			if (abs(this->vx) > PEACH_WALKING_SPEED)
				vy = -PEACH_JUMP_RUN_SPEED_Y; // Nhảy cao (đà chạy)
			else
				vy = -PEACH_JUMP_SPEED_Y;     // Nhảy thường
		}
		break;

	case PEACH_STATE_JUMP_RELEASE:
		if (vy < 0)
		{
			vy += PEACH_JUMP_SPEED_Y / 2;
		}
		break;

	case PEACH_STATE_CROUCH:
		vx = 0;
		ax = 0;
		if (this->level == PEACH_LEVEL_SMALL)
		{
			state = PEACH_STATE_IDLE;
		}
		else
		{
			//y += PEACH_SIT_HEIGHT_ADJUST;
		}
		break;

	case PEACH_STATE_CROUCH_RELEASE:
		//check va chạm trần nhà sau
		state = PEACH_STATE_IDLE;
		//y -= PEACH_SIT_HEIGHT_ADJUST;
		break;

	case PEACH_STATE_IDLE:
		ax = 0.0f;
		vx = 0.0f;
		break;
	}
	CGameObject::SetState(state);

}