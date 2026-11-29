#include "pch.h"
#include "Camera.h"

CCamera* CCamera::__instance = nullptr;

CCamera::CCamera()
{
	cam_x = 0.0f;
	cam_y = 0.0f;
	width = 0;
	height = 0;

	focus_x = -1.0f;
	focus_y = -1.0f;

	//init matrix value
	zoom = 1.0f;
	rotation = 0.0f;
	needUpdate = true;
	D3DXMatrixIdentity(&transformMatrix);
}

CCamera* CCamera::GetInstance()
{
	if (__instance == nullptr) __instance = new CCamera();
	return __instance;
}

void CCamera::Reset()
{
	cam_x = 0.0f;
	cam_y = 0.0f;
	focus_x = -1.0f;	//negative focus makes SmoothFollow snap to the target on its first call
	focus_y = -1.0f;
	needUpdate = true;
}

void CCamera::UpdateMatrix() const
{
	// Early exit to save CPU cycles if camera state hasn't changed
	if (!needUpdate) return;

	D3DXMATRIX matTranslate;
	// DX10 renders bottom-up. To move the camera down (+Y), we must translate the world up (+Y).
	D3DXMatrixTranslation(&matTranslate, -cam_x, cam_y, 0.0f);

	D3DXMATRIX matCenter, matScale, matRot, matCenterInv;
	// Shift pivot to screen center -> Scale/Rotate -> Restore pivot
	D3DXMatrixTranslation(&matCenter, -width / 2.0f, -height / 2.0f, 0.0f);
	D3DXMatrixScaling(&matScale, zoom, zoom, 1.0f);
	D3DXMatrixRotationZ(&matRot, rotation);
	D3DXMatrixTranslation(&matCenterInv, width / 2.0f, height / 2.0f, 0.0f);

	// Composite matrix: Translate -> Center Pivot -> Scale/Rotate -> Restore Pivot
	transformMatrix = matTranslate * matCenter * matScale * matRot * matCenterInv;

	// Reset dirty flag after cache update
	needUpdate = false;
}

D3DXMATRIX CCamera::GetTransformMatrix() const
{
	UpdateMatrix();
	return transformMatrix;
}

void CCamera::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = cam_x - CULLING_PADDING;
	top = cam_y - CULLING_PADDING;
	right = cam_x + (float)width + CULLING_PADDING;
	bottom = cam_y + (float)height + CULLING_PADDING;
}

void CCamera::SmoothFollow(float targetX, float targetY, DWORD dt)
{
	if (focus_x < 0)
	{
		focus_x = targetX;
		focus_y = targetY;
		cam_x = focus_x - (width / 2.0f);
		cam_y = focus_y - (height / 2.0f);
		needUpdate = true;
		return;
	}

	// Deadzone boundaries: Camera ignores minor target movements within this inner box to prevent screen jitter
	float deadzone_w = 30.0f;
	float deadzone_h = 50.0f;

	if (targetX < focus_x - deadzone_w) focus_x = targetX + deadzone_w;
	if (targetX > focus_x + deadzone_w) focus_x = targetX - deadzone_w;

	if (targetY < focus_y - deadzone_h) focus_y = targetY + deadzone_h;
	if (targetY > focus_y + deadzone_h) focus_y = targetY - deadzone_h;

	float ideal_cx = focus_x - (width / 2.0f);
	float ideal_cy = focus_y - (height / 2.0f);

	// LERP (Linear Interpolation): Glide the camera smoothly towards the ideal position based on delta time
	float lerp_factor = 0.005f * dt;
	if (lerp_factor > 1.0f) lerp_factor = 1.0f;

	cam_x += (ideal_cx - cam_x) * lerp_factor;
	cam_y += (ideal_cy - cam_y) * lerp_factor;

	// Invalidate cached matrix to force recalculation on the next render pass
	needUpdate = true;
}