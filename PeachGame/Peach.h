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


#pragma region ANIMATION_ID

#define ID_ANI_PEACH_IDLE_RIGHT 100

#define ID_ANI_PEACH_WALKING 200

#define ID_ANI_PEACH_RUNNING 300

#define ID_ANI_PEACH_JUMP 400

#define ID_ANI_PEACH_CROUCHING 500

#define ID_ANI_PEACH_SKID 600

#pragma endregion

#define GROUND_Y 160.0f

#define PEACH_SIT_HEIGHT_ADJUST 4.0f

class CPeach : public CGameObject
{
public:
	enum EPeachState
	{

		PEACH_STATE_IDLE_RIGHT = 0,
		PEACH_STATE_IDLE_LEFT = 1,

		PEACH_STATE_WALKING_RIGHT = 100,
		PEACH_STATE_WALKING_LEFT = 101,

		PEACH_STATE_RUNNING_RIGHT = 102,
		PEACH_STATE_RUNNING_LEFT = 104,

		PEACH_STATE_JUMP_RIGHT = 200,
		PEACH_STATE_JUMP_LEFT = 201,

		PEACH_STATE_CROUCH_RIGHT = 300, //chỉ khi to
		PEACH_STATE_CROUCH_LEFT = 301,

		PEACH_STATE_SKID_RIGHT = 400,
		PEACH_STATE_SKID_LEFT = 401,

		PEACH_STATE_FALL_RIGHT = 500,
		PEACH_STATE_FALL_LEFT = 501,

		PEACH_STATE_CLIMB_RIGHT = 600,
		PEACH_STATE_CLIMB_LEFT = 601,

		PEACH_STATE_DIE = 700, //chỉ khi nhỏ

	};

	CPeach(float x, float y, EPeachState CurrentState = 0,
		BOOLEAN isBig = false) :CGameObject(x, y)
	{
		this->CurrentState = CurrentState;
		this->isBig = isBig;
		maxVx = 0.0f;
		ax = 0.0f;
	};

	void Update(DWORD dt); //xử lý dựa trên state, VD: ngồi thì không được nhận phím di chuyển
	void Render();
	void SetState(int state);

private:
	EPeachState CurrentState;
	BOOLEAN isBig; //to nhỏ để quyết định có crouch đc hay k
	float maxVx;
	float ax;				// acceleration on x 
};

