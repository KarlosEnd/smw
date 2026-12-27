#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for spotlight sprite (C6) state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct SpotlightState_t {
    uint8& spotlight_left_top_x() { return sprc6_spotlight_left_top_x; }
    uint8& spotlight_right_top_x() { return sprc6_spotlight_right_top_x; }
    uint8& spotlight_left_bottom_x() { return sprc6_spotlight_left_bottom_x; }
    uint8& spotlight_right_bottom_x() { return sprc6_spotlight_right_bottom_x; }
    uint8& spotlight_left_scanline_x() { return sprc6_spotlight_left_scanline_x; }
    uint8& spotlight_right_scanline_x() { return sprc6_spotlight_right_scanline_x; }
    uint8& spotlight_shift_left() { return sprc6_spotlight_shift_left; }
    uint8& spotlight_shift_right() { return sprc6_spotlight_shift_right; }
    uint8& spotlight_left_side_w() { return sprc6_spotlight_left_side_w; }
    uint8& spotlight_width_right_side_w() { return sprc6_spotlight_width_right_side_w; }
    uint8& spotlight_dir() { return sprc6_spotlight_dir; }
    uint8& spotlight_bottom_left_window_pos_relative_to_top() { return sprc6_spotlight_bottom_left_window_pos_relative_to_top; }
    uint8& spotlight_bottom_right_window_pos_relative_to_top() { return sprc6_spotlight_bottom_right_window_pos_relative_to_top; }
};

extern SpotlightState_t sprc6;
