#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for per-player summary arrays.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct PlayersArray_t {
    uint8* lives() { return players_lives; }
    uint8* coins() { return players_coins; }
    uint8* power_up() { return players_power_up; }
    uint8* has_yoshi() { return players_has_yoshi; }
    uint8* item_box() { return players_item_box; }
    PointU16* overworld_xpos_is_going_to() { return players_overworld_xpos_is_going_to; }
};

extern PlayersArray_t players;
