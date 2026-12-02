#pragma once
#include <Windows.h>
#include <d3dx10.h>

#define CULLING_PADDING 16.0f

class CCamera
{
private:
	static CCamera* __instance;
	float cam_x;
	float cam_y;
	int width;
	int height;

	float focus_x;
	float focus_y;

	float zoom;
	float rotation;
	mutable D3DXMATRIX transformMatrix;

	// Dirty Flag pattern: Prevents redundant and expensive matrix multiplications when the camera is idle
	mutable bool needUpdate;

	// Calculates and caches the affine transformation matrix for the rendering pipeline
	void UpdateMatrix() const;

public:
	CCamera();

	//back to the initial state so a reloaded scene does not inherit the previous camera
	void Reset();

	void SetCamPos(float x, float y) { cam_x = x; cam_y = y; needUpdate = true; }
	float GetCamX() { return cam_x; }
	float GetCamY() { return cam_y; }

	//size of the screen (back buffer) in real pixels
	void SetSize(int w, int h) { width = w; height = h; needUpdate = true; }
	int GetWidth() { return width; }
	int GetHeight() { return height; }

	//size of the part of the WORLD the camera sees, in world pixels: the screen size divided by the zoom.
	//Culling, activation zones and clamping must use these, not the screen size.
	float GetViewWidth() { return width / zoom; }
	float GetViewHeight() { return height / zoom; }

	void SetZoom(float z) { zoom = z; needUpdate = true; }
	float GetZoom() { return zoom; }
	void SetRotation(float r) { rotation = r; needUpdate = true; }
	float GetRotation() { return rotation; }

	D3DXMATRIX GetTransformMatrix() const;

	void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	void SmoothFollow(float targetX, float targetY, DWORD dt);

	static CCamera* GetInstance();
};