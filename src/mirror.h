#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for PPU register mirror state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct Mirror_t {
    uint16& current_layer1_xpos() { return mirror_current_layer1_xpos; }
    uint16& current_layer1_ypos() { return mirror_current_layer1_ypos; }
    uint16& current_layer2_xpos() { return mirror_current_layer2_xpos; }
    uint16& current_layer2_ypos() { return mirror_current_layer2_ypos; }
    uint16& layer3_xpos() { return mirror_layer3_xpos; }
    uint16& layer3_ypos() { return mirror_layer3_ypos; }
    uint16& m7_center_xpos() { return mirror_m7_center_xpos; }
    uint16& m7_center_ypos() { return mirror_m7_center_ypos; }
    uint8& m7_matrix_alo() { return mirror_m7_matrix_alo; }
    uint8& m7_matrix_ahi() { return mirror_m7_matrix_ahi; }
    uint8& m7_matrix_blo() { return mirror_m7_matrix_blo; }
    uint8& m7_matrix_bhi() { return mirror_m7_matrix_bhi; }
    uint8& m7_matrix_clo() { return mirror_m7_matrix_clo; }
    uint8& m7_matrix_chi() { return mirror_m7_matrix_chi; }
    uint8& m7_matrix_dlo() { return mirror_m7_matrix_dlo; }
    uint8& m7_matrix_dhi() { return mirror_m7_matrix_dhi; }
    uint16& m7_xpos() { return mirror_m7_xpos; }
    uint16& m7_ypos() { return mirror_m7_ypos; }
    uint8& bgmode_and_tile_size_setting() { return mirror_bgmode_and_tile_size_setting; }
    uint8& oamaddress_lo() { return mirror_oamaddress_lo; }
    uint8& color_math_select_and_enable() { return mirror_color_math_select_and_enable; }
    uint8& bg1_and2_window_mask_settings() { return mirror_bg1_and2_window_mask_settings; }
    uint8& bg3_and4_window_mask_settings() { return mirror_bg3_and4_window_mask_settings; }
    uint8& object_and_color_window_settings() { return mirror_object_and_color_window_settings; }
    uint8& color_math_initial_settings() { return mirror_color_math_initial_settings; }
    uint8& main_screen_layers() { return mirror_main_screen_layers; }
    uint8& sub_screen_layers() { return mirror_sub_screen_layers; }
    uint8& hdmaenable() { return mirror_hdmaenable; }
    uint8& screen_display_register() { return mirror_screen_display_register; }
    uint8& mosaic_size_and_bgenable() { return mirror_mosaic_size_and_bgenable; }
};

extern Mirror_t mirror;
