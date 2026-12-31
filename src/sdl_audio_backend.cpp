#include "sdl_audio_backend.h"
#include "entity.h"
#include "entity_manager.h"
#include "player.h"
#include <SDL.h>
#include <algorithm>
#include <cctype>
#include <cmath>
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
    named_clips_.clear();
    active_sfx_.clear();
    active_music_ = {};
    sources_.clear();
    one_shots_.clear();
    listener_x_ = 0.0f;
    listener_y_ = 0.0f;
    listener_follow_player_ = false;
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

void SdlAudioBackend::MixIntoBuffer(int16* buffer, int frames, int channels) {
    if (!buffer || frames <= 0 || channels <= 0)
        return;
    if (music_paused_ && !active_music_.clip && active_sfx_.empty() && sources_.empty() && one_shots_.empty())
        return;
    if (!active_music_.clip && active_sfx_.empty() && sources_.empty() && one_shots_.empty())
        return;

    std::lock_guard<std::mutex> lock(mutex_);
    const size_t total_samples = static_cast<size_t>(frames) * static_cast<size_t>(channels);

    // Volumen SFX: usar el volumen del canal 1 como referencia global simple.
    uint8 sfx_vol = sfx_volume_[1];
    uint8 music_vol = music_paused_ ? 0 : music_volume_;

    auto mix_voice = [buffer, total_samples](ActiveVoice& v, uint8 vol) {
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
            int sample = static_cast<int>(s[v.pos++]);
            int vol_factor = static_cast<int>(vol) / 255;
            if (vol_factor < 1) vol_factor = 1;
            sample = (sample * vol_factor) / 255;
            int mixed = static_cast<int>(buffer[i]) + sample;
            buffer[i] = static_cast<int16>(std::clamp(mixed, -32768, 32767));
        }
        return true;
    };

    if (active_music_.clip && music_vol > 0) {
        if (!mix_voice(active_music_, music_vol))
            active_music_ = {};
    }

    for (size_t i = 0; i < active_sfx_.size(); ) {
        if (!mix_voice(active_sfx_[i], sfx_vol))
            active_sfx_.erase(active_sfx_.begin() + static_cast<std::ptrdiff_t>(i));
        else
            ++i;
    }

    // --- Fuentes de audio (Fase 5): mezcla con atenuación por distancia al oyente ---
    float lx = listener_x_;
    float ly = listener_y_;
    if (listener_follow_player_) {
        lx = static_cast<float>(player.xpos());
        ly = static_cast<float>(player.ypos());
    }
    float sfx_vol_f = static_cast<float>(sfx_vol) / 255.0f;

    auto attenuation = [lx, ly](float x, float y) {
        float dist = std::hypotf(x - lx, y - ly);
        return std::clamp(1.0f - dist / 500.0f, 0.0f, 1.0f);
    };

    for (size_t i = 0; i < sources_.size(); ) {
        AudioSource& src = sources_[i];
        if (!src.playing || src.clip_name.empty()) {
            ++i;
            continue;
        }
        // Resolver posición si está adjunta a una entidad dinámica.
        if (src.attached_entity >= 0) {
            if (Entity* e = EntityManager::FindById(src.attached_entity)) {
                src.x = e->x;
                src.y = e->y;
            } else {
                src.attached_entity = -1;
                src.playing = false;
                ++i;
                continue;
            }
        }
        auto nit = named_clips_.find(src.clip_name);
        if (nit == named_clips_.end() || nit->second.samples.empty()) {
            src.playing = false;
            ++i;
            continue;
        }
        const auto& s = nit->second.samples;
        float vol = src.volume * attenuation(src.x, src.y) * sfx_vol_f;
        for (size_t k = 0; k < total_samples; ++k) {
            if (src.pos >= s.size()) {
                if (src.loop)
                    src.pos = 0;
                else {
                    src.playing = false;
                    break;
                }
            }
            int sample = static_cast<int>(s[src.pos++]);
            int mixed = static_cast<int>(buffer[k]) + static_cast<int>(sample * vol);
            buffer[k] = static_cast<int16>(std::clamp(mixed, -32768, 32767));
        }
        ++i;
    }

    // One-shots (efímeros: se eliminan al terminar).
    for (size_t i = 0; i < one_shots_.size(); ) {
        OneShotVoice& v = one_shots_[i];
        if (!v.clip || v.clip->samples.empty()) {
            one_shots_.erase(one_shots_.begin() + static_cast<std::ptrdiff_t>(i));
            continue;
        }
        const auto& s = v.clip->samples;
        float vol = v.volume * attenuation(v.x, v.y) * sfx_vol_f;
        bool still_playing = true;
        for (size_t k = 0; k < total_samples; ++k) {
            if (v.pos >= s.size()) {
                still_playing = false;
                break;
            }
            int sample = static_cast<int>(s[v.pos++]);
            int mixed = static_cast<int>(buffer[k]) + static_cast<int>(sample * vol);
            buffer[k] = static_cast<int16>(std::clamp(mixed, -32768, 32767));
        }
        if (!still_playing)
            one_shots_.erase(one_shots_.begin() + static_cast<std::ptrdiff_t>(i));
        else
            ++i;
    }
}

