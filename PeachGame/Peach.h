#pragma once
#include "GameObject.h"
#include "Game.h"

#define PEACH_WIDTH 16.0f
#define PEACH_HEIGHT 18.0f

#define BIG_PEACH_WIDTH 30.0f
#define BIG_PEACH_HEIGHT 32.0f

class CPeach : public CGameObject
{
public:
	enum PeachState
	{
		IDLE = 0,
		WALK,
		CROUCH, //chỉ khi to
		JUMP,
		FALL,
		SKID,
		CLIMB,
		DIE //chỉ khi nhỏ
	};

	CPeach(float x, float y, int nx, float vx, float vy, PeachState CurrentState = IDLE,
		BOOLEAN isBig = false) :CGameObject(x, y, nx)
	{
		this->CurrentState = CurrentState;
		this->isBig = isBig;
		this->vx = vx;
		this->vy = vy;
	};

	void Update(DWORD dt); //xử lý dựa trên state, VD: ngồi thì không được nhận phím di chuyển
	void Render();

private:
	PeachState CurrentState;
	BOOLEAN isBig; //to nhỏ để quyết định có crouch đc hay k
	float vx, vy; //velocity đó bro
};

