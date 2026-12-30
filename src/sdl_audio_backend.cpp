#include "sdl_audio_backend.h"
#include <SDL.h>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>

namespace fs = std::filesystem;

SdlAudioBackend& SdlAudioBackend::Instance() {
    static SdlAudioBackend instance;
    return instance;
}

void SdlAudioBackend::Initialize(int target_freq, int target_channels, bool auto_scan_mods) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        target_freq_ = target_freq > 0 ? target_freq : 44100;
        target_channels_ = (target_channels == 1 || target_channels == 2) ? target_channels : 2;
        sfx_clips_.clear();
        music_clips_.clear();
        active_sfx_.clear();
        active_music_ = {};
    }
    if (auto_scan_mods) {
        size_t loaded = LoadOverridesFromModsDir("mods");
        if (loaded > 0) {
            printf("[SdlAudioBackend] Loaded %zu custom WAV override(s) from mods/\n", loaded);
        }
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

namespace {
    bool ParseLeadingHexId(const std::string& stem, unsigned& out_id) {
        if (stem.empty())
            return false;
        size_t i = 0;
        if (stem.size() >= 2 && stem[0] == '0' && (stem[1] == 'x' || stem[1] == 'X'))
            i = 2;
        size_t start = i;
        while (i < stem.size() && ((stem[i] >= '0' && stem[i] <= '9') ||
                                   (stem[i] >= 'a' && stem[i] <= 'f') ||
                                   (stem[i] >= 'A' && stem[i] <= 'F'))) {
            ++i;
            if (i - start >= 2)
                break;
        }
        if (i == start)
            return false;
        if (i < stem.size() && stem[i] != '_' && stem[i] != '-' && stem[i] != ' ')
            return false;
        unsigned val = 0;
        if (std::sscanf(stem.c_str() + start, "%2x", &val) != 1 || val > 0xFF)
            return false;
        out_id = val;
        return true;
    }

    bool IsWavExtension(const fs::path& p) {
        std::string ext = p.extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        return ext == ".wav";
    }
}

size_t SdlAudioBackend::LoadOverridesFromAudioDir(const std::string& audio_dir) {
    std::error_code ec;
    if (!fs::exists(audio_dir, ec) || !fs::is_directory(audio_dir, ec))
        return 0;

    size_t loaded = 0;
    // 1. Flat layout directly inside audio/
    for (const auto& entry : fs::directory_iterator(audio_dir, ec)) {
        if (!entry.is_regular_file(ec))
            continue;
        fs::path p = entry.path();
        if (!IsWavExtension(p))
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

    // 2. Organized subfolders: sfx_ch1/, sfx_ch2/, sfx_ch3/, music/
    auto load_sfx_subdir = [this, &audio_dir, &loaded, &ec](const char* sub, uint8 ch) {
        fs::path dir = fs::path(audio_dir) / sub;
        if (!fs::exists(dir, ec) || !fs::is_directory(dir, ec))
            return;
        std::vector<fs::path> files;
        for (const auto& entry : fs::directory_iterator(dir, ec)) {
            if (entry.is_regular_file(ec) && IsWavExtension(entry.path()))
                files.push_back(entry.path());
        }
        std::sort(files.begin(), files.end());
        for (const auto& p : files) {
            std::string stem = p.stem().string();
            unsigned parsed_ch = 0, id = 0;
            bool ok = false;
            if (std::sscanf(stem.c_str(), "sfx_ch%u_%x", &parsed_ch, &id) == 2 && id <= 0xFF) {
                ok = true;
            } else if (ParseLeadingHexId(stem, id)) {
                ok = true;
            }
            if (ok && LoadSfxWav(ch, static_cast<uint8>(id), p.string()))
                ++loaded;
        }
    };

    load_sfx_subdir("sfx_ch1", 1);
    load_sfx_subdir("sfx_ch2", 2);
    load_sfx_subdir("sfx_ch3", 3);

    fs::path music_dir = fs::path(audio_dir) / "music";
    if (fs::exists(music_dir, ec) && fs::is_directory(music_dir, ec)) {
        std::vector<fs::path> files;
        for (const auto& entry : fs::directory_iterator(music_dir, ec)) {
            if (entry.is_regular_file(ec) && IsWavExtension(entry.path()))
                files.push_back(entry.path());
        }
        std::sort(files.begin(), files.end());
        for (const auto& p : files) {
            std::string stem = p.stem().string();
            unsigned id = 0;
            bool ok = false;
            if (std::sscanf(stem.c_str(), "music_%x", &id) == 1 && id <= 0xFF) {
                ok = true;
            } else if (ParseLeadingHexId(stem, id)) {
                ok = true;
            }
            if (ok && LoadMusicWav(static_cast<uint8>(id), p.string()))
                ++loaded;
        }
    }

    return loaded;
}

size_t SdlAudioBackend::LoadOverridesFromModsDir(const std::string& mods_root) {
    std::error_code ec;
    if (!fs::exists(mods_root, ec) || !fs::is_directory(mods_root, ec))
        return 0;

    size_t loaded = LoadOverridesFromAudioDir((fs::path(mods_root) / "audio").string());
    for (const auto& entry : fs::directory_iterator(mods_root, ec)) {
        if (!entry.is_directory(ec))
            continue;
        loaded += LoadOverridesFromAudioDir((entry.path() / "audio").string());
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

void SdlAudioBackend::SetSfxVolume(uint8 channel, uint8 volume) {
    if (channel >= 1 && channel <= 3)
        sfx_volume_[channel] = volume;
}

void SdlAudioBackend::SetMusicVolume(uint8 volume) {
    music_volume_ = volume;
}

void SdlAudioBackend::PauseMusic() {
    music_paused_ = true;
}

void SdlAudioBackend::ResumeMusic() {
    music_paused_ = false;
}

void SdlAudioBackend::MixIntoBuffer(int16* buffer, int frames, int channels) {
    if (!buffer || frames <= 0 || channels <= 0)
        return;
    if (!active_music_.clip && active_sfx_.empty())
        return;

    std::lock_guard<std::mutex> lock(mutex_);
    const size_t total_samples = static_cast<size_t>(frames) * static_cast<size_t>(channels);

    auto mix_voice = [buffer, total_samples](ActiveVoice& v, uint8 volume) {
        if (!v.clip || v.clip->samples.empty())
            return false;
        const auto& s = v.clip->samples;
        // Aplicar volumen (0..255) como factor 0.0..1.0
        const int vol_factor = static_cast<int>(volume);
        for (size_t i = 0; i < total_samples; ++i) {
            if (v.pos >= s.size()) {
                if (v.loop)
                    v.pos = 0;
                else
                    return false;
            }
            int sample = static_cast<int>(s[v.pos++]) * vol_factor / 255;
            int mixed = static_cast<int>(buffer[i]) + sample;
            buffer[i] = static_cast<int16>(std::clamp(mixed, -32768, 32767));
        }
        return true;
    };

    if (active_music_.clip && !music_paused_) {
        if (!mix_voice(active_music_, music_volume_))
            active_music_ = {};
    }

    for (size_t i = 0; i < active_sfx_.size(); ) {
        // SFX usan volumen por defecto (255 = máximo) hasta que ActiveVoice lleve el canal.
        if (!mix_voice(active_sfx_[i], 255))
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
