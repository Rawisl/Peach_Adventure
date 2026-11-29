#include"pch.h"
#include "Animation.h"

CAnimation::~CAnimation()
{
	for (LPANIMATION_FRAME f : frames) delete f;
	frames.clear();
}

void CAnimation::Add(int spriteId, DWORD time)
{
	int t = time;
	if (time == 0) t = this->defaultTime;

	LPSPRITE sprite = CSprites::GetInstance()->Get(spriteId);
	if (sprite == NULL)
	{
		DebugOut(L"[ERROR] Sprite ID %d cannot be found!\n", spriteId);
		return;
	}

	LPANIMATION_FRAME frame = new CAnimationFrame(sprite, t);
	frames.push_back(frame);
}

void CAnimationPlayer::Play(LPANIMATION ani, bool restart)
{
	if (ani == current && !restart) return;

	current = ani;
	frame = 0;
	elapsed = 0;
}

void CAnimationPlayer::Update(DWORD dt)
{
	if (current == NULL || current->GetFrameCount() == 0) return;

	elapsed += dt;

	//a long dt can cross several frames, so keep consuming. A frame with time 0 would loop forever: stop there
	while (current->GetFrameTime(frame) > 0 && elapsed >= current->GetFrameTime(frame))
	{
		elapsed -= current->GetFrameTime(frame);
		frame = (frame + 1) % current->GetFrameCount();
	}
}

void CAnimationPlayer::Render(float x, float y, float cx, float cy, int nx)
{
	if (current == NULL || current->GetFrameCount() == 0) return;

	int flipFlag = (nx < 0) ? 1 : 0;
	current->GetFrameSprite(frame)->Draw(x, y, cx, cy, flipFlag);
}
