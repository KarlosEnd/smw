#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for Bowser clown car sprite (A0) state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct BowserClownCarState_t {
    uint8& bowser_clown_car_face_anim_frame() { return spra0_bowser_clown_car_face_anim_frame; }
    uint8& bowser_propeller_anim_frame_counter() { return spra0_bowser_propeller_anim_frame_counter; }
    uint8& bowser_palette_index() { return spra0_bowser_palette_index; }
    uint8& bowser_end_of_battle_flag() { return spra0_bowser_end_of_battle_flag; }
};

extern BowserClownCarState_t bowser_clown_car;