void SdlAudioBackend::MixActiveIntoBuffer(int16* buffer, int frames, int channels) {
    if (AudioManager::GetBackend() == &Instance()) {
        Instance().MixIntoBuffer(buffer, frames, channels);
    }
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

bool SdlAudioBackend::LoadNamedClip(const std::string& name, const std::string& path) {
    SoundClip clip;
    if (!LoadWavFile(path, clip))
        return false;
    std::lock_guard<std::mutex> lock(mutex_);
    named_clips_[name] = std::move(clip);
    return true;
}

int SdlAudioBackend::CreateSource() {
    std::lock_guard<std::mutex> lock(mutex_);
    AudioSource src;
    src.id = static_cast<int>(sources_.size());
    sources_.push_back(src);
    return src.id;
}

bool SdlAudioBackend::SourceSetClip(int id, const std::string& name) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (id < 0 || id >= static_cast<int>(sources_.size()))
        return false;
    auto nit = named_clips_.find(name);
    if (nit == named_clips_.end())
        return false;
    sources_[id].clip_name = name;
    sources_[id].pos = 0;
    sources_[id].playing = false;
    return true;
}

bool SdlAudioBackend::SourcePlay(int id) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (id < 0 || id >= static_cast<int>(sources_.size()))
        return false;
    AudioSource& src = sources_[id];
    if (src.clip_name.empty())
        return false;
    src.playing = true;
    src.pos = 0;
    return true;
}

bool SdlAudioBackend::SourceStop(int id) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (id < 0 || id >= static_cast<int>(sources_.size()))
        return false;
    sources_[id].playing = false;
    sources_[id].pos = 0;
    return true;
}

bool SdlAudioBackend::SourceSetVolume(int id, float volume) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (id < 0 || id >= static_cast<int>(sources_.size()))
        return false;
    sources_[id].volume = std::clamp(volume, 0.0f, 1.0f);
    return true;
}

bool SdlAudioBackend::SourceSetLoop(int id, bool loop) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (id < 0 || id >= static_cast<int>(sources_.size()))
        return false;
    sources_[id].loop = loop;
    return true;
}

bool SdlAudioBackend::SourceAttach(int id, int entity_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (id < 0 || id >= static_cast<int>(sources_.size()))
        return false;
    sources_[id].attached_entity = entity_id;
    return true;
}

bool SdlAudioBackend::SourceSetPosition(int id, float x, float y) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (id < 0 || id >= static_cast<int>(sources_.size()))
        return false;
    sources_[id].x = x;
    sources_[id].y = y;
    return true;
}

bool SdlAudioBackend::SourcePlayOneShot(int id, const std::string& name) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (id < 0 || id >= static_cast<int>(sources_.size()))
        return false;
    const AudioSource& src = sources_[id];
    auto nit = named_clips_.find(name);
    if (nit == named_clips_.end() || nit->second.samples.empty())
        return false;
    OneShotVoice v;
    v.clip = &nit->second;
    v.volume = src.volume;
    v.x = src.x;
    v.y = src.y;
    one_shots_.push_back(v);
    return true;
}

void SdlAudioBackend::ListenerSet(float x, float y) {
    std::lock_guard<std::mutex> lock(mutex_);
    listener_x_ = x;
    listener_y_ = y;
}

void SdlAudioBackend::ListenerFollowPlayer(bool follow) {
    std::lock_guard<std::mutex> lock(mutex_);
    listener_follow_player_ = follow;
}

void SdlAudioBackend::ListenerGet(float& x, float& y) {
    std::lock_guard<std::mutex> lock(mutex_);
    x = listener_x_;
    y = listener_y_;
}
