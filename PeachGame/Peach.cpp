#include "Peach.h"
#include "Animation.h"
#include "Animations.h"

void CPeach::Update(DWORD dt)
{
	x += vx * dt;

	int BackBufferWidth = CGame::GetInstance()->GetBackBufferWidth();
	if (x <= 0 || x >= BackBufferWidth - BIG_PEACH_WIDTH) {

		vx = -vx;

		if (x <= 0)
		{
			x = 0;
		}
		else if (x >= BackBufferWidth - BIG_PEACH_WIDTH)
		{
			x = (float)(BackBufferWidth - BIG_PEACH_WIDTH);
		}
	}
}

void CPeach::Render()
{
	LPANIMATION ani;

	//[RED FLAG][TODO]: Student needs to think about how to associate this animation/asset to Mario!!

	ani = CAnimations::GetInstance()->Get(500);
	//else ani = CAnimations::GetInstance()->Get(501);

	ani->Render(x, y);
}