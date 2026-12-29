#ifndef SMW_PLAYER_H_
#define SMW_PLAYER_H_

#include "types.h"
#include "player_data.h"
#include "collision.h"

extern uint8 g_ram[0x20000];

extern int32 g_player_disable_object_interaction_flag_i32;

struct Player_t {
    uint8& current_power_up() { return (*(uint8*)(g_ram+0x19)); }
    uint8& current_state() { return (*(uint8*)(g_ram+0x71)); }
    uint8& in_air_flag() { return (*(uint8*)(g_ram+0x72)); }
    uint8& ducking_flag() { return (*(uint8*)(g_ram+0x73)); }
    uint8& climbing_flag() { return (*(uint8*)(g_ram+0x74)); }
    uint8& swimming_flag() { return (*(uint8*)(g_ram+0x75)); }
    uint8& facing_direction() { return (*(uint8*)(g_ram+0x76)); }
    uint8& blocked_flags() { return (*(uint8*)(g_ram+0x77)); }
    uint8& hide_player_tile_flags() { return (*(uint8*)(g_ram+0x78)); }
    uint8& sub_xspeed() { return (*(uint8*)(g_ram+0x7A)); }
    uint8& xspeed() { return (*(uint8*)(g_ram+0x7B)); }
    uint8& sub_yspeed() { return (*(uint8*)(g_ram+0x7C)); }
    uint8& yspeed() { return (*(uint8*)(g_ram+0x7D)); }
    uint16& on_screen_pos_x() { return (*(uint16*)(g_ram+0x7E)); }
    uint16& on_screen_pos_y() { return (*(uint16*)(g_ram+0x80)); }
    uint8& timer_pipe_warping() { return (*(uint8*)(g_ram+0x88)); }
    uint8& pipe_action() { return (*(uint8*)(g_ram+0x89)); }
    uint8& collision_var8a() { return (*(uint8*)(g_ram+0x8A)); }
    uint8& collision_var8b() { return (*(uint8*)(g_ram+0x8B)); }
    uint8& collision_var8c() { return (*(uint8*)(g_ram+0x8C)); }
    uint8& ypos_in_block() { return (*(uint8*)(g_ram+0x90)); }
    uint8& vdir_push_out_of_block() { return (*(uint8*)(g_ram+0x91)); }
    uint8& xpos_in_block() { return (*(uint8*)(g_ram+0x92)); }
    uint8& hdir_block_touched() { return (*(uint8*)(g_ram+0x93)); }
    uint16& xpos() { return (*(uint16*)(g_ram+0x94)); }
    uint16& ypos() { return (*(uint16*)(g_ram+0x96)); }
    uint16& current_xpos() { return (*(uint16*)(g_ram+0xD1)); }
    uint16& current_ypos() { return (*(uint16*)(g_ram+0xD3)); }
    uint8& number_of_tiles_to_update() { return (*(uint8*)(g_ram+0xD84)); }
    uint8& current_character() { return (*(uint8*)(g_ram+0xDB3)); }
    uint8& current_life_count() { return (*(uint8*)(g_ram+0xDBE)); }
    uint8& current_coin_count() { return (*(uint8*)(g_ram+0xDBF)); }
    uint8& current_item_box() { return (*(uint8*)(g_ram+0xDC2)); }
    uint16& overworld_xspeed() { return (*(uint16*)(g_ram+0xDCF)); }
    uint16& overworld_yspeed() { return (*(uint16*)(g_ram+0xDD1)); }
    uint16& current_characterx4() { return (*(uint16*)(g_ram+0xDD6)); }
    uint8& mario_score_lo() { return (*(uint8*)(g_ram+0xF34)); }
    uint8& mario_score_mid() { return (*(uint8*)(g_ram+0xF35)); }
    uint8& mario_score_hi() { return (*(uint8*)(g_ram+0xF36)); }
    uint8& luigi_score_lo() { return (*(uint8*)(g_ram+0xF37)); }
    uint8& luigi_score_mid() { return (*(uint8*)(g_ram+0xF38)); }
    uint8& luigi_score_hi() { return (*(uint8*)(g_ram+0xF39)); }
    uint8& mario_bonus_stars() { return (*(uint8*)(g_ram+0xF48)); }
    uint8& luigi_bonus_stars() { return (*(uint8*)(g_ram+0xF49)); }
    uint16& overworld_sub_ypos() { return (*(uint16*)(g_ram+0x13D7)); }
    uint8& sub_xpos() { return (*(uint8*)(g_ram+0x13DA)); }
    uint8& walking_frame() { return (*(uint8*)(g_ram+0x13DB)); }
    uint8& sub_ypos() { return (*(uint8*)(g_ram+0x13DC)); }
    uint8& turning_around_flag() { return (*(uint8*)(g_ram+0x13DD)); }
    uint8& override_walking_frames() { return (*(uint8*)(g_ram+0x13DE)); }
    uint8& cape_image() { return (*(uint8*)(g_ram+0x13DF)); }
    uint8& current_pose() { return (*(uint8*)(g_ram+0x13E0)); }
    uint8& slope_player_is_on1() { return (*(uint8*)(g_ram+0x13E1)); }
    uint8& spinjump_fireball_timer() { return (*(uint8*)(g_ram+0x13E2)); }
    uint8& wall_walk_status() { return (*(uint8*)(g_ram+0x13E3)); }
    uint8& pmeter() { return (*(uint8*)(g_ram+0x13E4)); }
    uint8& anim_speed_index() { return (*(uint8*)(g_ram+0x13E5)); }
    uint16& cape_hitbox_x() { return (*(uint16*)(g_ram+0x13E9)); }
    uint16& cape_hitbox_y() { return (*(uint16*)(g_ram+0x13EB)); }
    uint8& sliding_on_ground() { return (*(uint8*)(g_ram+0x13ED)); }
    uint8& slope_player_is_on2() { return (*(uint8*)(g_ram+0x13EE)); }
    uint8& on_ground_flag() { return (*(uint8*)(g_ram+0x13EF)); }
    uint8& facing_direction_on_net_door() { return (*(uint8*)(g_ram+0x13F0)); }
    uint8& current_layer_priority() { return (*(uint8*)(g_ram+0x13F9)); }
    uint8& can_jump_out_of_water() { return (*(uint8*)(g_ram+0x13FA)); }
    uint8& freeze_player_flag() { return (*(uint8*)(g_ram+0x13FB)); }
    uint8& facing_directionx2() { return (*(uint8*)(g_ram+0x13FF)); }
    uint8& cape_flying_phase() { return (*(uint8*)(g_ram+0x1407)); }
    uint8& cape_glide_index() { return (*(uint8*)(g_ram+0x1408)); }
    uint8& furthest_cape_dive_stage() { return (*(uint8*)(g_ram+0x1409)); }
    uint8& spin_jump_flag() { return (*(uint8*)(g_ram+0x140D)); }
    uint16& relative_position_needed_to_scroll_screen() { return (*(uint16*)(g_ram+0x142A)); }
    uint8& carrying_something_flag1() { return (*(uint8*)(g_ram+0x1470)); }
    uint8& carrying_something_flag2() { return (*(uint8*)(g_ram+0x148F)); }
    uint8& anim_timer() { return (*(uint8*)(g_ram+0x1496)); }
    uint16& on_tilting_platform_xpos() { return (*(uint16*)(g_ram+0x1436)); }
    uint16& on_tilting_platform_ypos() { return (*(uint16*)(g_ram+0x1438)); }
    int32& disable_object_interaction_flag() { return g_player_disable_object_interaction_flag_i32; }
    uint8& riding_yoshi_flag() { return (*(uint8*)(g_ram+0x187A)); }
    uint8& relative_yposition_during_screen_shake() { return (*(uint8*)(g_ram+0x188B)); }
    uint8& star_kill_count() { return (*(uint8*)(g_ram+0x18D2)); }

    // ----------------------------------------------------
    // OOP behavior methods (implemented in oop_facade.cpp)
    // ----------------------------------------------------
    void UpdateState();
    void HandlePhysics();
    void CheckPitFall();
    void HandleEndOfLevel();
    void HandleLRScrolling();
    void ResetLevelCollision();
    void Hurt();
    void Kill();
    void KillAndDisableButtons();
    void SetHurtAnimationTimer(uint8 a);

    // Native g_ram-free state bridge (Etapa A foundation)
    PlayerData CaptureNative() const;
    void ApplyNative(const PlayerData& data);
    Hitbox GetHitbox() const;
};

extern Player_t player;

#endif // SMW_PLAYER_H_
