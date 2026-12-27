#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ wrapper for Overworld Sprite state (slots 0-15).
// Backed directly by g_ram arrays so memory layout, out-of-bounds behavior,
// and snapshot comparison remain 100% identical to the original C code.
struct OverworldSprite {
    uint8 index;

    explicit OverworldSprite(uint8 k) : index(k) {}

    // ----------------------------------------------------
    // Accessors for global g_ram arrays
    // ----------------------------------------------------
    uint8& spriteid() { return owspr_spriteid[index]; }
    uint8& table0df5() { return owspr_table0df5[index]; }
    uint8& table0e05() { return owspr_table0e05[index]; }
    uint8& table0e15() { return owspr_table0e15[index]; }
    uint8& table0e25() { return owspr_table0e25[index]; }
    uint8& xpos_lo() { return owspr_xpos_lo[index]; }
    uint8& ypos_lo() { return owspr_ypos_lo[index]; }
    uint8& zpos_lo() { return owspr_zpos_lo[index]; }
    uint8& xpos_hi() { return owspr_xpos_hi[index]; }
    uint8& ypos_hi() { return owspr_ypos_hi[index]; }
    uint8& zpos_hi() { return owspr_zpos_hi[index]; }
    uint8& xspeed() { return owspr_xspeed[index]; }
    uint8& yspeed() { return owspr_yspeed[index]; }
    uint8& zspeed() { return owspr_zspeed[index]; }
    uint8& sub_xpos() { return owspr_sub_xpos[index]; }
    uint8& sub_ypos() { return owspr_sub_ypos[index]; }
    uint8& sub_zpos() { return owspr_sub_zpos[index]; }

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

    uint16 zpos() {
        return zpos_lo() | (zpos_hi() << 8);
    }

    void set_zpos(uint16 z) {
        zpos_lo() = z & 0xFF;
        zpos_hi() = z >> 8;
    }

    // ----------------------------------------------------
    // OOP behavior dispatch (implemented in smw_04.cpp)
    // ----------------------------------------------------
    void Update();
};
