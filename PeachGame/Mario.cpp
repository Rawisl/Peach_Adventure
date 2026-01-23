#include "Mario.h"
#include "Debug.h"

void CMario::Update(DWORD dt)
{
	//nothing here

	y += vy * dt;

	int BackBufferHeight = CGame::GetInstance()->GetBackBufferHeight();
	if (y <= 0 || y >= BackBufferHeight - 32) {

		vy = -vy;

		if (y <= 0)
		{
			y = 0;
		}
		else if (y >= BackBufferHeight- 30)
		{
			y = (float)(BackBufferHeight - 30);
		}
	}
}