#include "Peach.h"
#include "Animation.h"
#include "Animations.h"
#include "Collision.h"
// Cập nhật tham số cho Update
void CPeach::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	isOnGround = false;
	// ==========================================
		// PHA 1: TÍNH TOÁN THEO LÝ THUYẾT
		// ==========================================
	this->dt = dt;

	// Trọng lực kéo xuống
	vy += PEACH_GRAVITY * dt;
	vx += ax * dt;

	// Giới hạn vận tốc ngang mượt mà (Bảo toàn hướng di chuyển)
	float limit = abs(maxVx);
	if (vx > limit) vx = limit;
	if (vx < -limit) vx = -limit;

	// Tính quãng đường dự kiến đi được trong frame này
	dx = vx * dt;
	dy = vy * dt;

	// ==========================================
	// PHA 2: QUÉT VA CHẠM
	// ==========================================
	vector<LPCOLLISIONEVENT> coEvents;
	coEvents.clear();

	// Gọi máy tính vật lý ra quét toàn bộ map
	if (coObjects != NULL)
	{
		CCollision::GetInstance()->Scan(this, dt, coObjects, coEvents);
	}

	// ==========================================
	// PHA 3: XỬ LÝ KẾT QUẢ VÀ CẬP NHẬT TỌA ĐỘ THỰC
	// ==========================================
	if (coEvents.size() == 0)
	{
		// Không bị ai cản đường -> Di chuyển toàn bộ quãng đường dự kiến
		x += dx;
		y += dy;
	}
	else
	{
		LPCOLLISIONEVENT colX = NULL;
		LPCOLLISIONEVENT colY = NULL;

		// Lọc ra sự kiện va chạm sớm nhất trên từng trục
		CCollision::GetInstance()->Filter(this, coEvents, colX, colY, 1, 1, 1);

		// --- Trục X ---
		if (colX != NULL)
		{
			// Di chuyển sát vào tường, cộng thêm một khoảng đẩy nhẹ 0.4f để chống lỗi dính điểm ảnh (Floating point overlap)
			x += colX->t * dx + colX->nx * 0.4f;

			// Đụng tường thì mất gia tốc quán tính
			vx = 0;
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

			// ny < 0 tức là bị dội từ dưới lên -> Chạm mặt phẳng cứng
			if (colY->ny < 0)
			{
				isOnGround = true; // Đánh dấu đã chạm đất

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

	// ==========================================
	// PHA 4: DỌN RÁC BỘ NHỚ
	// ==========================================
	CCollision::GetInstance()->ClearDeleted(coEvents);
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
	if (!isOnGround)
	{
		if (vy < 0)
			aniId = ID_ANI_PEACH_JUMP;
		else
			aniId = ID_ANI_PEACH_FALL;
	}
	else
	{
		// Ưu tiên 1: Đang ngồi
		if (this->state == PEACH_STATE_CROUCH)
		{
			aniId = ID_ANI_PEACH_CROUCHING;
		}
		// Ưu tiên 2: Trượt phanh (Skid) - Chỉ xảy ra khi đang có vận tốc và bấm ngược hướng
		else if (vx != 0 && nx * vx < 0)
		{
			aniId = ID_ANI_PEACH_SKID;
		}
		// Ưu tiên 3: Tin tưởng tuyệt đối vào State để quyết định Đi/Chạy/Đứng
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
		if (isOnGround)
		{
			// Thêm dung sai 0.01f để chống sai số float lúc đi bộ
			if (abs(this->vx) > PEACH_WALKING_SPEED + 0.01f)
				vy = -PEACH_JUMP_RUN_SPEED_Y;
			else
				vy = -PEACH_JUMP_SPEED_Y;
		}
		break;

	case PEACH_STATE_JUMP_RELEASE:
		if (vy < 0)
		{
			// Cắt đôi lực nhảy hiện tại thay vì cộng cứng một hằng số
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
		// Chỉ phanh cứng vận tốc ngang khi đang đứng trên mặt đất, giữ quán tính khi trên không
		if (isOnGround)
		{
			vx = 0.0f;
		}
		break;
	}
	CGameObject::SetState(state);
}