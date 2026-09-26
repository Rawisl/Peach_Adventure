#include "pch.h"
#include "AudioManager.h"
#include "Debug.h"
#include <cstdlib>
#include <algorithm>

CAudioManager* CAudioManager::__instance = NULL;

CAudioManager::CAudioManager()
	: xaudio(NULL), masterVoice(NULL), submixMusic(NULL), submixSFX(NULL), submixUI(NULL)
{
}

CAudioManager* CAudioManager::GetInstance()
{
	if (__instance == NULL) __instance = new CAudioManager();
	return __instance;
}

CAudioManager::~CAudioManager()
{
	Clear();
}

bool CAudioManager::Init()
{
	HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);

	if (FAILED(hr) && hr != RPC_E_CHANGED_MODE)
	{
		DebugOut(L"[ERROR] CoInitializeEx failed for audio\n");
		return false;
	}

	hr = XAudio2Create(&xaudio, 0, XAUDIO2_DEFAULT_PROCESSOR);
	if (FAILED(hr))
	{
		DebugOut(L"[ERROR] XAudio2Create failed\n");
		return false;
	}

	hr = xaudio->CreateMasteringVoice(&masterVoice);
	if (FAILED(hr))
	{
		DebugOut(L"[ERROR] CreateMasteringVoice failed\n");
		return false;
	}

	// one submix per category so each has its own independent volume control
	hr = xaudio->CreateSubmixVoice(&submixMusic, 1, 44100, 0, 0, NULL, NULL);
	if (FAILED(hr)) { DebugOut(L"[ERROR] CreateSubmixVoice (Music) failed\n"); return false; }

	hr = xaudio->CreateSubmixVoice(&submixSFX, 1, 44100, 0, 0, NULL, NULL);
	if (FAILED(hr)) { DebugOut(L"[ERROR] CreateSubmixVoice (SFX) failed\n"); return false; }

	hr = xaudio->CreateSubmixVoice(&submixUI, 1, 44100, 0, 0, NULL, NULL);
	if (FAILED(hr)) { DebugOut(L"[ERROR] CreateSubmixVoice (UI) failed\n"); return false; }

	activeSfx.reserve(SFX_POOL_SIZE);

	DebugOut(L"[INFO] Audio system initialized successfully\n");
	return true;
}

IXAudio2SubmixVoice* CAudioManager::SubmixFor(AudioCategory category)
{
	switch (category)
	{
	case AudioCategory::MUSIC: return submixMusic;
	case AudioCategory::UI:    return submixUI;
	case AudioCategory::SFX:
	default:                  return submixSFX;
	}
}

// WAV loading: path in debug, embedded resource in release,
namespace
{
	// Reads a RIFF/WAVE buffer already in memory and extracts fmt + data chunks.
	// Only PCM (uncompressed) WAV is supported.
	bool ParseWaveMemory(const BYTE* bytes, DWORD size, WAVEFORMATEX& outFormat, std::vector<BYTE>& outData)
	{
		if (size < 12 || memcmp(bytes, "RIFF", 4) != 0 || memcmp(bytes + 8, "WAVE", 4) != 0)
		{
			DebugOut(L"[ERROR] Not a valid RIFF/WAVE buffer\n");
			return false;
		}

		bool haveFmt = false;
		bool haveData = false;
		DWORD pos = 12;

		while (pos + 8 <= size)
		{
			char chunkId[5] = { 0 };
			memcpy(chunkId, bytes + pos, 4);
			DWORD chunkSize;
			memcpy(&chunkSize, bytes + pos + 4, 4);
			DWORD chunkDataOffset = pos + 8;

			if (chunkDataOffset + chunkSize > size)
			{
				DebugOut(L"[ERROR] WAV chunk '%hs' overruns buffer\n", chunkId);
				return false;
			}

			if (memcmp(chunkId, "fmt ", 4) == 0)
			{
				if (chunkSize < sizeof(PCMWAVEFORMAT))
				{
					DebugOut(L"[ERROR] WAV fmt chunk too small\n");
					return false;
				}
				ZeroMemory(&outFormat, sizeof(outFormat));
				memcpy(&outFormat, bytes + chunkDataOffset, std::min(chunkSize, (DWORD)sizeof(WAVEFORMATEX)));
				outFormat.cbSize = 0;   // ignore extensible format tail, plain PCM only
				haveFmt = true;
			}
			else if (memcmp(chunkId, "data", 4) == 0)
			{
				outData.assign(bytes + chunkDataOffset, bytes + chunkDataOffset + chunkSize);
				haveData = true;
			}

			// chunks are word-aligned
			pos = chunkDataOffset + chunkSize + (chunkSize & 1);
		}

		if (!haveFmt || !haveData)
		{
			DebugOut(L"[ERROR] WAV missing fmt or data chunk\n");
			return false;
		}

		if (outFormat.wFormatTag != WAVE_FORMAT_PCM)
		{
			DebugOut(L"[ERROR] Only PCM WAV is supported (got format tag %d)\n", outFormat.wFormatTag);
			return false;
		}

		return true;
	}
}

