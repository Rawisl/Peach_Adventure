#pragma once

#include <Windows.h>
#include <d3dx10.h>
class CGameObject
{
protected:
	float x;
	float y;
	int nx; //để lật sprite trái phải
public:

	//bấm trái -> set nx = -1;
	//bấm phải -> set nx = 1;

	CGameObject(float x = 0.0f, float y = 0.0f, int nx = 1);

	void SetPosition(float x, float y) { this->x = x, this->y = y; }
	float GetX() { return x; }
	float GetY() { return y; }

	virtual void Update(DWORD dt) = 0;
	virtual void Render() = 0;

};
typedef CGameObject* LPGAMEOBJECT;
