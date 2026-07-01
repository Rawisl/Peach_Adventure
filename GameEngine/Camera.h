#pragma once

class CCamera
{
private:
	static CCamera* __instance;
	float cam_x;
	float cam_y;

public:
	CCamera();
	void SetCamPos(float x, float y) { cam_x = x; cam_y = y; }
	float GetCamX() { return cam_x; }
	float GetCamY() { return cam_y; }

	static CCamera* GetInstance();
};