CAudioClip* CAudioManager::LoadWaveFile(LPCWSTR filePath, int resourceId)
{
	WAVEFORMATEX format;
	std::vector<BYTE> pcm;
	bool parsed = false;

#ifdef _DEBUG
	if (filePath != NULL)
	{
		HANDLE hFile = CreateFile(filePath, GENERIC_READ, FILE_SHARE_READ, NULL,
			OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile != INVALID_HANDLE_VALUE)
		{
			DWORD fileSize = GetFileSize(hFile, NULL);
			std::vector<BYTE> buffer(fileSize);
			DWORD bytesRead = 0;
			if (ReadFile(hFile, buffer.data(), fileSize, &bytesRead, NULL) && bytesRead == fileSize)
			{
				parsed = ParseWaveMemory(buffer.data(), fileSize, format, pcm);
			}
			CloseHandle(hFile);
		}
		else
		{
			DebugOut(L"[WARNING] Failed to open wave file: %s. Falling back to Resource ID.\n", filePath);
		}
	}
#endif

	if (!parsed)
	{
		HRSRC hResInfo = FindResource(GetModuleHandle(NULL), MAKEINTRESOURCE(resourceId), L"WAVE");
		if (!hResInfo)
		{
			DebugOut(L"[ERROR] FindResource (WAVE) failed! ID: %d\n", resourceId);
			return NULL;
		}

		HGLOBAL hResData = LoadResource(GetModuleHandle(NULL), hResInfo);
		const BYTE* pData = (const BYTE*)LockResource(hResData);
		DWORD size = SizeofResource(GetModuleHandle(NULL), hResInfo);

		if (pData == NULL || !ParseWaveMemory(pData, size, format, pcm))
		{
			DebugOut(L"[ERROR] Failed to parse wave from resource ID %d\n", resourceId);
			return NULL;
		}
	}

	DebugOut(L"[INFO] Wave loaded successfully!\n");
	return new CAudioClip(format, std::move(pcm));
}

// Clip and bank cache
void CAudioManager::AddClip(const std::string& id, LPCWSTR filePath, int resourceId, bool global)
{
	auto& cache = global ? globalClips : sceneClips;

	if (cache.find(id) != cache.end())
	{
		DebugOut(L"[ERROR] Audio clip id already used, please change id!\n");
		return;
	}

	CAudioClip* clip = LoadWaveFile(filePath, resourceId);
	if (clip != NULL)
	{
		cache[id] = std::unique_ptr<CAudioClip>(clip);
	}
}

CAudioClip* CAudioManager::FindClip(const std::string& id)
{
	auto it = sceneClips.find(id);
	if (it != sceneClips.end()) return it->second.get();

	auto it2 = globalClips.find(id);
	if (it2 != globalClips.end()) return it2->second.get();

	DebugOut(L"[ERROR] Audio clip id not found: %hs\n", id.c_str());
	return NULL;
}

void CAudioManager::CreateBank(const std::string& bankId)
{
	if (banks.find(bankId) != banks.end())
	{
		DebugOut(L"[ERROR] Audio bank id already used, please change id!\n");
		return;
	}
	banks[bankId] = std::vector<std::string>();
}

void CAudioManager::AddClipToBank(const std::string& bankId, const std::string& clipId)
{
	auto it = banks.find(bankId);
	if (it == banks.end())
	{
		DebugOut(L"[ERROR] Audio bank not found: %hs\n", bankId.c_str());
		return;
	}
	it->second.push_back(clipId);
}

// SFX
IXAudio2SourceVoice* CAudioManager::CreateVoiceForClip(CAudioClip* clip, AudioCategory category, bool loop)
{
	IXAudio2SourceVoice* voice = NULL;
	HRESULT hr = xaudio->CreateSourceVoice(&voice, &clip->GetFormat(), 0,
		XAUDIO2_DEFAULT_FREQ_RATIO, NULL, NULL, NULL);
	if (FAILED(hr))
	{
		DebugOut(L"[ERROR] CreateSourceVoice failed\n");
		return NULL;
	}

	// route this voice's output straight into its category's submix
	XAUDIO2_SEND_DESCRIPTOR sendDesc = { 0, SubmixFor(category) };
	XAUDIO2_VOICE_SENDS sends = { 1, &sendDesc };
	voice->SetOutputVoices(&sends);

	XAUDIO2_BUFFER buffer = { 0 };
	buffer.AudioBytes = clip->GetSize();
	buffer.pAudioData = clip->GetData();
	buffer.Flags = XAUDIO2_END_OF_STREAM;
	buffer.LoopCount = loop ? XAUDIO2_LOOP_INFINITE : 0;

	hr = voice->SubmitSourceBuffer(&buffer);
	if (FAILED(hr))
	{
		DebugOut(L"[ERROR] SubmitSourceBuffer failed\n");
		voice->DestroyVoice();
		return NULL;
	}

	return voice;
}

