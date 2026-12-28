#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for the remaining misc/level/sprite/cutscene
// g_ram variables that didn't belong to an earlier subsystem proxy.
struct ExtraState_t {
    LongPtr& R5_slopeptr_ref() { return R5_slopeptr; }
    uint8& loadlvl_R10_ref() { return loadlvl_R10; }
    uint8& loadlvl_R11_ref() { return loadlvl_R11; }
    uint8& waiting_for_vblank_ref() { return waiting_for_vblank; }
    uint16& credits_var65_ref() { return credits_var65; }
    uint8& credits_index_ref() { return credits_index; }
    LongPtr& ptr_slope_steepness_ref() { return ptr_slope_steepness; }
    uint8& temp8d_ref() { return temp8d; }
    uint8& temp8e_ref() { return temp8e; }
    uint8& temp8f_ref() { return temp8f; }
    LongPtr& ptr_sprite_list_data_ref() { return ptr_sprite_list_data; }
    LongPtr& spr86_wiggler_segment_pos_ptr_ref() { return spr86_wiggler_segment_pos_ptr; }
    uint8& unused_byte_7E0AF5_ref() { return unused_byte_7E0AF5; }
    uint8* cutscene_spr_hammer_debris_yacceleration_ref() { return cutscene_spr_hammer_debris_yacceleration; }
    uint8* cutscene_spr_hammer_debris_current_status_ref() { return cutscene_spr_hammer_debris_current_status; }
    uint16* decompressed_gfx_plus_256_ref() { return decompressed_gfx_plus_256; }
    uint8& owspr06_koopa_kid_activate_flag_ref() { return owspr06_koopa_kid_activate_flag; }
    uint8& owspr06_koopa_kid_tile_index_ref() { return owspr06_koopa_kid_tile_index; }
    uint8& unusedram_3up_moons_counter_ref() { return unusedram_3up_moons_counter; }
    uint8& unusedram_got_invincible_star_from_goal_ref() { return unusedram_got_invincible_star_from_goal; }
    uint8& flag_cape_to_sprite_interaction_ref() { return flag_cape_to_sprite_interaction; }
    uint8& unusedram_7e140a_ref() { return unusedram_7e140a; }
    uint8& spr45_directional_coins_no_respawn_flag_ref() { return spr45_directional_coins_no_respawn_flag; }
    uint8* unusedram_7e1486_ref() { return unusedram_7e1486; }
    uint8& unusedram_7e14a8_ref() { return unusedram_7e14a8; }
    uint8& unusedram_7e14a9_ref() { return unusedram_7e14a9; }
    uint8& unusedram_7e14aa_ref() { return unusedram_7e14aa; }
    uint8* spr_property_bits167a_ref() { return spr_property_bits167a; }
    uint8& unusedram_7e17bb_ref() { return unusedram_7e17bb; }
    uint16& shaking_layer1_disp_y_ref() { return shaking_layer1_disp_y; }
    uint8& unusedram_7e188a_ref() { return unusedram_7e188a; }
    uint8& gen_spr_spriteid_ref() { return gen_spr_spriteid; }
    uint8* bounce_spr07_spinning_turn_block_despawn_timer_ref() { return bounce_spr07_spinning_turn_block_despawn_timer; }
    uint8& unusedram_7e18db_ref() { return unusedram_7e18db; }
    uint8& growing_yoshi_timer_ref() { return growing_yoshi_timer; }
    uint8& spr45_directional_coins_despawn_timer_ref() { return spr45_directional_coins_despawn_timer; }
    uint8& unusedram_7e191b_ref() { return unusedram_7e191b; }
    uint16& spr7c_princess_peach_current_letter_ref() { return spr7c_princess_peach_current_letter; }
    uint8& unusedram_copy_of_level_tileset_setting_ref() { return unusedram_copy_of_level_tileset_setting; }
    uint16& copy_of_tile_player_is_standingd_on_ref() { return copy_of_tile_player_is_standingd_on; }
    uint8& in_yoshi_wings_bonus_area_ref() { return in_yoshi_wings_bonus_area; }
    uint16& unusedram_unknown_scroll_function_flag_ref() { return unusedram_unknown_scroll_function_flag; }
    uint8& unusedram_7e1dfd_ref() { return unusedram_7e1dfd; }
    uint8& debug_free_movement_ref() { return debug_free_movement; }
    uint8& spr7c_princess_peach_spawn_fireworks_timer_ref() { return spr7c_princess_peach_spawn_fireworks_timer; }
    uint8* reset_sprites_y_function_in_ram_ref() { return reset_sprites_y_function_in_ram; }
    uint8& my_flags_ref() { return my_flags; }
};

extern ExtraState_t extra_state;
