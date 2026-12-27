#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ wrapper for Score Sprite state (slots 0-5).
// Backed directly by g_ram arrays so memory layout, out-of-bounds behavior,
// and snapshot comparison remain 100% identical to the original C code.
struct ScoreSprite {
    uint8 index;

    explicit ScoreSprite(uint8 k) : index(k) {}

    uint8& spriteid() { return score_spr_spriteid[index]; }
    uint8& ypos_lo() { return score_spr_ypos_lo[index]; }
    uint8& xpos_lo() { return score_spr_xpos_lo[index]; }
    uint8& xpos_hi() { return score_spr_xpos_hi[index]; }
    uint8& ypos_hi() { return score_spr_ypos_hi[index]; }
    uint8& yspeed() { return score_spr_yspeed[index]; }
    uint8& layer_index() { return score_spr_layer_index[index]; }

    uint16 xpos() { return xpos_lo() | (xpos_hi() << 8); }
    void set_xpos(uint16 x) { xpos_lo() = x & 0xFF; xpos_hi() = x >> 8; }
    uint16 ypos() { return ypos_lo() | (ypos_hi() << 8); }
    void set_ypos(uint16 y) { ypos_lo() = y & 0xFF; ypos_hi() = y >> 8; }
};
