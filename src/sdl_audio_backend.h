#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <mutex>
#include "audio_manager.h"

// Modern SDL2-based WAV audio backend implementing IAudioBackend.
// Scans "mods/audio/" and "mods/*/audio/" at startup for:
//   - sfx_ch1_<XX>.wav  (2-digit hex ID, e.g. sfx_ch1_02.wav)
//   - sfx_ch2_<XX>.wav  (e.g. sfx_ch2_01.wav)
//   - sfx_ch3_<XX>.wav  (e.g. sfx_ch3_04.wav)
//   - music_<XX>.wav    (looping music override, e.g. music_01.wav)
//
// Any ID without a custom WAV file returns false so the engine automatically
// falls back to the original SPC700 audio with zero breakage.
class SdlAudioBackend : public IAudioBackend {
public:
    struct SoundClip {
        std::vector<int16> samples; // Converted to target AUDIO_S16 / freq / channels
    };

    struct ActiveVoice {
        const SoundClip* clip = nullptr;
        size_t pos = 0; // sample index (not frame index)
        bool loop = false;
    };

    SdlAudioBackend() = default;
    ~SdlAudioBackend() override = default;

    // Initialize target audio format and optionally auto-load WAV overrides from mods/.
    void Initialize(int target_freq, int target_channels, bool auto_scan_mods = true);

    // Load a single WAV file explicitly for an SFX channel (1..3) or music.
    bool LoadSfxWav(uint8 channel, uint8 id, const std::string& path);
    bool LoadMusicWav(uint8 id, const std::string& path);

    // Clear all loaded clips and stop active voices.
    void Clear();

    // Scan a single audio directory for overrides:
    //   - Flat layout: sfx_chX_YY.wav / music_YY.wav
    //   - Organized layout: sfx_ch1/*.wav, sfx_ch2/*.wav, sfx_ch3/*.wav, music/*.wav
    //     (accepts names like "01.wav", "01_jump.wav", or "sfx_ch2_01.wav")
    size_t LoadOverridesFromAudioDir(const std::string& audio_dir);

    // Scan mods/ directories for matching WAV overrides. Returns count loaded.
    size_t LoadOverridesFromModsDir(const std::string& mods_root = "mods");

    // IAudioBackend overrides
    bool PlaySfx(uint8 channel, uint8 id) override;
    bool PlayMusic(uint8 id) override;

    // Volume / playback control
    void SetSfxVolume(uint8 channel, uint8 volume) override;
    void SetMusicVolume(uint8 volume) override;
    void PauseMusic() override;
    void ResumeMusic() override;

    // Mix active custom WAV voices into the interleaved S16 output buffer.
    void MixIntoBuffer(int16* buffer, int frames, int channels);

    // Global helper called from main.cpp's SDL audio callback.
    static SdlAudioBackend& Instance();
    static void MixActiveIntoBuffer(int16* buffer, int frames, int channels);

private:
    static uint32 MakeSfxKey(uint8 channel, uint8 id) {
        return (static_cast<uint32>(channel) << 8) | id;
    }
    bool LoadWavFile(const std::string& path, SoundClip& out_clip) const;

    int target_freq_ = 44100;
    int target_channels_ = 2;
    std::unordered_map<uint32, SoundClip> sfx_clips_;
    std::unordered_map<uint8, SoundClip> music_clips_;
    std::vector<ActiveVoice> active_sfx_;
    ActiveVoice active_music_;
    std::mutex mutex_;

    // Per-channel SFX volume (0..255, 255 = max) and master music volume.
    uint8 sfx_volume_[4] = { 255, 255, 255, 255 }; // index 0 unused
    uint8 music_volume_ = 255;
    bool music_paused_ = false;
};
