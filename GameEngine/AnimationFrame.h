#pragma once
#include "GameSprite.h"
/*
	Assign a time to live to the sprite. Boom. We got sprite animation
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

