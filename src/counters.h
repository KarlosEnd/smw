#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for counters.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct Counters_t {
    uint8& global_frames() { return counter_global_frames; }
    uint8& local_frames() { return counter_local_frames; }
    uint8& green_star_block() { return counter_green_star_block; }
    uint8& timer_hundreds() { return counter_timer_hundreds; }
    uint8& timer_tens() { return counter_timer_tens; }
    uint8& timer_ones() { return counter_timer_ones; }
    uint16& level_end_score_tally() { return counter_level_end_score_tally; }
    uint8& coin_handler() { return counter_coin_handler; }
    uint8& sublevels_entered() { return counter_sublevels_entered; }
    uint8& yoshi_coins_collected() { return counter_yoshi_coins_collected; }
    uint8& _1up_check_points_collected() { return counter_1up_check_points_collected; }
    uint8& yoshi_coins_to_display() { return counter_yoshi_coins_to_display; }
    uint8& consecutive_enemies_stomped() { return counter_consecutive_enemies_stomped; }
    uint8& number_of_bonus_game1ups_to_spawn() { return counter_number_of_bonus_game1ups_to_spawn; }
    uint8& eaten_red_berries() { return counter_eaten_red_berries; }
    uint8& eaten_pink_berries() { return counter_eaten_pink_berries; }
    uint8& current_silver_coins() { return counter_current_silver_coins; }
    uint8& pink_berry_cloud_coins() { return counter_pink_berry_cloud_coins; }
    uint8& bonus_stars_earned() { return counter_bonus_stars_earned; }
    uint8& direction_to_tilt_platform() { return counter_direction_to_tilt_platform; }
    uint8& tilting_platform_phase() { return counter_tilting_platform_phase; }
    uint8& remaining_bonus_game1ups() { return counter_remaining_bonus_game1ups; }
    uint8& blinking_cursor_frame() { return counter_blinking_cursor_frame; }
    uint8& number_of_broken_reznor_bridge_tiles() { return counter_number_of_broken_reznor_bridge_tiles; }
    uint8& enemy_rollcall_screen() { return counter_enemy_rollcall_screen; }
    uint8& events_triggered() { return counter_events_triggered; }
};

extern Counters_t counters;
