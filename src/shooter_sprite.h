#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ wrapper for Shooter Sprite state (slots 0-7).
// Backed directly by g_ram arrays so memory layout, out-of-bounds behavior,
// and snapshot comparison remain 100% identical to the original C code.
struct ShooterSprite {
    uint8 index;

    explicit ShooterSprite(uint8 k) : index(k) {}

    uint8& spriteid() { return shooter_spr_spriteid[index]; }
    uint8& ypos_lo() { return shooter_spr_ypos_lo[index]; }
    uint8& ypos_hi() { return shooter_spr_ypos_hi[index]; }
    uint8& xpos_lo() { return shooter_spr_xpos_lo[index]; }
    uint8& xpos_hi() { return shooter_spr_xpos_hi[index]; }
    uint8& shoot_timer() { return shooter_spr_shoot_timer[index]; }
    uint8& unused_level_list_index() { return shooter_spr_unused_level_list_index[index]; }

    uint16 xpos() { return xpos_lo() | (xpos_hi() << 8); }
    void set_xpos(uint16 x) { xpos_lo() = x & 0xFF; xpos_hi() = x >> 8; }
    uint16 ypos() { return ypos_lo() | (ypos_hi() << 8); }
    void set_ypos(uint16 y) { ypos_lo() = y & 0xFF; ypos_hi() = y >> 8; }

    // ----------------------------------------------------
    // OOP behavior dispatch (implemented in smw_02.cpp)
    // ----------------------------------------------------
    void Update(uint8 id);
    void Update() { Update(spriteid()); }
};
