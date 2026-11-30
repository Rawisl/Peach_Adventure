#pragma once
#include "DynamicObject.h"
#include "Animation.h"
#include "Game.h"

//PHYSIC CONST
#define PEACH_WALKING_SPEED		0.1f
#define PEACH_RUNNING_SPEED		0.2f

#define PEACH_ACCEL_WALK_X		0.0003f
#define PEACH_ACCEL_RUN_X		0.0005f
#define PEACH_ACCEL_SKID_X		0.0006f
#define PEACH_FRICTION			0.0005f

#define PEACH_JUMP_SPEED_Y		0.5f
#define PEACH_JUMP_RUN_SPEED_Y	0.6f
#define PEACH_GRAVITY			0.002f
#define PEACH_MAX_FALL_SPEED	0.7f	//terminal velocity: keeps a long fall from skipping past tiles

//BOUNDING BOX SIZE
#define PEACH_BBOX_WIDTH_SMALL	13.0f
#define PEACH_BBOX_HEIGHT_SMALL	15.6f
#define PEACH_BBOX_WIDTH_BIG	30.0f
#define PEACH_BBOX_HEIGHT_BIG	32.0f
#define PEACH_SIT_HEIGHT_ADJUST	1.0f

//EFFECT TTL
#define PEACH_UNTOUCHABLE_TIME	2000
#define PEACH_TRANSFORM_TIME	500

class CPeach : public CDynamicObject
{
public:

	enum EPeachState
	{
		STATE_IDLE = 0,
		STATE_WALKING,
		STATE_RUNNING,
		STATE_JUMPING,
		STATE_FALLING,
		STATE_CROUCHING,
		STATE_SKIDDING,
		STATE_DIE,
		STATE_TRANSFORMING
	};

	enum EPeachLevel
	{
		LEVEL_SMALL = 1,
		LEVEL_BIG = 2,
		LEVEL_FIRE = 3,
		LEVEL_TAIL = 4
	};
private:
	int level; //Level liên quan đến trạng thái to nhỏ hoặc khi nhặt đồ của player

	float maxVx;
	float ax;				// acceleration on x 
	bool isOnGround;

	int target_nx;
	bool isHoldingRun;
	bool isCrouching;

	//ms left, counted down with dt in Update (0 = inactive)
	int untouchableTimer;
	int transformTimer;

	//private func to map peach's anim
	int GetAnimationId();

	//this Peach's own playback state (the Animation data itself is shared)
	CAnimationPlayer animPlayer;

public:
	CPeach(float x, float y, int level = LEVEL_SMALL);

	//Update xử lý dựa trên state, VD: ngồi thì không được nhận phím di chuyển
	void Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects = NULL) override;
	void Render(CCamera* cam) override;
	void GetBoundingBox(float& left, float& top, float& right, float& bottom) override;

	virtual int IsBlocking() { return 0; }
	void SetState(int state);
	void SetLevel(int l);
	void StartUntouchable() { untouchableTimer = PEACH_UNTOUCHABLE_TIME; }

	//collision callback
	void OnCollisionWith(CCollisionEvent* e) override;
	//Delegate key
	void SetIntentDirection(int dir) { target_nx = dir; }
	void SetIntentRun(bool run) { isHoldingRun = run; }
	void SetIntentCrouch(bool crouch) { isCrouching = crouch; }
	void OnKeyDown(int KeyCode);
	void OnKeyUp(int KeyCode);
};