void CAudioManager::PlaySFX(const std::string& clipId, float volume, AudioCategory category)
{
	CAudioClip* clip = FindClip(clipId);
	if (clip == NULL) return;

	if ((int)activeSfx.size() >= SFX_POOL_SIZE)
	{
		// steal the oldest voice rather than drop the new sound silently
		activeSfx.front().voice->Stop(0);
		activeSfx.front().voice->DestroyVoice();
		activeSfx.erase(activeSfx.begin());
	}

	IXAudio2SourceVoice* voice = CreateVoiceForClip(clip, category, false);
	if (voice == NULL) return;

	voice->SetVolume(std::max(0.0f, std::min(1.0f, volume)));
	voice->Start(0);

	activeSfx.push_back({ voice });
}

void CAudioManager::PlayBank(const std::string& bankId, float volume, AudioCategory category)
{
	auto it = banks.find(bankId);
	if (it == banks.end() || it->second.empty())
	{
		DebugOut(L"[ERROR] Audio bank empty or not found: %hs\n", bankId.c_str());
		return;
	}

	int index = rand() % (int)it->second.size();
	PlaySFX(it->second[index], volume, category);
}

// Music
void CAudioManager::DestroyMusicVoice(MusicVoice& mv)
{
	if (mv.voice != NULL)
	{
		mv.voice->Stop(0);
		mv.voice->DestroyVoice();
		mv.voice = NULL;
	}
	mv.active = false;
}

void CAudioManager::PlayMusic(const std::string& clipId, bool loop, float volume, DWORD fadeInMs)
{
	CAudioClip* clip = FindClip(clipId);
	if (clip == NULL) return;

	// replace whatever is currently playing outright (no crossfade)
	DestroyMusicVoice(music);
	DestroyMusicVoice(musicNext);

	music.voice = CreateVoiceForClip(clip, AudioCategory::MUSIC, loop);
	if (music.voice == NULL) return;

	music.baseVolume = std::max(0.0f, std::min(1.0f, volume));
	music.active = true;
	music.stopWhenFadedOut = false;

	if (fadeInMs > 0)
	{
		music.currentGain = 0.0f;
		music.fadeFromGain = 0.0f;
		music.fadeToGain = 1.0f;
		music.fadeDurationMs = (float)fadeInMs;
		music.fadeElapsedMs = 0.0f;
	}
	else
	{
		music.currentGain = 1.0f;
		music.fadeDurationMs = 0.0f;
	}

	music.voice->SetVolume(music.baseVolume * music.currentGain);
	music.voice->Start(0);
}

void CAudioManager::StopMusic(DWORD fadeOutMs)
{
	if (!music.active) return;

	if (fadeOutMs == 0)
	{
		DestroyMusicVoice(music);
		return;
	}

	music.fadeFromGain = music.currentGain;
	music.fadeToGain = 0.0f;
	music.fadeDurationMs = (float)fadeOutMs;
	music.fadeElapsedMs = 0.0f;
	music.stopWhenFadedOut = true;
}

void CAudioManager::CrossfadeMusic(const std::string& clipId, DWORD durationMs, bool loop, float volume)
{
	CAudioClip* clip = FindClip(clipId);
	if (clip == NULL) return;

	// whatever was mid-crossfade already is dropped, the new target takes over
	DestroyMusicVoice(musicNext);

	musicNext.voice = CreateVoiceForClip(clip, AudioCategory::MUSIC, loop);
	if (musicNext.voice == NULL) return;

	musicNext.baseVolume = std::max(0.0f, std::min(1.0f, volume));
	musicNext.active = true;
	musicNext.stopWhenFadedOut = false;
	musicNext.currentGain = 0.0f;
	musicNext.fadeFromGain = 0.0f;
	musicNext.fadeToGain = 1.0f;
	musicNext.fadeDurationMs = (float)durationMs;
	musicNext.fadeElapsedMs = 0.0f;
	musicNext.voice->SetVolume(0.0f);
	musicNext.voice->Start(0);

	if (music.active)
	{
		music.fadeFromGain = music.currentGain;
		music.fadeToGain = 0.0f;
		music.fadeDurationMs = (float)durationMs;
		music.fadeElapsedMs = 0.0f;
		music.stopWhenFadedOut = true;
	}
}

