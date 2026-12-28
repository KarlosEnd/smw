#pragma once

#include "types.h"
#include "variables.h"
#include "sprite.h"

// Zero-overhead C++ singleton proxy for global sprite system state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
// Dynamic 32-bit sprite slot trackers (no 8-bit 0..255 overflow).
extern int32 g_spr_current_slotid_i32;
extern int32 g_spr_second_tracked_sprite_index_i32;
extern int32 g_spr_yoshi_slot_index_i32;
extern int32 g_spr_lakitu_cloud_slot_index_i32;

struct SpriteState_t {
    uint8& tile_priority() { return sprites_tile_priority; }
    uint8* oamtile_size_buffer() { return sprites_oamtile_size_buffer; }
    uint8* cutscene_sprite_table_0AF6() { return sprites_cutscene_sprite_table_0AF6; }
    uint8* cutscene_sprite_yspeed() { return sprites_cutscene_sprite_yspeed; }
    uint8* cutscene_sprite_xspeed() { return sprites_cutscene_sprite_xspeed; }
    uint8* cutscene_sprite_sub_ypos() { return sprites_cutscene_sprite_sub_ypos; }
    uint8* cutscene_sprite_sub_xpos() { return sprites_cutscene_sprite_sub_xpos; }
    uint8* cutscene_sprite_ypos_lo() { return sprites_cutscene_sprite_ypos_lo; }
    uint8* cutscene_sprite_xpos_lo() { return sprites_cutscene_sprite_xpos_lo; }
    uint8* cutscene_sprite_ypos_hi() { return sprites_cutscene_sprite_ypos_hi; }
    uint8* cutscene_sprite_xpos_hi() { return sprites_cutscene_sprite_xpos_hi; }
    uint8& starting_oamindex_for_overworld_sprites() { return sprites_starting_oamindex_for_overworld_sprites; }
    uint8& overworld_cloud_sync_table() { return sprites_overworld_cloud_sync_table; }
    uint8& layer2_is_touched_flag() { return sprites_layer2_is_touched_flag; }
    uint8& draw_ending_yoshis() { return sprites_draw_ending_yoshis; }
    uint8& position_disp() { return sprites_position_disp; }
    uint16& brown_rotating_platform_sine() { return sprites_brown_rotating_platform_sine; }
    uint16& brown_rotating_platform_cosine() { return sprites_brown_rotating_platform_cosine; }
    uint8& sprite_memory_setting() { return sprites_sprite_memory_setting; }
    uint8& distance_to_snap_down_to_nearest_tile() { return sprites_distance_to_snap_down_to_nearest_tile; }
    int32& second_tracked_sprite_index() { return g_spr_second_tracked_sprite_index_i32; }
    uint8& currently_processed_misc_sprite() { return sprites_currently_processed_misc_sprite; }
    uint8& map16_tile_touched_vert_lo() { return sprites_map16_tile_touched_vert_lo; }
    uint8& map16_tile_touched_horiz_lo() { return sprites_map16_tile_touched_horiz_lo; }
    uint8& map16_tile_touched_horiz_hi() { return sprites_map16_tile_touched_horiz_hi; }
    uint8& brown_roating_platform_angle_sign1() { return sprites_brown_roating_platform_angle_sign1; }
    uint8& brown_roating_platform_angle_sign2() { return sprites_brown_roating_platform_angle_sign2; }
    uint8& player_xspeed_on_swinging_net_door() { return sprites_player_xspeed_on_swinging_net_door; }
    uint8& bonus_game_is_over_flag() { return sprites_bonus_game_is_over_flag; }
    uint8& morton_and_roy_left_pillar_status() { return sprites_morton_and_roy_left_pillar_status; }
    uint8& morton_and_roy_right_pillar_status() { return sprites_morton_and_roy_right_pillar_status; }
    uint8& morton_and_roy_left_pillar_yposition() { return sprites_morton_and_roy_left_pillar_yposition; }
    uint8& morton_and_roy_right_pillar_yposition() { return sprites_morton_and_roy_right_pillar_yposition; }
    uint8& floating_skull_speed() { return sprites_floating_skull_speed; }
    uint8& sprite_to_respawn() { return sprites_sprite_to_respawn; }
    uint16& ypos_of_respawning_sprite() { return sprites_ypos_of_respawning_sprite; }
    uint8& map16_tile_being_touched_vertically_hi() { return sprites_map16_tile_being_touched_vertically_hi; }
    int32& yoshi_slot_index() { return g_spr_yoshi_slot_index_i32; }
    int32& lakitu_cloud_slot_index() { return g_spr_lakitu_cloud_slot_index_i32; }
    uint8& special_bullet_generator_timer() { return sprites_special_bullet_generator_timer; }
    uint8& disappearing_boo_frame_counter() { return sprites_disappearing_boo_frame_counter; }
    uint8& big_boo_boss_palette_index() { return sprites_big_boo_boss_palette_index; }
    uint8& sprite_buoyancy_settings() { return sprites_sprite_buoyancy_settings; }
    uint8& color_of_flat_palace_switch_to_spawn() { return sprites_color_of_flat_palace_switch_to_spawn; }
    uint8* load_status() { return sprites_load_status; }
    int32& current_slotid() { return g_spr_current_slotid_i32; }
    uint8* decrementing_table1fe2() { return g_spr_decrementing_table1fe2.data(); }
    uint8* unused_table1fd6() { return g_spr_unused_table1fd6.data(); }
    uint8& slot_to_overwrite() { return spr_slot_to_overwrite_when_slots_full; }
    uint8& mextspr_slot_to_overwrite() { return mextspr_slot_to_overwrite_when_slots_full; }
    uint8& ext_spr_slot_to_overwrite() { return ext_spr_slot_to_overwrite_when_slots_full; }
    uint8& cluster_spr_slot_to_overwrite() { return cluster_spr_slot_to_overwrite_when_slots_full; }
    uint8& bounce_spr_slot_to_overwrite() { return bounce_spr_slot_to_overwrite_when_slots_full; }
    uint8& shooter_spr_slot_to_overwrite() { return shooter_spr_slot_to_overwrite_when_slots_full; }
    uint8& score_spr_slot_to_overwrite() { return score_spr_slot_to_overwrite_when_slots_full; }
    uint8& smoke_spr_slot_to_overwrite() { return smoke_spr_slot_to_overwrite_when_slots_full; }
    uint8& smoke_spr_copy_of_slot_to_overwrite() { return smoke_spr_copy_of_slot_to_overwrite_when_slots_full; }
    uint8& block_coin_spr_slot_to_overwrite() { return block_coin_spr_slot_to_overwrite_when_slots_full; }
};

extern SpriteState_t sprites;
