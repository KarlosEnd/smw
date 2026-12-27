#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for Layer 1 / Layer 2 Scroll Sprite arrays.
// Returns direct g_ram array pointers so get_PointU16 and uint16* casts remain
// 100% identical to the original C code.
struct ScrollSprites_t {
    uint8* spriteid() { return l1_l2_scroll_spr_spriteid; }
    uint8* scroll_type_index() { return l1_l2_scroll_spr_scroll_type_index; }
    uint8* current_state() { return l1_l2_scroll_spr_current_state; }
    uint8* timer() { return l1_l2_scroll_spr_timer; }
    PointU16* speed() { return l1_l2_scroll_spr_speed; }
    PointU16* sub_pos() { return l1_l2_scroll_spr_sub_pos; }
    uint8& layer_index() { return scroll_spr_layer_index; }
};

extern ScrollSprites_t scroll_sprites;
