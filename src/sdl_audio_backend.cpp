#include "sdl_audio_backend.h"
#include <SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>

namespace fs = std::filesystem;

SdlAudioBackend& SdlAudioBackend::Instance() {
    static SdlAudioBackend instance;
    return instance;
}

void SdlAudioBackend::Initialize(int target_freq, int target_channels) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        target_freq_ = target_freq > 0 ? target_freq : 44100;
        target_channels_ = (target_channels == 1 || target_channels == 2) ? target_channels : 2;
        sfx_clips_.clear();
        music_clips_.clear();
        active_sfx_.clear();
        active_music_ = {};
    }
    size_t loaded = LoadOverridesFromModsDir("mods");
    if (loaded > 0) {
        printf("[SdlAudioBackend] Loaded %zu custom WAV override(s) from mods/\n", loaded);
    }
    AudioManager::SetBackend(this);
}

void SdlAudioBackend::Clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    sfx_clips_.clear();
    music_clips_.clear();
    active_sfx_.clear();
    active_music_ = {};
}

bool SdlAudioBackend::LoadWavFile(const std::string& path, SoundClip& out_clip) const {
    SDL_AudioSpec spec = {};
    Uint8* wav_buf = nullptr;
    Uint32 wav_len = 0;
    if (!SDL_LoadWAV(path.c_str(), &spec, &wav_buf, &wav_len)) {
        printf("[SdlAudioBackend] Failed to load WAV '%s': %s\n", path.c_str(), SDL_GetError());
        return false;
    }

    SDL_AudioCVT cvt = {};
    int rc = SDL_BuildAudioCVT(
        &cvt,
        spec.format, spec.channels, spec.freq,
        AUDIO_S16, static_cast<Uint8>(target_channels_), target_freq_);
    if (rc < 0) {
        printf("[SdlAudioBackend] Failed to build audio converter for '%s': %s\n", path.c_str(), SDL_GetError());
        SDL_FreeWAV(wav_buf);
        return false;
    }

    if (rc == 0) {
        size_t count = wav_len / sizeof(int16);
        out_clip.samples.resize(count);
        std::memcpy(out_clip.samples.data(), wav_buf, count * sizeof(int16));
    } else {
        cvt.len = static_cast<int>(wav_len);
        std::vector<Uint8> tmp(static_cast<size_t>(cvt.len) * cvt.len_mult);
        std::memcpy(tmp.data(), wav_buf, wav_len);
        cvt.buf = tmp.data();
        if (SDL_ConvertAudio(&cvt) < 0) {
            printf("[SdlAudioBackend] Failed to convert WAV '%s': %s\n", path.c_str(), SDL_GetError());
            SDL_FreeWAV(wav_buf);
            return false;
        }
        size_t count = static_cast<size_t>(cvt.len_cvt) / sizeof(int16);
        out_clip.samples.resize(count);
        std::memcpy(out_clip.samples.data(), cvt.buf, count * sizeof(int16));
    }

    SDL_FreeWAV(wav_buf);
    return !out_clip.samples.empty();
}

bool SdlAudioBackend::LoadSfxWav(uint8 channel, uint8 id, const std::string& path) {
    SoundClip clip;
    if (!LoadWavFile(path, clip))
        return false;
    std::lock_guard<std::mutex> lock(mutex_);
    sfx_clips_[MakeSfxKey(channel, id)] = std::move(clip);
    return true;
}

bool SdlAudioBackend::LoadMusicWav(uint8 id, const std::string& path) {
    SoundClip clip;
    if (!LoadWavFile(path, clip))
        return false;
    std::lock_guard<std::mutex> lock(mutex_);
    music_clips_[id] = std::move(clip);
    return true;
}

