#pragma once
#include "GameObject.h"
#include "Game.h"

#define MARIO_WIDTH 16.0f
#define MARIO_HEIGHT 18.0f

#define BIG_MARIO_WIDTH 30.0f
#define BIG_MARIO_HEIGHT 32.0f

class CMario : public CGameObject
{
public:
	enum MarioState
	{
		IDLE = 0,
		WALK,
		DIE	//mario ít state h?n vì ch? dùng cho ho?t c?nh b? ?ánh x?u khúc cu?i game trong c?t truy?n
	};

	CMario(float x, float y, float vx, float vy, LPTEXTURE texture, MarioState CurrentState = IDLE,
		bool isBig = true) :CGameObject(x, y, texture)
	{

		this->CurrentState = CurrentState;
		this->isBig = isBig;
		this->vx = vx;
		this->vy = vy;
	};

	void Update(DWORD dt);


private:
	MarioState CurrentState;
	bool isBig;
	float vx, vy; //velocity ?ó bro
};
