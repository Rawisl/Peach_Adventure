#include "pch.h"
#include "Collision.h"
#include "GameObject.h"
#include "Debug.h"

CCollision* CCollision::__instance = NULL;

CCollision* CCollision::GetInstance()
{
	if (__instance == NULL) __instance = new CCollision();
	return __instance;
}

bool CCollision::IsIntersect(float l1, float t1, float r1, float b1, float l2, float t2, float r2, float b2)
{
	if (l1 > r2 || r1 < l2) return false;
	if (t1 > b2 || b1 < t2) return false;
	return true;
}

void CCollision::SweptAABB(
	float ml, float mt, float mr, float mb, float dx, float dy,
	float sl, float st, float sr, float sb,
	float& t, int& nx, int& ny)
{
	float dx_entry, dx_exit, tx_entry, tx_exit;
	float dy_entry, dy_exit, ty_entry, ty_exit;

	float t_entry;
	float t_exit;

	t = -1.0f;
	nx = ny = 0;

	float bl = dx > 0 ? ml : ml + dx;
	float bt = dy > 0 ? mt : mt + dy;
	float br = dx > 0 ? mr + dx : mr;
	float bb = dy > 0 ? mb + dy : mb;

	if (br <= sl || bl >= sr || bb <= st || bt >= sb) return;

	if (dx > 0)
	{
		dx_entry = sl - mr;
		dx_exit = sr - ml;
	}
	else if (dx < 0)
	{
		dx_entry = sr - ml;
		dx_exit = sl - mr;
	}
	else
	{
		dx_entry = 0.0f;
		dx_exit = 0.0f;
	}

	if (dy > 0)
	{
		dy_entry = st - mb;
		dy_exit = sb - mt;
	}
	else if (dy < 0)
	{
		dy_entry = sb - mt;
		dy_exit = st - mb;
	}
	else
	{
		dy_entry = 0.0f;
		dy_exit = 0.0f;
	}

	if (dx == 0)
	{
		tx_entry = -std::numeric_limits<float>::infinity();
		tx_exit = std::numeric_limits<float>::infinity();
	}
	else
	{
		tx_entry = dx_entry / dx;
		tx_exit = dx_exit / dx;
	}

	if (dy == 0)
	{
		ty_entry = -std::numeric_limits<float>::infinity();
		ty_exit = std::numeric_limits<float>::infinity();
	}
	else
	{
		ty_entry = dy_entry / dy;
		ty_exit = dy_exit / dy;
	}

	if ((tx_entry < 0.0f && ty_entry < 0.0f) || tx_entry > 1.0f || ty_entry > 1.0f) return;

	t_entry = max(tx_entry, ty_entry);
	t_exit = min(tx_exit, ty_exit);

	if (t_entry > t_exit) return;

	t = t_entry;

	if (tx_entry > ty_entry)
	{
		ny = 0;
		dx > 0 ? nx = -1 : nx = 1;
	}
	else
	{
		nx = 0;
		dy > 0 ? ny = -1 : ny = 1;
	}
}

CCollisionEvent CCollision::SweptAABB(LPGAMEOBJECT objSrc, DWORD dt, LPGAMEOBJECT objDest)
{
	float sl, st, sr, sb;
	float ml, mt, mr, mb;
	float t;
	int nx, ny;

	float mvx, mvy;
	float svx, svy;

	objSrc->GetSpeed(mvx, mvy);
	objDest->GetSpeed(svx, svy);

	// Relative velocity limits the calculation to treating the destination as stationary
	float dx = (mvx - svx) * dt;
	float dy = (mvy - svy) * dt;

	objSrc->GetBoundingBox(ml, mt, mr, mb);
	objDest->GetBoundingBox(sl, st, sr, sb);

	//MTV PATCH: PREVENT MICRO-OVERLAP LOCKUPS
	//checks if boxes are already intersecting due to floating-point drift
	bool isOverlapping = !(ml >= sr || mr <= sl || mt >= sb || mb <= st);
	if (isOverlapping)
	{
		float overlap_l = sr - ml; 
		float overlap_r = mr - sl; 
		float overlap_t = sb - mt; 
		float overlap_b = mb - st; 

		float min_x = min(overlap_l, overlap_r);
		float min_y = min(overlap_t, overlap_b);

		nx = 0; ny = 0;
		
		//find the axis of least penetration to push the object out
		if (min_x < min_y) {
			nx = (overlap_l < overlap_r) ? 1 : -1;
		} else {
			ny = (overlap_t < overlap_b) ? 1 : -1;
		}

		//return immediate collision (t=0) to trigger standard resolution response
		return CCollisionEvent(0.0f, nx, ny, dx, dy, objDest, objSrc);
	}

	this->SweptAABB(
		ml, mt, mr, mb, dx, dy,
		sl, st, sr, sb,
		t, nx, ny
	);

	return CCollisionEvent(t, nx, ny, dx, dy, objDest, objSrc);
}

void CCollision::Scan(LPGAMEOBJECT objSrc, DWORD dt, vector<LPGAMEOBJECT>* objDests, vector<CCollisionEvent>& coEvents)
{
	for (UINT i = 0; i < objDests->size(); i++)
	{
		LPGAMEOBJECT objDest = objDests->at(i);

		if (objDest == objSrc) continue;

		CCollisionEvent e = SweptAABB(objSrc, dt, objDest);

		if (e.WasCollided() == 1)
			coEvents.push_back(e);
	}

	//sort events chronologically to guarantee we resolve the earliest impacts first
	std::sort(coEvents.begin(), coEvents.end(), CCollisionEvent::compare);
}

void CCollision::Filter(LPGAMEOBJECT objSrc, vector<CCollisionEvent>& coEvents, CCollisionEvent*& colX, CCollisionEvent*& colY, int filterBlock, int filterX, int filterY)
{
	float min_tx = 1.0f;
	float min_ty = 1.0f;
	int min_ix = -1;
	int min_iy = -1;

	for (UINT i = 0; i < coEvents.size(); i++)
	{
		CCollisionEvent& c = coEvents[i];
		if (c.isDeleted) continue;
		if (c.obj->IsBlocking() == 0 && filterBlock == 1) continue;

		if (c.t <= min_tx && c.nx != 0 && filterX == 1)
		{
			min_tx = c.t; min_ix = i;
		}

		if (c.t <= min_ty && c.ny != 0 && filterY == 1)
		{
			min_ty = c.t; min_iy = i;
		}
	}

	if (min_ix >= 0) colX = &coEvents[min_ix];
	if (min_iy >= 0) colY = &coEvents[min_iy];
}