#pragma once

#include <string>
#include "types.h"

struct OamEnt;

// Hybrid draw command for PNG/HD sprites drawn on top of legacy OAM tiles.
// Coordinates (x, y) and optional target size (w, h) are in logical screen
// pixels (256x224 by default); FlushOverlays scales them by render_scale.
// If w <= 0 or h <= 0, the texture's native dimensions are used.
struct SpriteDrawCmd {
    std::string texture_id;
    int32 x = 0;
    int32 y = 0;
    int32 w = 0;
    int32 h = 0;
    int32 layer = 0;
    bool flip_x = false;
    bool flip_y = false;
    uint8 opacity = 255;
    // Optional SNES Mode 1 sprite priority tier (0..3) for BG-layer occlusion
    // (e.g. pipes, foreground tiles, status bar). -1 = always on top (HUD/UI).
    int8 ppu_priority = -1;
};

// Pluggable rendering backend interface.
// Default backend forwards directly to the legacy SNES PPU/OAM buffer so
// visual output stays 100% identical to C while allowing a modern PNG/HD
// backend (e.g. HybridRenderBackend) to plug in without changing physics.
class IRenderBackend {
public:
    virtual ~IRenderBackend() = default;
    virtual void UploadOAM(const uint8* oam_data, uint32 size) = 0;
    virtual void DrawFrame() = 0;
    virtual void SubmitSpriteOverlay(const SpriteDrawCmd& /*cmd*/) {}
    virtual void FlushOverlays(uint8* /*dst_pixels*/, int /*dst_pitch*/,
                               int /*dst_w*/, int /*dst_h*/, int /*render_scale*/) {}
};

struct RenderManager {
    static constexpr uint32 kOamBufferSize = 0x220;

    static void SetBackend(IRenderBackend* backend);
    static IRenderBackend* GetBackend();

    static OamEnt* GetOamBuffer();
    static void UploadOAM();
    static void DrawFrame();
    static void SubmitSpriteOverlay(const SpriteDrawCmd& cmd);
    static void FlushOverlays(uint8* dst_pixels, int dst_pitch,
                              int dst_w, int dst_h, int render_scale = 1);
};
