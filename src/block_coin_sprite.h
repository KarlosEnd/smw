#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ wrapper for Block Coin Sprite state (slots 0-3).
// Backed directly by g_ram arrays so memory layout, out-of-bounds behavior,
// and snapshot comparison remain 100% identical to the original C code.
struct BlockCoinSprite {
    uint8 index;

    explicit BlockCoinSprite(uint8 k) : index(k) {}

    uint8& slotid() { return block_coin_spr_slotid[index]; }
    uint8& ypos_lo() { return block_coin_spr_ypos_lo[index]; }
    uint8& yspeed() { return block_coin_spr_yspeed[index]; }
    uint8& sub_ypos() { return block_coin_spr_sub_ypos[index]; }
    uint8& xpos_lo() { return block_coin_spr_xpos_lo[index]; }
    uint8& layer_index() { return block_coin_spr_layer_index[index]; }
    uint8& ypos_hi() { return block_coin_spr_ypos_hi[index]; }
    uint8& xpos_hi() { return block_coin_spr_xpos_hi[index]; }

    uint16 xpos() { return xpos_lo() | (xpos_hi() << 8); }
    void set_xpos(uint16 x) { xpos_lo() = x & 0xFF; xpos_hi() = x >> 8; }
    uint16 ypos() { return ypos_lo() | (ypos_hi() << 8); }
    void set_ypos(uint16 y) { ypos_lo() = y & 0xFF; ypos_hi() = y >> 8; }
};
