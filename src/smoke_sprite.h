#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ wrapper for Smoke Sprite state (slots 0-3).
// Backed directly by g_ram arrays so memory layout, out-of-bounds behavior,
// and snapshot comparison remain 100% identical to the original C code.
struct SmokeSprite {
    uint8 index;

    explicit SmokeSprite(uint8 k) : index(k) {}

    uint8& spriteid() { return smoke_spr_spriteid[index]; }
    uint8& ypos_lo() { return smoke_spr_ypos_lo[index]; }
    uint8& xpos_lo() { return smoke_spr_xpos_lo[index]; }
    uint8& timer() { return smoke_spr_timer[index]; }

    // ----------------------------------------------------
    // OOP behavior dispatch (implemented in smw_02.cpp)
    // ----------------------------------------------------
    void Update(uint8 id);
    void Update() { Update(spriteid()); }
};
