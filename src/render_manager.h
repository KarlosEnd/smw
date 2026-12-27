#pragma once

#include <string>
#include "types.h"

struct OamEnt;

// Hybrid draw command for future PNG/HD sprites drawn on top of (or replacing)
// legacy OAM tiles.
struct SpriteDrawCmd {
    std::string texture_id;
    int32 x = 0;
    int32 y = 0;
    int32 layer = 0;
    bool flip_x = false;
    bool flip_y = false;
};

// Pluggable rendering backend interface.
// Default backend forwards directly to the legacy SNES PPU/OAM buffer so
// visual output stays 100% identical to C while allowing a future modern
// SDL2/OpenGL texture renderer to plug in without changing game physics.
class IRenderBackend {
public:
    virtual ~IRenderBackend() = default;
    virtual void UploadOAM(const uint8* oam_data, uint32 size) = 0;
    virtual void DrawFrame() = 0;
    virtual void SubmitSpriteOverlay(const SpriteDrawCmd& /*cmd*/) {}
};

struct RenderManager {
    static constexpr uint32 kOamBufferSize = 0x220;

    static void SetBackend(IRenderBackend* backend);
    static IRenderBackend* GetBackend();

    static OamEnt* GetOamBuffer();
    static void UploadOAM();
    static void DrawFrame();
    static void SubmitSpriteOverlay(const SpriteDrawCmd& cmd);
};
