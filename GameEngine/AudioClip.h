#pragma once
#include <xaudio2.h>
#include <vector>

//
// Owns decoded PCM data for one WAV file. Cached and shared by CAudioManager,
// the audio equivalent of CTexture: loaded once, reused by every voice that plays it.
//
class CAudioClip
{
private:
	WAVEFORMATEX format;
	std::vector<BYTE> data;   // raw PCM samples

public:
	CAudioClip(const WAVEFORMATEX& fmt, std::vector<BYTE>&& pcm)
		: format(fmt), data(std::move(pcm))
	{
	}

	CAudioClip(const CAudioClip&) = delete;
	CAudioClip& operator=(const CAudioClip&) = delete;

	const WAVEFORMATEX& GetFormat() const { return format; }
	const BYTE* GetData() const { return data.data(); }
	UINT32 GetSize() const { return (UINT32)data.size(); }
};

typedef CAudioClip* LPAUDIOCLIP;