#pragma once
#include <Windows.h>
#include <d3dx10.h>
#include "Camera.h"
#include <vector>

class CGameObject;
typedef CGameObject* LPGAMEOBJECT;

class CGameObject
{
protected:
	float x;
	float y;

	float vx;
	float vy;

	int state;

	int nx; //để lật sprite trái phải
public:

	//bấm trái -> set nx = -1;
	//bấm phải -> set nx = 1;

	CGameObject(float x = 0.0f, float y = 0.0f, float vx = 0.0f, float vy = 0.0f, int state = -1, int nx = 1);

	void SetPosition(float x, float y) { this->x = x, this->y = y; }
	void SetSpeed(float vx, float vy) { this->vx = vx, this->vy = vy; }
	void SetState(int state) { this->state = state; }

	int GetState() { return state; }
	float GetX() { return x; }
	float GetY() { return y; }

	// Khai báo khung va chạm AABB
	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom) = 0;

	// Hàm vẽ cho World Space có trừ đi tọa độ camera
	virtual void Render(CCamera* cam = CCamera::GetInstance()) = 0;

	// Hàm vẽ cho Screen Space không dùng camera

	virtual void RenderUI() {}
	// Bổ sung danh sách các object khác để chuẩn bị cho xét va chạm
	virtual void Update(DWORD dt, std::vector<LPGAMEOBJECT>* coObjects = NULL) = 0;

	virtual ~CGameObject() {}
};
