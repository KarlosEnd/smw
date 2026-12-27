#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for game flags.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct GameFlags_t {
    uint8& irqto_use() { return flag_irqto_use; }
    uint8& underwater_level() { return flag_underwater_level; }
    uint8& ice_level() { return flag_ice_level; }
    uint8& sprites_locked() { return flag_sprites_locked; }
    uint8& two_player_game() { return flag_two_player_game; }
    uint8& switch_players() { return flag_switch_players; }
    uint8& yoshi_saved() { return flag_yoshi_saved; }
    uint8& show_continue_and_end() { return flag_show_continue_and_end; }
    uint8& show_save_prompt() { return flag_show_save_prompt; }
    uint8& got_midpoint() { return flag_got_midpoint; }
    uint8& override_no_yoshi_intro_for_midway_entrance() { return flag_override_no_yoshi_intro_for_midway_entrance; }
    uint8& pause() { return flag_pause; }
    uint8& disable_layer3_scroll() { return flag_disable_layer3_scroll; }
    uint8& cape_to_sprite_interaction() { return flag_cape_to_sprite_interaction; }
    uint8& enable_vert_scroll() { return flag_enable_vert_scroll; }
    uint8& lrscroll_flag() { return flag_lrscroll_flag; }
    uint8& layer3_tide_level() { return flag_layer3_tide_level; }
    uint8& scroll_up_to_player() { return flag_scroll_up_to_player; }
    uint8& about_to_warp_in_pipe() { return flag_about_to_warp_in_pipe; }
    uint8& reznor_room_oamindex_timer() { return flag_reznor_room_oamindex_timer; }
    uint8& display_yoshis_wings() { return flag_display_yoshis_wings; }
    uint8& layer1_horiz_scroll_level_setting() { return flag_layer1_horiz_scroll_level_setting; }
    uint8& layer1_vert_scroll_level_setting() { return flag_layer1_vert_scroll_level_setting; }
    uint8& layer2_horiz_scroll_level_setting() { return flag_layer2_horiz_scroll_level_setting; }
    uint8& layer2_vert_scroll_level_setting() { return flag_layer2_vert_scroll_level_setting; }
    uint8& prevent_coin_bonus_game_replay() { return flag_prevent_coin_bonus_game_replay; }
    uint8& secret_goal_sprite() { return flag_secret_goal_sprite; }
    uint8& show_player_start() { return flag_show_player_start; }
    uint8& disable_no_yoshi_intro() { return flag_disable_no_yoshi_intro; }
    uint8& active_bonus_game() { return flag_active_bonus_game; }
    uint8& keyhole_anim_phase() { return flag_keyhole_anim_phase; }
    uint8& upload_load_screen_letters_tovram() { return flag_upload_load_screen_letters_tovram; }
    uint8& layer3_vert_scroll_direction() { return flag_layer3_vert_scroll_direction; }
    uint8& skip_spotlight_init() { return flag_skip_spotlight_init; }
    uint8& on_off_switch() { return flag_on_off_switch; }
    uint8& update_background_sprites_in_koopa_kid_rooms() { return flag_update_background_sprites_in_koopa_kid_rooms; }
    uint8& standing_on_beta_cage() { return flag_standing_on_beta_cage; }
    uint8& run_cluster_sprites() { return flag_run_cluster_sprites; }
    uint8& player_climb_on_air() { return flag_player_climb_on_air; }
    uint8& player_in_lakitus_cloud() { return flag_player_in_lakitus_cloud; }
    uint8& wake_up_rip_van_fish() { return flag_wake_up_rip_van_fish; }
    uint8& active_create_eat_block() { return flag_active_create_eat_block; }
    uint8& restoresp1_tiles_after_mario_start() { return flag_restoresp1_tiles_after_mario_start; }
    uint8& message_window_size_change_direction() { return flag_message_window_size_change_direction; }
    uint8& who_gets_lives_in_exchange_menu() { return flag_who_gets_lives_in_exchange_menu; }
    uint8& use_secondary_entrance() { return flag_use_secondary_entrance; }
    uint8& disable_bonus_game_sprite() { return flag_disable_bonus_game_sprite; }
    uint8& side_exits() { return flag_side_exits; }
    uint8& show_victory_pose_during_level_end() { return flag_show_victory_pose_during_level_end; }
    uint8& active_fast_background_scroll_generator() { return flag_active_fast_background_scroll_generator; }
    uint8& prevent_yoshi_carry_over() { return flag_prevent_yoshi_carry_over; }
    uint8& change_submap_music_on_player_switch() { return flag_change_submap_music_on_player_switch; }
    uint8* alter3_bppto4_bppconversion() { return flag_alter3_bppto4_bppconversion; }
    uint8* activated_switches() { return flag_activated_switches; }
    uint8* collected5_yoshi_coins() { return flag_collected5_yoshi_coins; }
    uint8* collected1up_checkpoints() { return flag_collected1up_checkpoints; }
    uint8* collected_moons() { return flag_collected_moons; }
    uint8& update_credits_background() { return flag_update_credits_background; }
};

extern GameFlags_t game_flags;
