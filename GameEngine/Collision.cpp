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

	t = -1.0f;			// Mặc định là không va chạm
	nx = ny = 0;

	// Tính khoảng cách cần đi để CẠNH ĐẦU TIÊN (entry) và CẠNH CUỐI CÙNG (exit) chạm nhau
	if (dx > 0)
	{
		dx_entry = sl - mr; // Quãng đường từ rìa phải vật M đến rìa trái vật S
		dx_exit = sr - ml;  // Quãng đường từ rìa trái vật M vượt qua mặt phải vật S
	}
	else if (dx < 0)
	{
		dx_entry = sr - ml;
		dx_exit = sl - mr;
	}
	else
	{
		dx_entry = 0.0f; // Tránh lỗi chia cho 0
		dx_exit = 0.0f;
	}

	if (dy > 0) // Trục Y trong DirectX hướng xuống (dy > 0 là đang rơi)
	{
		dy_entry = st - mb; // Rìa dưới M chạm rìa trên S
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

	// Tính thời gian t (Thời gian = Quãng đường / Vận tốc)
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

	// Thời điểm thực sự xảy ra va chạm là thời điểm lớn nhất giữa trục X và Y
	// (Vật phải lọt hẳn vào vùng không gian của S trên cả 2 trục thì mới tính là chạm)
	if ((tx_entry < 0.0f && ty_entry < 0.0f) || tx_entry > 1.0f || ty_entry > 1.0f) return;

	t_entry = max(tx_entry, ty_entry);
	t_exit = min(tx_exit, ty_exit);

	// Nếu thời gian thoát ra khỏi vật thể S (t_exit) lại nhỏ hơn thời gian đi vào (t_entry)
	// => Tức là đi lướt qua nhau ở ngoài không gian, không hề chạm
	if (t_entry > t_exit) return;

	// Ghi nhận kết quả
	t = t_entry;

	// Dựa vào thời gian entry của trục nào lớn hơn để suy ra nó đụng tường ngang hay dọc
	if (tx_entry > ty_entry)
	{
		ny = 0;
		dx > 0 ? nx = -1 : nx = 1; // Nếu dx > 0 (đi sang phải) thì dội ngược lại sang trái (nx = -1)
	}
	else
	{
		nx = 0;
		dy > 0 ? ny = -1 : ny = 1; // Nếu rơi xuống (dy > 0) thì dội lên trên (ny = -1)
	}
}

// ==========================================================
// 2. HÀM WRAPPER: Ép kiểu và chuẩn bị dữ liệu
// ==========================================================
CCollisionEvent* CCollision::SweptAABB(LPGAMEOBJECT objSrc, DWORD dt, LPGAMEOBJECT objDest)
{
	float sl, st, sr, sb;		// static object bbox
	float ml, mt, mr, mb;		// moving object bbox
	float t;    // t là số thực (thời gian)
	int nx, ny; // nx, ny phải là số nguyên (hướng va chạm)

	float mvx, mvy;
	float svx, svy;

	objSrc->GetSpeed(mvx, mvy);
	objDest->GetSpeed(svx, svy);

	// Tính vận tốc TƯƠNG ĐỐI của vật M so với vật S
	// Lý do: Thuật toán Swept AABB lõi chỉ hoạt động khi vật S đứng yên.
	// Bằng cách lấy vận tốc M trừ vận tốc S, ta biến mọi bài toán S chuyển động thành S đứng yên.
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

		// Không tự xét va chạm với chính mình
		if (objDest == objSrc) continue;

		CCollisionEvent* e = SweptAABB(objSrc, dt, objDest);

		if (e->WasCollided() == 1)
			coEvents.push_back(e);
		else
			delete e; // Nếu t = -1 (không chạm) thì hủy ngay để tiết kiệm RAM
	}

	// Sắp xếp các Event từ t nhỏ nhất đến lớn nhất (Chạm sớm thì đứng đầu mảng)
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

	// Cùng 1 frame có thể đụng 5 vật. Ta chỉ cần tìm 1 vật cản trên trục X sớm nhất và 1 vật cản trên trục Y sớm nhất.
	for (UINT i = 0; i < coEvents.size(); i++)
	{
		CCollisionEvent* c = coEvents[i];
		if (c->isDeleted) continue;

		// Bỏ qua object không block (VD: Nấm ăn vào thì biến mất, không cản đường xuyên qua)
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

	// Trả về kết quả vào 2 con trỏ colX và colY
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