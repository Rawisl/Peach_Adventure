#include"pch.h"
#include "Animation.h"

void CAnimation::Add(std::string spriteId, DWORD time)
{
	int t = time;
	if (time == 0) t = this->defaultTime;

	LPSPRITE sprite = CSprites::GetInstance()->Get(spriteId);
	LPANIMATION_FRAME frame = new CAnimationFrame(sprite, t);
	frames.push_back(frame);
}

void CAnimation::Render(float x, float y, float cx, float cy, int nx)
{
	DWORD now = GetTickCount64();
	if (currentFrame == -1)
	{
		currentFrame = 0;
		lastFrameTime = now;
	}
	else
	{
		DWORD t = frames[currentFrame]->GetTime();
		if (now - lastFrameTime > t)
		{
			currentFrame++;
			lastFrameTime = now;
			if (currentFrame == frames.size()) currentFrame = 0;
		}
	}

	// Chuyển đổi nx (-1 hoặc 1) của GameObject sang flipFlag (0 hoặc 1) của Sprite
	int flipFlag = (nx < 0) ? 1 : 0;

	frames[currentFrame]->GetSprite()->Draw(x, y, cx, cy, flipFlag);
}