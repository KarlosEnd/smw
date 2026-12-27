#pragma once

#include "types.h"

// Optional modern startup splash scene demonstrating both HybridRenderBackend (PNG)
// and SdlAudioBackend (WAV) before the original Nintendo Presents screen.
// Looks for:
//   - mods/intro/gfx/logo.png
//   - mods/intro/audio/intro.wav
// If neither file exists, the scene is automatically skipped.
struct IntroScene {
    // Initialize resources; returns true if the intro scene will run.
    static bool Initialize();

    // True while the intro splash scene is still active.
    static bool IsActive();

    // Advance one frame (pass current button/input bitmask; non-zero skips after a short delay).
    static void Update(uint32 inputs);

    // Draw the intro scene into an ARGB8888 pixel buffer.
    static void Render(uint8* dst_pixels, int dst_pitch, int dst_w, int dst_h);

    // Immediately dismiss the intro scene.
    static void Skip();
};
