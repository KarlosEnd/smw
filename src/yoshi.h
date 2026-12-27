#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for Yoshi state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct Yoshi_t {
    uint8& carry_over_levels_flag() { return yoshi_carry_over_levels_flag; }
    uint8& current_yoshi_color() { return yoshi_current_yoshi_color; }
    uint8& in_pipe() { return yoshi_in_pipe; }
    uint8& yoshi_has_wings() { return yoshi_yoshi_has_wings; }
    uint8& swallow_timer() { return yoshi_swallow_timer; }
    uint8& walking_frames() { return yoshi_walking_frames; }
    uint16& xpos() { return yoshi_xpos; }
    uint16& ypos() { return yoshi_ypos; }
    uint8& berry_being_eaten() { return yoshi_berry_being_eaten; }
    uint8& laid_egg_contents() { return yoshi_laid_egg_contents; }
    uint8& ducking_flag() { return yoshi_ducking_flag; }
    uint8& egg_lay_timer() { return yoshi_egg_lay_timer; }
    uint8& stray_yoshi_flag() { return yoshi_stray_yoshi_flag; }
    uint8& stomp_ground_flag() { return yoshi_stomp_ground_flag; }
    uint8& key_in_mouth_flag() { return yoshi_key_in_mouth_flag; }
};

extern Yoshi_t yoshi;
