#pragma once
#include "GameObject.h"
#include <vector>

class CPhysicsController
{
public:
	//for player
	static void MoveAndSlide(CGameObject* obj, DWORD dt, std::vector<LPGAMEOBJECT>* coObjects, bool& isOnGround, int& col_nx, int& col_ny);

	//for enemies & items
	static void MoveAndBounce(CGameObject* obj, DWORD dt, std::vector<LPGAMEOBJECT>* coObjects, int& col_nx, int& col_ny);
};