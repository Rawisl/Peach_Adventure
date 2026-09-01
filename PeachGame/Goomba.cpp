#include "pch.h"
#include "Goomba.h"
#include "Collision.h"
#include "Animations.h"
#include "Debug.h"
#include "PhysicsController.h"
CGoomba::CGoomba(float x, float y) :CGameObject(x, y)
{
	this->ax = 0;
	this->ay = GOOMBA_GRAVITY;
	die_start = -1;
	SetState(GOOMBA_STATE_WALKING);
	
	DebugOut(L"\n[SPAWN] Goomba created at X: %f, Y: %f\n", x, y);
}

CGoomba::~CGoomba()
{
	DebugOut(L"[DESTROY] Goomba completely removed from RAM at X: %f, Y: %f\n\n", x, y);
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

	if ((state == GOOMBA_STATE_DIE) && (GetTickCount64() - die_start > 500))
	{
		isDeleted = true;
		DebugOut(L"[DESPAWN] Goomba died by Peach -> Marked for deletion at X: %f, Y: %f\n", x, y);
		return;
	}

	this->dt = dt;
	int col_nx = 0, col_ny = 0;

	// Goomba gọi hàm Bounce để luôn dội ngược khi đụng tường
	CPhysicsController::MoveAndBounce(this, dt, coObjects, col_nx, col_ny);

	if (col_nx != 0) {
		DebugOut(L"[EVENT] Goomba hit wall (nx: %d), reversed direction.\n", col_nx);
	}

	this->dx = this->vx * dt;
	this->dy = this->vy * dt;
}

void CGoomba::Render(CCamera* cam)
{
	if (isDeleted) return;

	CAnimations* animations = CAnimations::GetInstance();
	int aniId = ID_ANI_GOOMBA_WALKING;

	if (state == GOOMBA_STATE_DIE)
	{
		// Bật lên khi có ID sprite chết
		// aniId = ID_ANI_GOOMBA_DIE; 
	}

	// ĐẢM BẢO KHÔNG DÙNG floor() Ở ĐÂY, GIAO VIỆC ÉP KIỂU CHO GAMESPRITE
	animations->Get(aniId)->Render(x, y, cam->GetCamX(), cam->GetCamY(), 1);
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