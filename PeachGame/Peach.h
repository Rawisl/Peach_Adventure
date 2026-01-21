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

	CPeach(float x, float y, float vx, float vy, LPTEXTURE texture, PeachState CurrentState = IDLE,
		bool isBig = false) :CGameObject(x, y, texture)
	{

		this->CurrentState = CurrentState;
		this->isBig = isBig;
		this->vx = vx;
		this->vy = vy;
	};

	void Update(DWORD dt); //xử lý dựa trên state, VD: ngồi thì không được nhận phím di chuyển


private:
	PeachState CurrentState;
	bool isBig;
	float vx, vy; //velocity đó bro
};

