#pragma once

#include "types.h"
#include <vector>

struct Ppu;

// Single hardware-independent sprite tile draw command for the modern PC renderer.
// Eliminates the SNES 128-OAM-entry cap, 32-sprites-per-scanline cap, and
// 34-8x1-slivers-per-scanline cap while preserving pixel-exact SMW VRAM decoding,
// palette lookup, H/V flip, size, priority against BG layers, and color math.
struct PcSpriteTile {
    int16 x = 0;          // Signed screen X (-256..255)
    uint8 y = 0;          // Screen Y (0..255, wraps like SNES scanline compare)
    uint8 tile = 0;       // Base 8x8 tile index (0..255)
    uint8 flags = 0;      // YXPPCCCT (vflip, hflip, prio, palette, nametable)
    bool size_large = false; // False = small OBSEL size, True = large OBSEL size
};

namespace PcSpriteRenderer {
    // Enable/disable unlimited PC sprite evaluation inside ppu_runLine.
    void SetEnabled(bool enabled);
    bool IsEnabled();
    bool IsReady();

    // Clears captured per-slot tiles (slots 12..63) and resets frame draw state.
    void ClearCapturedTiles();

    // Clears the entire active draw list (used on level load / full OAM reset).
    void ClearAll();

    // Isolates oam_buf + oamtile_size_buffer for a sprite in slot >= 12 so it can
    // execute its exact original drawing routine without overwriting slots 0..11.
    void BeginSlotCapture(int32 slot);
    void EndSlotCapture(int32 slot);

    // Push an extra native PC sprite tile directly (no slot/OAM limit).
    void PushCustomTile(const PcSpriteTile& tile);

    // Build the unified frame draw list from the standard 128-entry OAM buffer
    // followed by all captured tiles from extended sprite slots (12..63) and
    // any custom tiles pushed this frame.
    void BuildDrawList(const uint16* oam_words, const uint8* high_oam,
                       uint8 oamaddl, bool oam_priority_rotation);

    // Record the main-screen PPU priority nibble (0..15) for each pixel of a
    // scanline so PNG sprites can be occluded by BG layers (pipes, HUD, etc.)
    // with exact SNES Mode 1 priority.
    void SetLinePriorities(int line, const uint16* bg_buf);
    uint8 GetPixelPriority(int x, int y);

    // Diagnostic counters (useful for modding/HUD/logging).
    size_t TotalTileCount();
    size_t ExtraTileCount();
}

// Entry point invoked from src/snes/ppu.cpp (returns false if disabled/inactive
// so legacy ppu_evaluateSprites can run as fallback for other games/modes).
bool PcSpriteRenderer_EvaluateLine(Ppu* ppu, int line);
