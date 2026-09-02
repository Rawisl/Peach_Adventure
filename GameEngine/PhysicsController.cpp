#include "pch.h"
#include "PhysicsController.h"
#include "Collision.h"
#include "Debug.h"

//epsilon buffer to prevent objects from sinking into solid tiles due to floating-point drift
const float SKIN_WIDTH = 0.4f;

void CPhysicsController::MoveAndSlide(CGameObject* obj, DWORD dt, std::vector<LPGAMEOBJECT>* coObjects, bool& isOnGround, int& col_nx, int& col_ny)
{
	isOnGround = false;
	col_nx = 0;
	col_ny = 0;
	if (dt == 0) return;

	float x = obj->GetX();
	float y = obj->GetY();
	float vx, vy;
	obj->GetSpeed(vx, vy);

	//total distance intended to travel this frame
	float dx = vx * dt;
	float dy = vy * dt;
	float frame_vx = vx;
	float frame_vy = vy;

	std::vector<CCollisionEvent> coEvents;
	int iterations = 0;

	//loop to resolve multi-axis collisions (e.g., hitting a corner requires 2 resolution steps)
	while (iterations < 4)
	{
		obj->SetSpeed(dx / dt, dy / dt);
		coEvents.clear();

		if (coObjects != NULL)
		{
			CCollision::GetInstance()->Scan(obj, dt, coObjects, coEvents);
		}

		//no collisions ahead, move the full distance and exit the loop
		if (coEvents.size() == 0)
		{
			x += dx;
			y += dy;
			obj->SetPosition(x, y);
			break;
		}

		CCollisionEvent* colX = NULL;
		CCollisionEvent* colY = NULL;
		//find the earliest blocking impacts on X and Y axes
		CCollision::GetInstance()->Filter(obj, coEvents, colX, colY, 1, 1, 1);

		if (colX == NULL && colY == NULL)
		{
			x += dx;
			y += dy;
			obj->SetPosition(x, y);
			break;
		}

		float min_tx = colX ? colX->t : 1.0f;
		float min_ty = colY ? colY->t : 1.0f;
		float min_t = min(min_tx, min_ty);

		//trigger collision event, call func to handle collision - for player
		for (UINT i = 0; i < coEvents.size(); i++)
		{
			CCollisionEvent& c = coEvents[i];
			if (!c.isDeleted && c.t <= min_t)
			{
				obj->OnCollisionWith(&c);
			}
		}

		//Move to the point of impact, then push out slightly SKIN_WIDTH
		if (colX && colX->t == min_t)
		{
			x += dx * min_t + colX->nx * SKIN_WIDTH;
			dx = 0;			//stop horizontal movement for the rest of this frame
			frame_vx = 0;	//stop physical velocity
			col_nx = colX->nx;
		}
		else
		{
			//slide freely along X if no wall is hit
			x += dx * min_t;
			dx -= dx * min_t;
		}

		if (colY && colY->t == min_t)
		{
			y += dy * min_t + colY->ny * SKIN_WIDTH;
			dy = 0;
			frame_vy = 0;
			col_ny = colY->ny;

			//hitting the floor (normal pointing UP -> ny < 0 in DirectX space)
			if (colY->ny < 0) isOnGround = true;
		}
		else
		{
			y += dy * min_t;
			dy -= dy * min_t;
		}

		obj->SetPosition(x, y);

		//if all momentum is absorbed, stop calculating
		if (dx == 0 && dy == 0) break;
		iterations++;
	}

	obj->SetSpeed(frame_vx, frame_vy);
}

void CPhysicsController::MoveAndBounce(CGameObject* obj, DWORD dt, std::vector<LPGAMEOBJECT>* coObjects, int& col_nx, int& col_ny)
{
	col_nx = 0;
	col_ny = 0;
	if (dt == 0) return;

	float x = obj->GetX();
	float y = obj->GetY();
	float vx, vy;
	obj->GetSpeed(vx, vy);

	float dx = vx * dt;
	float dy = vy * dt;
	float frame_vx = vx;
	float frame_vy = vy;

	std::vector<CCollisionEvent> coEvents;
	int iterations = 0;

	while (iterations < 4)
	{
		obj->SetSpeed(dx / dt, dy / dt);
		coEvents.clear();

		if (coObjects != NULL)
		{
			CCollision::GetInstance()->Scan(obj, dt, coObjects, coEvents);
		}

		if (coEvents.size() == 0)
		{
			x += dx;
			y += dy;
			obj->SetPosition(x, y);
			break;
		}

		CCollisionEvent* colX = NULL;
		CCollisionEvent* colY = NULL;
		CCollision::GetInstance()->Filter(obj, coEvents, colX, colY, 1, 1, 1);

		if (colX == NULL && colY == NULL)
		{
			x += dx;
			y += dy;
			obj->SetPosition(x, y);
			break;
		}

		float min_tx = colX ? colX->t : 1.0f;
		float min_ty = colY ? colY->t : 1.0f;
		float min_t = min(min_tx, min_ty);

		//handle collision - for enemies, bosses
		for (UINT i = 0; i < coEvents.size(); i++)
		{
			CCollisionEvent& c = coEvents[i];
			if (!c.isDeleted && c.t <= min_t)
			{
				obj->OnCollisionWith(&c);
			}
		}

		//Bounce
		if (colX && colX->t == min_t)
		{
			x += dx * min_t + colX->nx * SKIN_WIDTH;
			dx = -dx * (1.0f - min_t);
			frame_vx = -frame_vx; // Flip physical velocity
			col_nx = colX->nx;
		}
		else
		{
			x += dx * min_t;
			dx -= dx * min_t;
		}

		if (colY && colY->t == min_t)
		{
			y += dy * min_t + colY->ny * SKIN_WIDTH;
			dy = 0;
			frame_vy = 0;
			col_ny = colY->ny;
		}
		else
		{
			y += dy * min_t;
			dy -= dy * min_t;
		}

		obj->SetPosition(x, y);

		if (dx == 0 && dy == 0) break;
		iterations++;
	}

	obj->SetSpeed(frame_vx, frame_vy);
}