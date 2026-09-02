#include "pch.h"
#include "Goomba.h"
#include "Collision.h"
#include "Animations.h"
#include "Debug.h"
#include "PhysicsController.h"

CGoomba::CGoomba(float x, float y) : CEnemy(x, y)
{
	SetState(GOOMBA_STATE_WALKING);
}

void CGoomba::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	// Đã fix lỗi cộng dồn offset: Khai báo top = y tuyệt đối chuẩn xác
	left = x;
	top = y;
	right = left + GOOMBA_BBOX_WIDTH;

	if (state == GOOMBA_STATE_DIE)
		bottom = top + GOOMBA_BBOX_HEIGHT_DIE;
	else
		bottom = top + GOOMBA_BBOX_HEIGHT;
}

void CGoomba::Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects)
{
	if (isDeleted) return;

	// FIX: Nếu đã chết bẹp, ngắt hoàn toàn vật lý, chỉ đếm ngược chờ xóa
	if (state == GOOMBA_STATE_DIE)
	{
		if (GetTickCount64() - die_start > 500)
		{
			Delete(); // Gọi hàm xóa an toàn từ CGameObject
		}
		return;
	}

	vy += ay * dt;
	int col_nx = 0, col_ny = 0;

	CPhysicsController::MoveAndBounce(this, dt, coObjects, col_nx, col_ny);

	// Đồng bộ hướng nhìn với vận tốc để đổi chiều sprite chuẩn xác
	if (vx < 0) nx = -1;
	else if (vx > 0) nx = 1;
}

void CGoomba::Render(CCamera* cam)
{
	if (isDeleted) return;

	int aniId = (state == GOOMBA_STATE_DIE) ? ID_ANI_GOOMBA_DIE : ID_ANI_GOOMBA_WALKING;
	CAnimations::GetInstance()->Get(aniId)->Render(x, y, cam->GetCamX(), cam->GetCamY(), nx);
}

void CGoomba::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
	case GOOMBA_STATE_DIE:
		die_start = GetTickCount64();
		vx = 0;
		vy = 0;
		ay = 0;
		break;
	case GOOMBA_STATE_WALKING:
		vx = -GOOMBA_WALKING_SPEED;
		break;
	}
}

//Goomba handles its own death when triggered by Peach
void CGoomba::TakeDamage(CGameObject* source)
{
	if (state != GOOMBA_STATE_DIE)
	{
		SetState(GOOMBA_STATE_DIE);
	}
}