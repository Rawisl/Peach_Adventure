#include "pch.h"
#include "Brick.h"

void CBrick::Render(CCamera* cam)
{
	// Bỏ trống hoàn toàn. Nó là khối vô hình chặn vật lý, hình ảnh mặt đất đã do CMap lo.
	// (Trừ khi sau này ông muốn viết hàm RenderBoundingBox() vẽ khung màu đỏ để debug)
}

void CBrick::GetBoundingBox(float& l, float& t, float& r, float& b)
{
	l = x;
	t = y;
	r = x + width;
	b = y + height;
}