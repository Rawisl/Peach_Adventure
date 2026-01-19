#pragma once
#include "GameSprite.h"
class Peach : private GameSprite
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

	Peach();

	void Init(ID3D10Device* pDevice); // Gọi hàm Load của sprite trong này


	void Update(float dt); //xử lý dựa trên state, VD: ngồi thì không được nhận phím di chuyển
	void Render(ID3DX10Sprite* spriteObject);
	void Jump();
	void Run();
	void SetState();

private:
	GameSprite Sprite;
	PeachState CurrentState;
	bool isBig;
	float X, Y;
	float vX, vY; //velocity đó bro

};

