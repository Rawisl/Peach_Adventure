#pragma once
#include <Windows.h>
#include <vector>
#include "GameSprites.h"
#include "AnimationFrame.h"

/*
	Animation = shared, read-only DATA: an ordered list of frames and how long each lasts.
	It holds no playback state, so any number of objects can use the same one (see CAnimationPlayer).
*/
class CAnimation
{
private:
	int defaultTime;
	std::vector<LPANIMATION_FRAME> frames; //an animation has many frames
public:
	CAnimation(int defaultTime) { this->defaultTime = defaultTime; }
	~CAnimation();

	CAnimation(const CAnimation&) = delete;
	CAnimation& operator=(const CAnimation&) = delete;

	//time = 0 means "use defaultTime"
	void Add(int spriteId, DWORD time = 0);

	int GetFrameCount() const { return (int)frames.size(); }
	DWORD GetFrameTime(int index) const { return frames[index]->GetTime(); }
	LPSPRITE GetFrameSprite(int index) const { return frames[index]->GetSprite(); }
};
typedef CAnimation* LPANIMATION;

/*
	Playback state of ONE object: which animation it is showing and where in it.
	Advanced by Update(dt), i.e. by game time, so it follows the fixed timestep (and a future pause).
	Render only draws: calling it twice in a frame does not advance the animation.
*/
class CAnimationPlayer
{
private:
	LPANIMATION current;
	int frame;
	DWORD elapsed;	//ms spent on the current frame
public:
	CAnimationPlayer() : current(NULL), frame(0), elapsed(0) {}

	//Switching to a different animation starts it from frame 0. Asking for the one already playing keeps
	//it going, unless restart is true.
	void Play(LPANIMATION ani, bool restart = false);

	void Update(DWORD dt);
	void Render(float x, float y, float cx, float cy, int nx);
};
