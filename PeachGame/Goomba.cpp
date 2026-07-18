#include "pch.h"
#include "Goomba.h"
#include "Collision.h"
#include "Animations.h"

CGoomba::CGoomba(float x, float y) :CGameObject(x, y)
{
	this->ax = 0;
	this->ay = GOOMBA_GRAVITY;
	die_start = -1;
	isDeleted = false;
	SetState(GOOMBA_STATE_WALKING);

	DebugOut(L"[INFO] CGoomba instantiated at X: %f, Y: %f\n", x, y);
}

void CGoomba::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	if (state == GOOMBA_STATE_DIE)
	{
		left = x;
		top = y + (GOOMBA_BBOX_HEIGHT - GOOMBA_BBOX_HEIGHT_DIE);
		right = left + GOOMBA_BBOX_WIDTH;
		bottom = top + GOOMBA_BBOX_HEIGHT_DIE;
	}
	else
	{
		left = x;
		top = y;
		right = left + GOOMBA_BBOX_WIDTH;
		bottom = top + GOOMBA_BBOX_HEIGHT;
	}
}

void CGoomba::Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects)
{
	if (isDeleted) return;

	vy += ay * dt;
	vx += ax * dt;

	// Hiển thị xác bẹp trong 500ms rồi mới bốc hơi
	if ((state == GOOMBA_STATE_DIE) && (GetTickCount64() - die_start > 500))
	{
		isDeleted = true;
		return;
	}

	this->dt = dt;
	dx = vx * dt;
	dy = vy * dt;

	std::vector<LPCOLLISIONEVENT> coEvents;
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

		// --- Trục X ---
		if (colX != NULL)
		{
			x += colX->t * dx + colX->nx * 0.4f;
			vx = -vx; // Đụng tường tự động đảo hướng
		}
		else
		{
			x += dx;
		}

		// --- Trục Y ---
		if (colY != NULL)
		{
			y += colY->t * dy + colY->ny * 0.4f;
			vy = 0;
		}
		else
		{
			y += dy;
		}
	}

	CCollision::GetInstance()->ClearDeleted(coEvents);
}

void CGoomba::Render(CCamera* cam)
{
	if (isDeleted) return;

	CAnimations* animations = CAnimations::GetInstance();
	std::string aniId = ID_ANI_GOOMBA_WALKING;

	if (state == GOOMBA_STATE_DIE)
	{
		// Bật lên khi có ID sprite chết
		// aniId = ID_ANI_GOOMBA_DIE; 
	}

	animations->Get(aniId)->Render(floor(x), floor(y), cam->GetCamX(), cam->GetCamY(), 1);
}

void CGoomba::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
	case GOOMBA_STATE_DIE:
		die_start = GetTickCount64();
		y += (GOOMBA_BBOX_HEIGHT - GOOMBA_BBOX_HEIGHT_DIE);
		vx = 0;
		vy = 0;
		ax = 0;
		break;
	case GOOMBA_STATE_WALKING:
		vx = -GOOMBA_WALKING_SPEED;
		break;
	}
}