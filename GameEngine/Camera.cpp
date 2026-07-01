#include "pch.h"
#include "Camera.h"

CCamera* CCamera::__instance = nullptr;

CCamera::CCamera()
{
	cam_x = 0.0f;
	cam_y = 0.0f;
}

CCamera* CCamera::GetInstance()
{
	if (__instance == nullptr) __instance = new CCamera();
	return __instance;
}