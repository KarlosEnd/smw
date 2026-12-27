#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ wrapper for Extended Sprite state (slots 0-9).
// Backed directly by g_ram arrays so memory layout, out-of-bounds behavior,
// and snapshot comparison remain 100% identical to the original C code.
struct ExtSprite {
    uint8 index;

    explicit ExtSprite(uint8 k) : index(k) {}

    // ----------------------------------------------------
    // Accessors for global g_ram arrays
    // ----------------------------------------------------
    uint8& spriteid() { return ext_spr_spriteid[index]; }
    uint8& ypos_lo() { return ext_spr_ypos_lo[index]; }
    uint8& xpos_lo() { return ext_spr_xpos_lo[index]; }
    uint8& ypos_hi() { return ext_spr_ypos_hi[index]; }
    uint8& xpos_hi() { return ext_spr_xpos_hi[index]; }
    uint8& yspeed() { return ext_spr_yspeed[index]; }
    uint8& xspeed() { return ext_spr_xspeed[index]; }
    uint8& sub_ypos() { return ext_spr_sub_ypos[index]; }
    uint8& sub_xpos() { return ext_spr_sub_xpos[index]; }
    uint8& table1765() { return ext_spr_table1765[index]; }
    uint8& decrementing_table176f() { return ext_spr_decrementing_table176f[index]; }
    uint8& table1779() { return ext_spr_table1779[index]; }

    // ----------------------------------------------------
    // High-level position helpers
    // ----------------------------------------------------
    uint16 xpos() {
        return xpos_lo() | (xpos_hi() << 8);
    }

    void set_xpos(uint16 x) {
        xpos_lo() = x & 0xFF;
        xpos_hi() = x >> 8;
    }

    uint16 ypos() {
        return ypos_lo() | (ypos_hi() << 8);
    }

    void set_ypos(uint16 y) {
        ypos_lo() = y & 0xFF;
        ypos_hi() = y >> 8;
    }

    // ----------------------------------------------------
    // OOP behavior dispatch (implemented in smw_02.cpp)
    // ----------------------------------------------------
    void Update(uint8 id);
    void Update() { Update(spriteid()); }
};
