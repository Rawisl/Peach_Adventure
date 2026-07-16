#pragma once
#include "GameObject.h"
#include "Game.h"

#define PEACH_WIDTH 16.0f
#define PEACH_HEIGHT 18.0f

#define BIG_PEACH_WIDTH 30.0f
#define BIG_PEACH_HEIGHT 32.0f

#define PEACH_WALKING_SPEED		0.1f
#define PEACH_RUNNING_SPEED		0.2f

#define PEACH_ACCEL_WALK_X	0.0005f
#define PEACH_ACCEL_RUN_X	0.0007f

#define PEACH_JUMP_SPEED_Y		0.5f
#define PEACH_JUMP_RUN_SPEED_Y	0.6f

#define PEACH_GRAVITY			0.002f

#define PEACH_LEVEL_SMALL	1
#define PEACH_LEVEL_BIG		2   // Ăn nấm
#define PEACH_LEVEL_FIRE	3   // Ăn hoa (Bắn chưởng)
#define PEACH_LEVEL_TAIL	4   // Ăn lá cây (Có đuôi)

#pragma region ANIMATION_ID

#define ID_ANI_PEACH_IDLE "ani_peach_idle"

#define ID_ANI_PEACH_WALKING "ani_peach_walking"

#define ID_ANI_PEACH_RUNNING "ani_peach_running"

#define ID_ANI_PEACH_JUMP "ani_peach_jump"

#define ID_ANI_PEACH_FALL "ani_peach_fall"

#define ID_ANI_PEACH_CROUCHING "ani_peach_crouching"

#define ID_ANI_PEACH_SKID "ani_peach_skid"

#define ID_ANI_PEACH_DIE "ani_peach_die"

#pragma endregion

#define GROUND_Y 160.0f

#define PEACH_SIT_HEIGHT_ADJUST 2.0f

class CPeach : public CGameObject
{
public:
	enum EPeachState
	{

		PEACH_STATE_IDLE = 0,

		PEACH_STATE_WALKING_RIGHT = 100,
		PEACH_STATE_WALKING_LEFT = 101,

		PEACH_STATE_RUNNING_RIGHT = 102,
		PEACH_STATE_RUNNING_LEFT = 103,

		PEACH_STATE_JUMP = 200,
		PEACH_STATE_JUMP_RELEASE = 201,
		PEACH_STATE_FALL = 202,

		PEACH_STATE_CROUCH = 300,
		PEACH_STATE_CROUCH_RELEASE = 301,

		PEACH_STATE_SKID = 400,

		PEACH_STATE_CLIMB = 500,

		PEACH_STATE_ATTACK = 600,

		PEACH_STATE_DIE = 700, //chỉ khi nhỏ

	};

	CPeach(float x, float y, EPeachState CurrentState = PEACH_STATE_IDLE,
		int level = 1) :CGameObject(x, y)
	{
		this->CurrentState = CurrentState;
		this->level = level;
		maxVx = 0.0f;
		ax = 0.0f;
	};
	// Đổi signature của Update xử lý dựa trên state, VD: ngồi thì không được nhận phím di chuyển
	void Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects = NULL) override;

	// Thêm hàm lấy Bounding Box
	void GetBoundingBox(float& left, float& top, float& right, float& bottom) override;
	void Render(CCamera* cam) override;
	void SetState(int state);
	int GetState() { return this->state; }

private:
	EPeachState CurrentState;
	int level; //Level liên quan đến trạng thái to nhỏ hoặc khi nhặt đồ của player
	float maxVx;
	float ax;				// acceleration on x 
	bool isOnGround;
};

