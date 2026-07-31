#pragma once
#include <Windows.h>
#include <vector>
#include <algorithm>

using namespace std;

class CGameObject;
typedef CGameObject* LPGAMEOBJECT;

// ==========================================================
// 1. CẤU TRÚC LƯU TRỮ THÔNG TIN MỘT VỤ VA CHẠM (EVENT)
// ==========================================================
struct CCollisionEvent
{
	LPGAMEOBJECT src_obj; // Kẻ tông (VD: Peach)
	LPGAMEOBJECT obj;     // Kẻ bị tông (VD: Cục gạch, Goomba)

	float t;              // Thời điểm va chạm (từ 0.0 đến 1.0)
	int nx, ny;           // Hướng dội lại (VD: ny = -1 là dội từ dưới lên -> đứng trên mặt đất)

	float dx, dy;         // Quãng đường dự kiến đi được trong frame này
	bool isDeleted;       // Cờ đánh dấu event bị bỏ qua (nếu tông nhiều vât cùng lúc)

	CCollisionEvent(float t, int nx, int ny, float dx = 0, float dy = 0, LPGAMEOBJECT obj = NULL, LPGAMEOBJECT src_obj = NULL)
	{
		this->t = t;
		this->nx = nx;
		this->ny = ny;
		this->dx = dx;
		this->dy = dy;
		this->obj = obj;
		this->src_obj = src_obj;
		this->isDeleted = false;
	}

	int WasCollided() { return t >= 0.0f && t <= 1.0f; }

	// Thuật toán sắp xếp: Va chạm nào xảy ra sớm hơn (t nhỏ hơn) thì xử lý trước
	static bool compare(CCollisionEvent* a, CCollisionEvent* b)
	{
		return a->t < b->t;
	}
};

typedef CCollisionEvent* LPCOLLISIONEVENT;

// ==========================================================
// 2. MÁY TÍNH VẬT LÝ (SINGLETON)
// ==========================================================
class CCollision
{
	static CCollision* __instance;
public:
	static CCollision* GetInstance();

	// Hàm lõi toán học: Trả về t, nx, ny dựa trên tọa độ 2 hcn và vận tốc
	static void SweptAABB(
		float ml, float mt, float mr, float mb, float dx, float dy,
		float sl, float st, float sr, float sb,
		float& t, int& nx, int& ny);

	// Hàm bọc (Wrapper): Lấy 2 object bất kỳ, móc BoundingBox ra rồi gọi hàm lõi ở trên
	CCollisionEvent* SweptAABB(LPGAMEOBJECT objSrc, DWORD dt, LPGAMEOBJECT objDest);

	// Quét toàn bộ danh sách coObjects, tạo ra một list các CollisionEvent hợp lệ
	void Scan(LPGAMEOBJECT objSrc, DWORD dt, vector<LPGAMEOBJECT>* objDests, vector<LPCOLLISIONEVENT>& coEvents);

	// Lọc kết quả: Trong 1 frame có thể tông 5 cục gạch, hàm này lọc ra cục gạch tông TRÚNG ĐẦU TIÊN ở trục X và trục Y
	void Filter(LPGAMEOBJECT objSrc, vector<LPCOLLISIONEVENT>& coEvents, LPCOLLISIONEVENT& colX, LPCOLLISIONEVENT& colY, int filterBlock = 1, int filterX = 1, int filterY = 1);

	// Tiêu hủy list Event sau khi xài xong để tránh leak RAM
	void ClearDeleted(vector<LPCOLLISIONEVENT>& coEvents);
};