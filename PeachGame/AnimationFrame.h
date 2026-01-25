#pragma once
#include "GameSprite.h"
/*
	Sprite animation
*/
class CAnimationFrame
{
private:
	LPSPRITE sprite;
	DWORD time;
public:
	CAnimationFrame(LPSPRITE sprite, DWORD time) { this->sprite = sprite; this->time = time; }

	DWORD GetTime() { return time; }

	LPSPRITE GetSprite() { return sprite; }

};

typedef CAnimationFrame* LPANIMATION_FRAME;

