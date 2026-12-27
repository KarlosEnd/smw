#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for camera/scrolling state.
// Backed directly by g_ram so pointer arithmetic, layout, and snapshot
// comparison remain 100% identical to the original C code.
struct Camera_t {
    uint16& layer1_row_column_to_update_left_up() { return camera_layer1_row_column_to_update_left_up; }
    uint16& layer1_row_column_to_update_right_down() { return camera_layer1_row_column_to_update_right_down; }
    uint16& layer2_row_column_to_update_left_up() { return camera_layer2_row_column_to_update_left_up; }
    uint16& layer2_row_column_to_update_right_down() { return camera_layer2_row_column_to_update_right_down; }
    uint16& xy_layer1_vramupd_left_up() { return camera_xy_layer1_vramupd_left_up; }
    uint16& xy_layer1_vramupd_right_down() { return camera_xy_layer1_vramupd_right_down; }
    uint16& xy_layer2_vramupd_left_up() { return camera_xy_layer2_vramupd_left_up; }
    uint16& xy_layer2_vramupd_right_down() { return camera_xy_layer2_vramupd_right_down; }
    uint8& layer1_scrolling_direction() { return camera_layer1_scrolling_direction; }
    uint8& layer2_scrolling_direction() { return camera_layer2_scrolling_direction; }
    uint8& last_screen_horiz() { return camera_last_screen_horiz; }
    uint8& last_screen_vert() { return camera_last_screen_vert; }
    uint8& lrscroll_move_flag() { return camera_lrscroll_move_flag; }
    uint8& bounce_off_spring_flag() { return camera_bounce_off_spring_flag; }
    uint16& layer2_ypos_relative_to_layer1() { return camera_layer2_ypos_relative_to_layer1; }
    uint16* pos_for_scroll() { return camera_pos_for_scroll; }
};

extern Camera_t camera;
