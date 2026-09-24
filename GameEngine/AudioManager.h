#pragma once
#include <Windows.h>
#include <xaudio2.h>
#include <unordered_map>
#include <vector>
#include <string>
#include <memory>
#include <initializer_list>

#include "AudioClip.h"

enum class AudioCategory { MUSIC, SFX, UI };

//
// Singleton audio system built on XAudio2. 2D only, WAV only, everything decoded
// into RAM on load (tracks are short/loopable, see design notes).
//
// Clip cache is split into two scopes:
//   - global : loaded once at CGame::Init, lives for the whole game (menu SFX, UI clicks)
//   - scene  : loaded by a level's Load(), cleared by its Unload() (level-specific SFX)
// A bank is just a named list of clip ids (resolved against either cache) that
// PlayBank() picks one from at random, e.g. footstep variations.
//
class CAudioManager
{
private:
	static CAudioManager* __instance;

	IXAudio2* xaudio;
	IXAudio2MasteringVoice* masterVoice;
	IXAudio2SubmixVoice* submixMusic;
	IXAudio2SubmixVoice* submixSFX;
	IXAudio2SubmixVoice* submixUI;

	std::unordered_map<std::string, std::unique_ptr<CAudioClip>> globalClips;
	std::unordered_map<std::string, std::unique_ptr<CAudioClip>> sceneClips;
	std::unordered_map<std::string, std::vector<std::string>> banks;

	// SFX voices: created on demand, capped at SFX_POOL_SIZE concurrent voices.
	// Clips can have different formats (mono/stereo, sample rate), so voices are
	// not pre-allocated/reused like a classic fixed-format pool; they are created
	// per play and destroyed once finished, with a hard cap on how many can be
	// alive at once so a sound storm cannot spawn unbounded voices.
	struct SfxVoice
	{
		IXAudio2SourceVoice* voice;
	};
	static const int SFX_POOL_SIZE = 32;
	std::vector<SfxVoice> activeSfx;   // size <= SFX_POOL_SIZE

	// Music: one active track, plus an optional second one used only while
	// crossfading. Both have independent fade state and target volume.
	struct MusicVoice
	{
		IXAudio2SourceVoice* voice;
		float baseVolume;      // volume requested by the caller (0..1), fade multiplies this
		float currentGain;     // gain applied right now
		float fadeFromGain;
		float fadeToGain;
		float fadeDurationMs;
		float fadeElapsedMs;
		bool active;
		bool stopWhenFadedOut; // true when fading out to silence, then should be destroyed

		MusicVoice() : voice(NULL), baseVolume(1.0f), currentGain(0.0f), fadeFromGain(0.0f),
			fadeToGain(0.0f), fadeDurationMs(0.0f), fadeElapsedMs(0.0f), active(false),
			stopWhenFadedOut(false) {
		}
	};
	MusicVoice music;
	MusicVoice musicNext;   // becomes "music" once a crossfade completes

	CAudioManager();

	IXAudio2SubmixVoice* SubmixFor(AudioCategory category);
	CAudioClip* FindClip(const std::string& id);   // checks scene cache then global cache
	CAudioClip* LoadWaveFile(LPCWSTR filePath, int resourceId);

	IXAudio2SourceVoice* CreateVoiceForClip(CAudioClip* clip, AudioCategory category, bool loop);
	void UpdateMusicVoice(MusicVoice& mv, DWORD dt);
	void DestroyMusicVoice(MusicVoice& mv);

public:
	static CAudioManager* GetInstance();
	~CAudioManager();

	CAudioManager(const CAudioManager&) = delete;
	CAudioManager& operator=(const CAudioManager&) = delete;

	bool Init();

	// global = true loads into the cache that lives for the whole game.
	// global = false loads into the per-scene cache (see ClearSceneAudio).
	void AddClip(const std::string& id, LPCWSTR filePath, int resourceId, bool global = false);

	void CreateBank(const std::string& bankId);
	void AddClipToBank(const std::string& bankId, const std::string& clipId);
	//add every clip id in one call
	void AddClipsToBank(const std::string& bankId, std::initializer_list<std::string> clipIds);

	//load clip{prefix}1..count with resource ids resourceIdStart..resourceIdStart+count-1,
	// add them all to bankId, and create the bank if it doesn't exist yet.
	void LoadNumberedBank(const std::string& bankId, const std::wstring& folder, const std::string& prefix,
		int count, int resourceIdStart, bool global = false);

	// fire-and-forget: caller never gets a handle back, voice cleans itself up
	void PlaySFX(const std::string& clipId, float volume = 1.0f, AudioCategory category = AudioCategory::SFX);
	void PlayBank(const std::string& bankId, float volume = 1.0f, AudioCategory category = AudioCategory::SFX);

	void PlayMusic(const std::string& clipId, bool loop = true, float volume = 1.0f, DWORD fadeInMs = 0);
	void StopMusic(DWORD fadeOutMs = 0);
	void CrossfadeMusic(const std::string& clipId, DWORD durationMs, bool loop = true, float volume = 1.0f);

	void SetCategoryVolume(AudioCategory category, float volume);   // 0.0f .. 1.0f

	void ClearSceneAudio();
	void Clear();

	void Update(DWORD dt);    // reap finished SFX voices, advance music fades
};