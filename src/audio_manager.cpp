#include "audio_manager.h"
#include "common_rtl.h"
#include "variables.h"
#include "io.h"

namespace {
    IAudioBackend* g_audio_backend = nullptr;
}

void AudioManager::SetBackend(IAudioBackend* backend) {
    g_audio_backend = backend;
}

IAudioBackend* AudioManager::GetBackend() {
    return g_audio_backend;
}

void AudioManager::PlaySfx1(uint8 id) {
    if (g_audio_backend && g_audio_backend->PlaySfx(1, id))
        return;
    io.sound_ch1() = id;
}

void AudioManager::PlaySfx2(uint8 id) {
    if (g_audio_backend && g_audio_backend->PlaySfx(2, id))
        return;
    io.sound_ch2() = id;
}

void AudioManager::PlaySfx3(uint8 id) {
    if (g_audio_backend && g_audio_backend->PlaySfx(3, id))
        return;
    io.sound_ch3() = id;
}

void AudioManager::PlayMusic(uint8 id) {
    if (g_audio_backend && g_audio_backend->PlayMusic(id))
        return;
    io.music_ch1() = id;
}

void AudioManager::StopMusic() {
    PlayMusic(0x80);
}

void AudioManager::SetSfxVolume(uint8 channel, uint8 volume) {
    if (g_audio_backend)
        g_audio_backend->SetSfxVolume(channel, volume);
}

void AudioManager::SetMusicVolume(uint8 volume) {
    if (g_audio_backend)
        g_audio_backend->SetMusicVolume(volume);
}

void AudioManager::PauseMusic() {
    if (g_audio_backend)
        g_audio_backend->PauseMusic();
}

void AudioManager::ResumeMusic() {
    if (g_audio_backend)
        g_audio_backend->ResumeMusic();
}
