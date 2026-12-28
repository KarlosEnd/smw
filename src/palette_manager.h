#pragma once

#include <array>
#include <string>
#include <vector>
#include "types.h"

// Layered palette manager supporting:
//   1. Palette-only overrides (no PNGs): recolors vanilla SNES sprites/levels
//      directly via GetPlayerPalette() and BufferPalettesRoutines_Levels().
//   2. PNG-only overrides (no palette file): PNG pixels stay 100% untouched.
//   3. PNG + palette file: recolors PNGs whose layer_index <= palette_layer_index
//      (or whenever apply_to_png is explicitly true). If a pack sets
//      "apply_to_png": false or "apply_palettes_to_png": false, PNGs stay raw.
class PaletteManager {
public:
    enum class PlayerPalSlot : int {
        MarioNormal = 0, // kPlayerPalettes[0..9]
        LuigiNormal = 1, // kPlayerPalettes[10..19]
        Fire        = 2, // kPlayerPalettes[20..29]
        MarioExtra  = 3, // kPlayerPalettes[30..39]
    };

    enum class ApplyPngMode {
        Auto,   // Recolor PNGs from same or lower layers when a palette override exists
        Always, // Force recoloring onto PNGs even from higher layers
        Never,  // Never recolor PNGs (only affect vanilla SNES palettes)
    };

    static void Reset();

    // Load overrides from "<pack_dir>/palettes/palettes.json" (or "<pack_dir>/palettes.json").
    // layer_index increases monotonically with pack/mod priority.
    // pack_apply_to_png_override: pass -1 if unspecified in pack.json, 0 for false, 1 for true.
    static bool LoadFromFile(const std::string& json_path, int layer_index,
                             int pack_apply_to_png_override = -1);

    // Return the active 40-word BGR555 player palette (or nullptr if no override).
    static const uint16* GetPlayerPaletteOverride(int palette_offset_words);

    // Return active override for a global palette table (or nullptr if untouched).
    static const uint16* GetSkyPalette();
    static const uint16* GetSpritesGlobalPalette();
    static const uint16* GetForegroundGlobalPalette();
    static const uint16* GetBackgroundGlobalPalette();
    static const uint16* GetObjectsGlobalPalette();
    static const uint16* GetLayer3Palette();

    // Recolor an ARGB8888 texture buffer in-place for a player character/powerup
    // according to layer priority and apply_to_png policy.
    // Returns true if any pixel was modified.
    static bool RecolorPlayerArgb(uint8 character, uint8 powerup, int tex_layer_index,
                                  std::vector<uint32>& argb);

    static bool HasAnyOverride();
    static bool HasPlayerSlotOverride(PlayerPalSlot slot);
    static void SetGlobalApplyToPngMode(ApplyPngMode mode);
    static uint32 Bgr555ToArgb(uint16 bgr555);
    static uint16 RgbToBgr555(uint8 r, uint8 g, uint8 b);
};
