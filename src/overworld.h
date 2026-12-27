#pragma once

#include "types.h"
#include "variables.h"

// Proxy object that acts as a singleton for loading and running the Overworld
struct Overworld_t {
    uint16& player_direction() { return ow_player_direction; }
    uint8& enter_level_flag() { return ow_enter_level_flag; }
    uint8& level_number_lo() { return ow_level_number_lo; }
    uint16& tile_player_is_standing_on() { return ow_tile_player_is_standing_on; }
    uint16& currently_loaded_submap() { return ow_currently_loaded_submap; }
    uint8& destroy_tile_event_tile_index() { return ow_destroy_tile_event_tile_index; }
    uint8& destroy_tile_event_vramindex() { return ow_destroy_tile_event_vramindex; }
    uint16& process_hardcoded_path_flag() { return ow_process_hardcoded_path_flag; }
    uint16& hardcoded_path_index() { return ow_hardcoded_path_index; }
    uint8& layer1_sub_xpos() { return ow_layer1_sub_xpos; }
    uint8& layer1_sub_ypos() { return ow_layer1_sub_ypos; }
    uint16& player_on_climbing_tile() { return ow_player_on_climbing_tile; }
    uint8& on_screen_xpos_of_current_event_tile() { return ow_on_screen_xpos_of_current_event_tile; }
    uint8& on_screen_ypos_of_current_event_tile() { return ow_on_screen_ypos_of_current_event_tile; }
    uint8& event_tile_size_address_hi() { return ow_event_tile_size_address_hi; }
    uint8& hdmatransition_effect_flag() { return ow_hdmatransition_effect_flag; }
    uint16& hdmatransition_effect_xpos() { return ow_hdmatransition_effect_xpos; }
    uint16& hdmatransition_effect_ypos() { return ow_hdmatransition_effect_ypos; }
    uint8& warping_on_pipe_or_star_flag() { return ow_warping_on_pipe_or_star_flag; }
    uint8& active_earthquake_event() { return ow_active_earthquake_event; }
    uint8& submap_switch_process() { return ow_submap_switch_process; }
    uint8& current_event_number() { return ow_current_event_number; }
    uint16& starting_event_tile() { return ow_starting_event_tile; }
    uint16& final_event_tile() { return ow_final_event_tile; }
    uint16& scroll_camera_xpos() { return ow_scroll_camera_xpos; }
    uint16& scroll_camera_ypos() { return ow_scroll_camera_ypos; }
    uint8& star_pipe_index() { return ow_star_pipe_index; }
    uint8& star_launch_speed() { return ow_star_launch_speed; }
    
    // Arrays
    uint8* level_tile_settings() { return ow_level_tile_settings; }
    uint8* event_flags() { return ow_event_flags; }
    uint8* players_map() { return ow_players_map; }
    uint16* players_animation() { return ow_players_animation; }
    PointU16* players_pos() { return ow_players_pos; }
    PointU16* players_grid_aligned_pos() { return ow_players_grid_aligned_pos; }
    uint8* save_buffer() { return ow_save_buffer; }
    uint8* level_number_of_each_tiletbl() { return ow_level_number_of_each_tiletbl; }
    uint8* level_direction_flags() { return ow_level_direction_flags; }
    uint8* byte_7EE000() { return ow_byte_7EE000; }
    uint8* layer2_event_tiles() { return ow_layer2_event_tiles; }
    uint8* layer2_tiles() { return ow_layer2_tiles; }

    // ----------------------------------------------------
    // OOP behavior methods (implemented in oop_facade.cpp)
    // ----------------------------------------------------
    void UpdateProcess();
    void SwitchBetweenSubmaps();
    void ActivateEvents();
    void ProcessSprite(uint8 k);
};

extern Overworld_t overworld;
