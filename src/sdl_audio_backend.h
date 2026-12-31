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
    void SetSfxVolume(uint8 channel, uint8 volume) override;
    void SetMusicVolume(uint8 volume) override;
    void PauseMusic() override;
    void ResumeMusic() override;

    // -------------------------------------------------------------------------
    // Extensión Fase 5: AudioClip / AudioSource / AudioListener
    // Clips con nombre, fuentes de audio posicionales (con atenuación por
    // distancia al oyente) y reproducción de one-shots solapados.
    // -------------------------------------------------------------------------

    // Carga un WAV con un nombre arbitrario (usado por AudioSource).
    bool LoadNamedClip(const std::string& name, const std::string& path);

    // Crea una fuente de audio y devuelve su id (índice en la tabla interna).
    int CreateSource();

    // Configuración de una fuente. Devuelve false si el id no existe.
    bool SourceSetClip(int id, const std::string& name);
    bool SourcePlay(int id);
    bool SourceStop(int id);
    bool SourceSetVolume(int id, float volume);   // 0.0 .. 1.0
    bool SourceSetLoop(int id, bool loop);
    bool SourceAttach(int id, int entity_id);     // id de entidad dinámica; -1 = mundo/desasociar
    bool SourceSetPosition(int id, float x, float y);
    // Reproduce un one-shot superpuesto (no interrumpe lo que suene en la fuente).
    bool SourcePlayOneShot(int id, const std::string& name);

    // Oyente: posición en el mundo y seguimiento automático al jugador.
    void ListenerSet(float x, float y);
    void ListenerFollowPlayer(bool follow);
    void ListenerGet(float& x, float& y);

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
    uint8 sfx_volume_[4] = { 255, 255, 255, 255 };
    uint8 music_volume_ = 255;
    bool music_paused_ = false;
    std::unordered_map<uint32, SoundClip> sfx_clips_;
    std::unordered_map<uint8, SoundClip> music_clips_;
    std::vector<ActiveVoice> active_sfx_;
    ActiveVoice active_music_;
    std::mutex mutex_;

    // Extensión Fase 5.
    struct AudioSource {
        int id = -1;
        std::string clip_name;
        float volume = 1.0f;     // 0.0 .. 1.0
        bool loop = false;
        bool playing = false;
        size_t pos = 0;
        int attached_entity = -1; // id de entidad dinámica (EntityManager); -1 = mundo
        float x = 0.0f, y = 0.0f; // posición en el mundo (cuando no está adjunta)
    };
    struct OneShotVoice {
        const SoundClip* clip = nullptr;
        size_t pos = 0;
        float volume = 1.0f;
        float x = 0.0f, y = 0.0f;
    };

    std::unordered_map<std::string, SoundClip> named_clips_;
    std::vector<AudioSource> sources_;
    std::vector<OneShotVoice> one_shots_;
    float listener_x_ = 0.0f;
    float listener_y_ = 0.0f;
    bool listener_follow_player_ = false;
};
