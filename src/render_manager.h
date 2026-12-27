#pragma once

#include "types.h"

struct OamEnt;

// Pluggable rendering backend interface.
// Default backend forwards directly to the legacy SNES PPU/OAM buffer so
// visual output stays 100% identical to C while allowing a future modern
// SDL2/OpenGL texture renderer to plug in without changing game physics.
class IRenderBackend {
public:
    virtual ~IRenderBackend() = default;
    virtual void UploadOAM(const uint8* oam_data, uint32 size) = 0;
    virtual void DrawFrame() = 0;
};

struct RenderManager {
    static constexpr uint32 kOamBufferSize = 0x220;

    static void SetBackend(IRenderBackend* backend);
    static IRenderBackend* GetBackend();

    static OamEnt* GetOamBuffer();
    static void UploadOAM();
    static void DrawFrame();
};
