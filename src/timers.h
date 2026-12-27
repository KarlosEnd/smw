#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for timers.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct Timers_t {
    uint8& keep_game_mode_active() { return timer_keep_game_mode_active; }
    uint8& prevent_pause() { return timer_prevent_pause; }
    uint8& wait_before_score_tally() { return timer_wait_before_score_tally; }
    uint8& inflate_from_pballoon() { return timer_inflate_from_pballoon; }
    uint8& time_before_lrscroll() { return timer_time_before_lrscroll; }
    uint8& display_bonus_stars() { return timer_display_bonus_stars; }
    uint8& hdmawindow_scaling_factor() { return timer_hdmawindow_scaling_factor; }
    uint8& end_level_via_keyhole() { return timer_end_level_via_keyhole; }
    uint8& display_death_message_animation() { return timer_display_death_message_animation; }
    uint8& time_to_display_death_message() { return timer_time_to_display_death_message; }
    uint8& star_power() { return timer_star_power; }
    uint8& show_victory_pose() { return timer_show_victory_pose; }
    uint8& end_level() { return timer_end_level; }
    uint8& level_end_fade() { return timer_level_end_fade; }
    uint8& player_hurt() { return timer_player_hurt; }
    uint8& display_player_pick_up_pose() { return timer_display_player_pick_up_pose; }
    uint8& display_player_face_screen_pose() { return timer_display_player_face_screen_pose; }
    uint8& display_player_kicking_pose() { return timer_display_player_kicking_pose; }
    uint8& player_palette_cycle() { return timer_player_palette_cycle; }
    uint8& display_player_shoot_fireball_pose() { return timer_display_player_shoot_fireball_pose; }
    uint8& on_swinging_climbing_net_door() { return timer_on_swinging_climbing_net_door; }
    uint8& display_player_net_punch_pose() { return timer_display_player_net_punch_pose; }
    uint8& wait_before_cape_flight_begins() { return timer_wait_before_cape_flight_begins; }
    uint8& show_running_frames_before_take_off() { return timer_show_running_frames_before_take_off; }
    uint8& player_slides_when_turing() { return timer_player_slides_when_turing; }
    uint8& cape_flap_animation() { return timer_cape_flap_animation; }
    uint8& yoshi_tongue_is_out() { return timer_yoshi_tongue_is_out; }
    uint8& change_diving_state() { return timer_change_diving_state; }
    uint8& time_to_float_after_cape_flight() { return timer_time_to_float_after_cape_flight; }
    uint8& active_cape_spin() { return timer_active_cape_spin; }
    uint8& reznor_bridge_breaking() { return timer_reznor_bridge_breaking; }
    uint8& bonus_game_end() { return timer_bonus_game_end; }
    uint8& blue_pswitch() { return timer_blue_pswitch; }
    uint8& silver_pswitch() { return timer_silver_pswitch; }
    uint8& shake_layer1() { return timer_shake_layer1; }
    uint8& player_has_pballoon() { return timer_player_has_pballoon; }
    uint8& yoshi_tongue_init() { return timer_yoshi_tongue_init; }
    uint8& yoshi_squatting() { return timer_yoshi_squatting; }
    uint8& stun_player() { return timer_stun_player; }
    uint8& disappearing_sprite() { return timer_disappearing_sprite; }
    uint8& respawn_sprite() { return timer_respawn_sprite; }
    uint8& unused_player_sparkle() { return timer_unused_player_sparkle; }
    uint8& no_yoshi_intro_door_timer() { return timer_no_yoshi_intro_door_timer; }
    uint8& despawn_lakitu_cloud() { return timer_despawn_lakitu_cloud; }
    uint8& give1up() { return timer_give1up; }
    uint8& wait_before_next_tilting_platform_phase() { return timer_wait_before_next_tilting_platform_phase; }
    uint8& destroy_tile_event_unknown() { return timer_destroy_tile_event_unknown; }
    uint8& wait_before_message_window_size_change() { return timer_wait_before_message_window_size_change; }
    uint8& life_exchange_blinking_arrow_frames() { return timer_life_exchange_blinking_arrow_frames; }
    uint8& wait_before_layer3_tide_moves_vertically() { return timer_wait_before_layer3_tide_moves_vertically; }
    uint8& title_screen_input_timer() { return timer_title_screen_input_timer; }
    uint8& wait_before_star_launch() { return timer_wait_before_star_launch; }
    uint8& wait_before_next_lightning_flash() { return timer_wait_before_next_lightning_flash; }
    uint8& lightning_frame_duration() { return timer_lightning_frame_duration; }
};

extern Timers_t timers;
