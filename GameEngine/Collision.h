#pragma once
#include <Windows.h>
#include <vector>
#include <algorithm>

using namespace std;

class CGameObject;
typedef CGameObject* LPGAMEOBJECT;

//represents a collision occurrence. Designed as a Value Type to avoid heap allocation overhead
struct CCollisionEvent
{
	LPGAMEOBJECT src_obj;
	LPGAMEOBJECT obj;

	float t; //time of impact (0.0f to 1.0f)
	int nx, ny; //collision normals (Direction of impact)

	float dx, dy; //velocity during impact
	bool isDeleted;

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

	//checks if the collision occurs within the current frame's time step
	int WasCollided() const { return t >= 0.0f && t <= 1.0f; }

	//sorts events chronologically earliest impact first
	static bool compare(const CCollisionEvent& a, const CCollisionEvent& b)
	{
		return a.t < b.t;
	}
};

//handling broadphase queries and narrowphase SweptAABB resolution
class CCollision
{
	static CCollision* __instance;
public:
	static CCollision* GetInstance();

	//Core math algorithm computing the time and normal of intersection between two moving AABBs
	static void SweptAABB(
		float ml, float mt, float mr, float mb, float dx, float dy,
		float sl, float st, float sr, float sb,
		float& t, int& nx, int& ny);

	CCollisionEvent SweptAABB(LPGAMEOBJECT objSrc, DWORD dt, LPGAMEOBJECT objDest);
	void Scan(LPGAMEOBJECT objSrc, DWORD dt, vector<LPGAMEOBJECT>* objDests, vector<CCollisionEvent>& coEvents);
	void Filter(LPGAMEOBJECT objSrc, vector<CCollisionEvent>& coEvents, CCollisionEvent*& colX, CCollisionEvent*& colY, int filterBlock = 1, int filterX = 1, int filterY = 1);

	static bool IsIntersect(float l1, float t1, float r1, float b1, float l2, float t2, float r2, float b2);
};