void CAudioManager::UpdateMusicVoice(MusicVoice& mv, DWORD dt)
{
	if (!mv.active || mv.voice == NULL) return;

	if (mv.fadeDurationMs > 0.0f && mv.fadeElapsedMs < mv.fadeDurationMs)
	{
		mv.fadeElapsedMs += (float)dt;
		float t = std::min(1.0f, mv.fadeElapsedMs / mv.fadeDurationMs);
		mv.currentGain = mv.fadeFromGain + (mv.fadeToGain - mv.fadeFromGain) * t;
		mv.voice->SetVolume(mv.baseVolume * mv.currentGain);

		if (t >= 1.0f && mv.stopWhenFadedOut)
		{
			DestroyMusicVoice(mv);
		}
	}
}

void CAudioManager::SetCategoryVolume(AudioCategory category, float volume)
{
	volume = std::max(0.0f, std::min(1.0f, volume));
	IXAudio2SubmixVoice* v = SubmixFor(category);
	if (v != NULL) v->SetVolume(volume);
}

void CAudioManager::Update(DWORD dt)
{
	// reap SFX voices that finished playing
	for (size_t i = 0; i < activeSfx.size(); )
	{
		XAUDIO2_VOICE_STATE state;
		activeSfx[i].voice->GetState(&state);
		if (state.BuffersQueued == 0)
		{
			activeSfx[i].voice->DestroyVoice();
			activeSfx.erase(activeSfx.begin() + i);
		}
		else
		{
			i++;
		}
	}

	UpdateMusicVoice(music, dt);
	UpdateMusicVoice(musicNext, dt);

	// crossfade finished: musicNext becomes the current track
	if (!music.active && musicNext.active && musicNext.fadeElapsedMs >= musicNext.fadeDurationMs)
	{
		music = musicNext;
		musicNext = MusicVoice();
	}
}

// Stops all SFX and music, including playback of global clips, and frees scene clips.
// Removes bank entries whose ids exist only in the scene cache; keeps the banks
// themselves, global clips, and the audio engine available for further playback.
void CAudioManager::ClearSceneAudio()
{
	for (auto& kv : activeSfx) kv.voice->DestroyVoice();
	activeSfx.clear();

	// music/musicNext may be reading a clip that lives in sceneClips (level-specific
	// background track). Stop them BEFORE the clip data is freed below, or the audio
	// thread reads freed memory on its next buffer callback.
	DestroyMusicVoice(music);
	DestroyMusicVoice(musicNext);

	for (auto& kv : banks)
	{
		auto& list = kv.second;
		list.erase(std::remove_if(list.begin(), list.end(), [this](const std::string& id)
			{
				return sceneClips.find(id) != sceneClips.end() && globalClips.find(id) == globalClips.end();
			}), list.end());
	}

	sceneClips.clear();
}

// Shuts down audio playback and releases all voices, banks, clips, and the audio engine.
// Also calls CoUninitialize on the calling thread. Init() is needed before playing again.
void CAudioManager::Clear()
{
	if (xaudio)
	{
		// stop the audio thread from processing any voice before destroying voices
		xaudio->StopEngine();
	}
	for (auto& kv : activeSfx) kv.voice->DestroyVoice();
	activeSfx.clear();

	DestroyMusicVoice(music);
	DestroyMusicVoice(musicNext);

	banks.clear();
	sceneClips.clear();
	globalClips.clear();

	if (submixMusic) { submixMusic->DestroyVoice(); submixMusic = NULL; }
	if (submixSFX) { submixSFX->DestroyVoice(); submixSFX = NULL; }
	if (submixUI) { submixUI->DestroyVoice(); submixUI = NULL; }
	if (masterVoice) { masterVoice->DestroyVoice(); masterVoice = NULL; }
	if (xaudio) { xaudio->Release(); xaudio = NULL; }

	CoUninitialize();
}
void CAudioManager::AddClipsToBank(const std::string& bankId, std::initializer_list<std::string> clipIds)
{
	if (banks.find(bankId) == banks.end())
	{
		CreateBank(bankId);
	}
	for (const auto& id : clipIds)
	{
		AddClipToBank(bankId, id);
	}
}

void CAudioManager::LoadNumberedBank(const std::string& bankId, const std::wstring& folder,
	const std::string& prefix, int count, int resourceIdStart, bool global)
{
	CreateBank(bankId);

	for (int i = 1; i <= count; i++)
	{
		std::string clipId = prefix + std::to_string(i);
		std::wstring path = folder + std::wstring(prefix.begin(), prefix.end()) +
			std::to_wstring(i) + L".wav";

		AddClip(clipId, path.c_str(), resourceIdStart + (i - 1), global);
		AddClipToBank(bankId, clipId);
	}
}