#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for miscellaneous game state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct MiscState_t {
    uint16& second_level_layer_xpos() { return misc_second_level_layer_xpos; }
    uint16& second_level_layer_ypos() { return misc_second_level_layer_ypos; }
    uint16& m7_rotation() { return misc_m7_rotation; }
    uint16& m7_angle() { return misc_m7_angle; }
    uint8& level_layout_flags() { return misc_level_layout_flags; }
    uint8& screens_in_lvl() { return misc_screens_in_lvl; }
    uint8& game_mode() { return misc_game_mode; }
    uint8* currently_loaded_sprite_graphics_files() { return misc_currently_loaded_sprite_graphics_files; }
    uint8& intro_level_flag() { return misc_intro_level_flag; }
    uint8& current_save_file() { return misc_current_save_file; }
    uint8* scratchram0110() { return misc_scratchram0110; }
    uint8* hdmawindow_effect_table() { return misc_hdmawindow_effect_table; }
    uint8& nmito_use_flag() { return misc_nmito_use_flag; }
    uint8& mosaic_direction() { return misc_mosaic_direction; }
    uint8& exit_level_action() { return misc_exit_level_action; }
    uint8& music_register_backup() { return misc_music_register_backup; }
    uint8& which_file_to_erase() { return misc_which_file_to_erase; }
    uint8* status_bar_tilemap() { return misc_status_bar_tilemap; }
    uint8& item_memory_setting() { return misc_item_memory_setting; }
    uint8& currently_active_boss_end_cutscene() { return misc_currently_active_boss_end_cutscene; }
    uint8& color_of_palace_switch_pressed1() { return misc_color_of_palace_switch_pressed1; }
    uint8& currently_active_boss() { return misc_currently_active_boss; }
    uint8& lrscroll_direction() { return misc_lrscroll_direction; }
    uint8& color_of_palace_switch_pressed2() { return misc_color_of_palace_switch_pressed2; }
    uint8& display_message() { return misc_display_message; }
    uint8& death_message_to_display() { return misc_death_message_to_display; }
    uint16& layer3_xspeed() { return misc_layer3_xspeed; }
    uint16& layer3_yspeed() { return misc_layer3_yspeed; }
    uint16& layer3_tide_sub_ypos() { return misc_layer3_tide_sub_ypos; }
    PointU16* layer1_pos() { return misc_layer1_pos; }
    uint16& layer3_xdisp() { return misc_layer3_xdisp; }
    uint8& player_on_solid_sprite() { return misc_player_on_solid_sprite; }
    uint8& rngroutine_scratchram148b() { return misc_rngroutine_scratchram148b; }
    uint8& rngroutine_scratchram148c() { return misc_rngroutine_scratchram148c; }
    uint8& random_byte1() { return misc_random_byte1; }
    uint8& random_byte2() { return misc_random_byte2; }
    uint8& rotating_object_xradius_hi() { return misc_rotating_object_xradius_hi; }
    uint8& layer1_ydisp() { return misc_layer1_ydisp; }
    uint8& layer1_xdisp() { return misc_layer1_xdisp; }
    uint8& layer2_ydisp() { return misc_layer2_ydisp; }
    uint8& layer2_xdisp() { return misc_layer2_xdisp; }
    uint8& scratch7e185e() { return misc_scratch7e185e; }
    uint8& morton_roy_ludwig_background_xoffset() { return misc_morton_roy_ludwig_background_xoffset; }
    uint8& scratch7e18b6() { return misc_scratch7e18b6; }
    uint8& _1up_handler() { return misc_1up_handler; }
    uint8& level_mode_setting() { return misc_level_mode_setting; }
    uint8& level_header_entrance_settings() { return misc_level_header_entrance_settings; }
    uint8& fgpalette_setting() { return misc_fgpalette_setting; }
    uint8& sprite_palette_setting() { return misc_sprite_palette_setting; }
    uint8& background_color_setting() { return misc_background_color_setting; }
    uint8& bgpalette_setting() { return misc_bgpalette_setting; }
    uint8& level_tileset_setting() { return misc_level_tileset_setting; }
    uint16& current_layer_being_processed() { return misc_current_layer_being_processed; }
    uint8* subscreen_exit_entrance_number_lo() { return misc_subscreen_exit_entrance_number_lo; }
    uint8* subscreen_exit_properties() { return misc_subscreen_exit_properties; }
    uint8* item_memory_bits() { return misc_item_memory_bits; }
    uint8* item_memory1_bits() { return misc_item_memory1_bits; }
    uint8* item_memory2_bits() { return misc_item_memory2_bits; }
    uint8& blinking_cursor_pos() { return misc_blinking_cursor_pos; }
    uint8& mode7_tilemap_index() { return misc_mode7_tilemap_index; }
    uint8& level_layer3_settings() { return misc_level_layer3_settings; }
    uint8& title_screen_movement_data_index() { return misc_title_screen_movement_data_index; }
    uint8* mode7_boss_tilemap() { return misc_mode7_boss_tilemap; }
};

extern MiscState_t misc;
