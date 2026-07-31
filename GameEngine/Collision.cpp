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

// ==========================================================
// 1. HÀM LÕI TOÁN HỌC (SWEPT AABB)
// Tính toán thời gian t và hướng dội (nx, ny) giữa 2 hình chữ nhật
// ==========================================================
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

	// --- BẢN VÁ LỖI VA CHẠM MA: BROADPHASE AABB ---
	// Tạo một khung hộp chứa toàn bộ vị trí hiện tại và tương lai của vật M
	float bl = dx > 0 ? ml : ml + dx;
	float bt = dy > 0 ? mt : mt + dy;
	float br = dx > 0 ? mr + dx : mr;
	float bb = dy > 0 ? mb + dy : mb;

	// Nếu khung bao quát không hề chạm vào vật S thì chắc chắn không có va chạm
	if (br < sl || bl > sr || bb < st || bt > sb) return;
	// ----------------------------------------------

	// Tính khoảng cách cần đi để chạm nhau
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

	// Tính thời gian t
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

	// Lọc kết quả thời gian hợp lệ
	if ((tx_entry < 0.0f && ty_entry < 0.0f) || tx_entry > 1.0f || ty_entry > 1.0f) return;

	t_entry = max(tx_entry, ty_entry);
	t_exit = min(tx_exit, ty_exit);

	if (t_entry > t_exit) return;

	// Ghi nhận va chạm hợp lệ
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

// ==========================================================
// 2. HÀM WRAPPER: Ép kiểu và chuẩn bị dữ liệu
// ==========================================================
CCollisionEvent* CCollision::SweptAABB(LPGAMEOBJECT objSrc, DWORD dt, LPGAMEOBJECT objDest)
{
	float sl, st, sr, sb;
	float ml, mt, mr, mb;
	float t;
	int nx, ny;

	float mvx, mvy;
	float svx, svy;

	objSrc->GetSpeed(mvx, mvy);
	objDest->GetSpeed(svx, svy);

	float dx = (mvx - svx) * dt;
	float dy = (mvy - svy) * dt;

	objSrc->GetBoundingBox(ml, mt, mr, mb);
	objDest->GetBoundingBox(sl, st, sr, sb);

	this->SweptAABB(
		ml, mt, mr, mb, dx, dy,
		sl, st, sr, sb,
		t, nx, ny
	);

	CCollisionEvent* e = new CCollisionEvent(t, nx, ny, dx, dy, objDest, objSrc);
	return e;
}

// ==========================================================
// 3. QUÉT TOÀN BỘ VẬT THỂ
// ==========================================================
void CCollision::Scan(LPGAMEOBJECT objSrc, DWORD dt, vector<LPGAMEOBJECT>* objDests, vector<LPCOLLISIONEVENT>& coEvents)
{
	for (UINT i = 0; i < objDests->size(); i++)
	{
		LPGAMEOBJECT objDest = objDests->at(i);

		if (objDest == objSrc) continue;

		CCollisionEvent* e = SweptAABB(objSrc, dt, objDest);

		if (e->WasCollided() == 1)
			coEvents.push_back(e);
		else
			delete e;
	}

	std::sort(coEvents.begin(), coEvents.end(), CCollisionEvent::compare);
}

// ==========================================================
// 4. LỌC VA CHẠM (GIẢI QUYẾT XUNG ĐỘT)
// ==========================================================
void CCollision::Filter(LPGAMEOBJECT objSrc, vector<LPCOLLISIONEVENT>& coEvents, LPCOLLISIONEVENT& colX, LPCOLLISIONEVENT& colY, int filterBlock, int filterX, int filterY)
{
	float min_tx = 1.0f;
	float min_ty = 1.0f;
	int min_ix = -1;
	int min_iy = -1;

	for (UINT i = 0; i < coEvents.size(); i++)
	{
		CCollisionEvent* c = coEvents[i];
		if (c->isDeleted) continue;

		if (c->obj->IsBlocking() == 0 && filterBlock == 1) continue;

		if (c->t < min_tx && c->nx != 0 && filterX == 1)
		{
			min_tx = c->t; min_ix = i;
		}

		if (c->t < min_ty && c->ny != 0 && filterY == 1)
		{
			min_ty = c->t; min_iy = i;
		}
	}

	if (min_ix >= 0) colX = coEvents[min_ix];
	if (min_iy >= 0) colY = coEvents[min_iy];
}

// ==========================================================
// 5. DỌN RÁC
// ==========================================================
void CCollision::ClearDeleted(vector<LPCOLLISIONEVENT>& coEvents)
{
	for (UINT i = 0; i < coEvents.size(); i++)
	{
		delete coEvents[i];
	}
	coEvents.clear();
}