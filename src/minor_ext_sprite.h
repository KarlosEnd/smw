#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ wrapper for Minor Extended Sprite state (slots 0-11).
// Backed directly by g_ram arrays so memory layout, out-of-bounds behavior,
// and snapshot comparison remain 100% identical to the original C code.
struct MinorExtSprite {
    uint8 index;

    explicit MinorExtSprite(uint8 k) : index(k) {}

    // ----------------------------------------------------
    // Accessors for global g_ram arrays
    // ----------------------------------------------------
    uint8& spriteid() { return mextspr_spriteid[index]; }
    uint8& ypos_lo() { return mextspr_ypos_lo[index]; }
    uint8& xpos_lo() { return mextspr_xpos_lo[index]; }
    uint8& ypos_hi() { return mextspr_ypos_hi[index]; }
    uint8& xpos_hi() { return mextspr_xpos_hi[index]; }
    uint8& yspeed() { return mextspr_yspeed[index]; }
    uint8& xspeed() { return mextspr_xspeed[index]; }
    uint8& sub_ypos() { return mextspr_sub_ypos[index]; }
    uint8& sub_xpos() { return mextspr_sub_xpos[index]; }
    uint8& timer() { return mextspr_timer[index]; }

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
