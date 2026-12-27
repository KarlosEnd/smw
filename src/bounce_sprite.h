#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ wrapper for Bounce Sprite state (slots 0-3).
// Backed directly by g_ram arrays so memory layout, out-of-bounds behavior,
// and snapshot comparison remain 100% identical to the original C code.
struct BounceSprite {
    uint8 index;

    explicit BounceSprite(uint8 k) : index(k) {}

    // ----------------------------------------------------
    // Accessors for global g_ram arrays
    // ----------------------------------------------------
    uint8& spriteid() { return bounce_spr_spriteid[index]; }
    uint8& current_status() { return bounce_spr_current_status[index]; }
    uint8& ypos_lo() { return bounce_spr_ypos_lo[index]; }
    uint8& xpos_lo() { return bounce_spr_xpos_lo[index]; }
    uint8& ypos_hi() { return bounce_spr_ypos_hi[index]; }
    uint8& xpos_hi() { return bounce_spr_xpos_hi[index]; }
    uint8& yspeed() { return bounce_spr_yspeed[index]; }
    uint8& xspeed() { return bounce_spr_xspeed[index]; }
    uint8& sub_ypos() { return bounce_spr_sub_ypos[index]; }
    uint8& sub_xpos() { return bounce_spr_sub_xpos[index]; }
    uint8& map16_tile_to_spawn() { return bounce_spr_map16_tile_to_spawn[index]; }
    uint8& timer() { return bounce_spr_timer[index]; }
    uint8& properties() { return bounce_spr_properties[index]; }
    uint8& type() { return bounce_spr_type[index]; }
    uint8& hitbox_x_lo() { return bounce_spr_hitbox_x_lo[index]; }
    uint8& hitbox_x_hi() { return bounce_spr_hitbox_x_hi[index]; }
    uint8& hitbox_y_lo() { return bounce_spr_hitbox_y_lo[index]; }
    uint8& hitbox_y_hi() { return bounce_spr_hitbox_y_hi[index]; }
    uint8& interact_timer() { return bounce_spr_interact_timer[index]; }
    uint8& yxppccct() { return bounce_spr_yxppccct[index]; }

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
