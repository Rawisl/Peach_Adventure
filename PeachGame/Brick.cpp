#include "pch.h"
#include "Brick.h"

void CBrick::Render(CCamera* cam)
{
	// Bỏ trống hoàn toàn. Daddy cmap lo cho rồi
	// sau này muốn viết hàm RenderBoundingBox() vẽ khung màu đỏ để debug thì bỏ vô đây
}

void CBrick::GetBoundingBox(float& l, float& t, float& r, float& b)
{
	l = x;
	t = y;
	r = x + width;
	b = y + height;
}