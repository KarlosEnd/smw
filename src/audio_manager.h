#pragma once

#include "types.h"

// Pluggable modern audio backend interface.
// Return true from PlaySfx/PlayMusic to suppress the legacy SPC700 register write
// (e.g. when substituting a custom WAV/OGG asset from a mod).
class IAudioBackend {
public:
    virtual ~IAudioBackend() = default;
    virtual bool PlaySfx(uint8 channel, uint8 id) = 0;
    virtual bool PlayMusic(uint8 id) = 0;
};

struct AudioManager {
    static void SetBackend(IAudioBackend* backend);
    static IAudioBackend* GetBackend();

    static void PlaySfx1(uint8 id);
    static void PlaySfx2(uint8 id);
    static void PlaySfx3(uint8 id);
    static void PlayMusic(uint8 id);
    static void StopMusic();
};
