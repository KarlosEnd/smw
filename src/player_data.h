#pragma once

#include "types.h"

// Native, g_ram-free Plain-Old-Data representation of a player's state.
// This is the safe Etapa A foundation: legacy SMW physics continue running
// on g_ram-backed Player_t for 100% original accuracy, while modern systems
// (mod APIs, snapshots, and future Fase 7 multiplayer std::vector<PlayerData>)
// can read/write clean C++ player state without raw RAM addresses.
struct PlayerData {
    uint8 current_power_up = 0;
    uint8 current_state = 0;
    uint8 in_air_flag = 0;
    uint8 ducking_flag = 0;
    uint8 climbing_flag = 0;
    uint8 swimming_flag = 0;
    uint8 facing_direction = 0;
    uint8 blocked_flags = 0;

    uint16 xpos = 0;
    uint16 ypos = 0;
    uint8 sub_xpos = 0;
    uint8 sub_ypos = 0;
    uint8 xspeed = 0;
    uint8 yspeed = 0;
    uint8 sub_xspeed = 0;
    uint8 sub_yspeed = 0;

    uint8 current_character = 0;
    uint8 lives = 4;
    uint8 coins = 0;
    uint8 item_box = 0;
    uint32 score_mario = 0;
    uint32 score_luigi = 0;

    uint8 pmeter = 0;
    uint8 spin_jump_flag = 0;
    uint8 sliding_on_ground = 0;
    uint8 on_ground_flag = 0;
    uint8 carrying_something = 0;
    uint8 riding_yoshi_flag = 0;
    uint8 cape_flying_phase = 0;
    uint8 cape_glide_index = 0;
    uint8 current_pose = 0;
    uint8 anim_timer = 0;
    uint8 walking_frame = 0;
    uint8 star_kill_count = 0;
    uint8 freeze_player_flag = 0;
};