size_t SdlAudioBackend::LoadOverridesFromModsDir(const std::string& mods_root) {
    std::error_code ec;
    if (!fs::exists(mods_root, ec) || !fs::is_directory(mods_root, ec))
        return 0;

    std::vector<fs::path> audio_dirs;
    fs::path direct_audio = fs::path(mods_root) / "audio";
    if (fs::exists(direct_audio, ec) && fs::is_directory(direct_audio, ec))
        audio_dirs.push_back(direct_audio);

    for (const auto& entry : fs::directory_iterator(mods_root, ec)) {
        if (!entry.is_directory(ec))
            continue;
        fs::path sub_audio = entry.path() / "audio";
        if (fs::exists(sub_audio, ec) && fs::is_directory(sub_audio, ec))
            audio_dirs.push_back(sub_audio);
    }

    size_t loaded = 0;
    for (const auto& dir : audio_dirs) {
        for (const auto& entry : fs::directory_iterator(dir, ec)) {
            if (!entry.is_regular_file(ec))
                continue;
            fs::path p = entry.path();
            if (p.extension() != ".wav" && p.extension() != ".WAV")
                continue;
            std::string stem = p.stem().string();
            unsigned ch = 0, id = 0;
            if (std::sscanf(stem.c_str(), "sfx_ch%u_%x", &ch, &id) == 2 && ch >= 1 && ch <= 3 && id <= 0xFF) {
                if (LoadSfxWav(static_cast<uint8>(ch), static_cast<uint8>(id), p.string()))
                    ++loaded;
            } else if (std::sscanf(stem.c_str(), "music_%x", &id) == 1 && id <= 0xFF) {
                if (LoadMusicWav(static_cast<uint8>(id), p.string()))
                    ++loaded;
            }
        }
    }
    return loaded;
}

bool SdlAudioBackend::PlaySfx(uint8 channel, uint8 id) {
    if (sfx_clips_.empty())
        return false;
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = sfx_clips_.find(MakeSfxKey(channel, id));
    if (it == sfx_clips_.end())
        return false;
    // Cap concurrent custom SFX voices to avoid runaway mixing.
    if (active_sfx_.size() >= 16)
        active_sfx_.erase(active_sfx_.begin());
    active_sfx_.push_back(ActiveVoice{ &it->second, 0, false });
    return true;
}

bool SdlAudioBackend::PlayMusic(uint8 id) {
    if (music_clips_.empty())
        return false;
    std::lock_guard<std::mutex> lock(mutex_);
    if (id == 0x80 || id == 0xFF) {
        active_music_ = {};
        return false; // Also let SPC stop/fade naturally
    }
    auto it = music_clips_.find(id);
    if (it == music_clips_.end()) {
        // Fallback to SPC music; stop any custom WAV music so tracks don't overlap.
        active_music_ = {};
        return false;
    }
    active_music_ = ActiveVoice{ &it->second, 0, true };
    return true;
}

void SdlAudioBackend::MixIntoBuffer(int16* buffer, int frames, int channels) {
    if (!buffer || frames <= 0 || channels <= 0)
        return;
    if (!active_music_.clip && active_sfx_.empty())
        return;

    std::lock_guard<std::mutex> lock(mutex_);
    const size_t total_samples = static_cast<size_t>(frames) * static_cast<size_t>(channels);

    auto mix_voice = [buffer, total_samples](ActiveVoice& v) {
        if (!v.clip || v.clip->samples.empty())
            return false;
        const auto& s = v.clip->samples;
        for (size_t i = 0; i < total_samples; ++i) {
            if (v.pos >= s.size()) {
                if (v.loop)
                    v.pos = 0;
                else
                    return false;
            }
            int mixed = static_cast<int>(buffer[i]) + static_cast<int>(s[v.pos++]);
            buffer[i] = static_cast<int16>(std::clamp(mixed, -32768, 32767));
        }
        return true;
    };

    if (active_music_.clip) {
        if (!mix_voice(active_music_))
            active_music_ = {};
    }

    for (size_t i = 0; i < active_sfx_.size(); ) {
        if (!mix_voice(active_sfx_[i]))
            active_sfx_.erase(active_sfx_.begin() + static_cast<std::ptrdiff_t>(i));
        else
            ++i;
    }
}

void SdlAudioBackend::MixActiveIntoBuffer(int16* buffer, int frames, int channels) {
    if (AudioManager::GetBackend() == &Instance()) {
        Instance().MixIntoBuffer(buffer, frames, channels);
    }
}
