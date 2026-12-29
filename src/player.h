#ifndef SMW_PLAYER_H_
#define SMW_PLAYER_H_

#include "types.h"
#include "player_data.h"
#include "collision.h"

struct Player_t {
    // ----------------------------------------------------
    // Native C++ member storage (100% decoupled from g_ram)
    // ----------------------------------------------------
    uint8 current_power_up_ = 0;                          // legacy 0x19
    uint8 current_state_ = 0;                             // legacy 0x71
    uint8 in_air_flag_ = 0;                               // legacy 0x72
    uint8 ducking_flag_ = 0;                              // legacy 0x73
    uint8 climbing_flag_ = 0;                             // legacy 0x74
    uint8 swimming_flag_ = 0;                             // legacy 0x75
    uint8 facing_direction_ = 0;                          // legacy 0x76
    uint8 blocked_flags_ = 0;                             // legacy 0x77
    uint8 hide_player_tile_flags_ = 0;                    // legacy 0x78
    uint8 sub_xspeed_ = 0;                                // legacy 0x7A
    uint8 xspeed_ = 0;                                    // legacy 0x7B
    uint8 sub_yspeed_ = 0;                                // legacy 0x7C
    uint8 yspeed_ = 0;                                    // legacy 0x7D
    uint16 on_screen_pos_x_ = 0;                          // legacy 0x7E
    uint16 on_screen_pos_y_ = 0;                          // legacy 0x80
    uint8 timer_pipe_warping_ = 0;                        // legacy 0x88
    uint8 pipe_action_ = 0;                               // legacy 0x89
    uint8 collision_var8a_ = 0;                           // legacy 0x8A
    uint8 collision_var8b_ = 0;                           // legacy 0x8B
    uint8 collision_var8c_ = 0;                           // legacy 0x8C
    uint8 ypos_in_block_ = 0;                             // legacy 0x90
    uint8 vdir_push_out_of_block_ = 0;                    // legacy 0x91
    uint8 xpos_in_block_ = 0;                             // legacy 0x92
    uint8 hdir_block_touched_ = 0;                        // legacy 0x93
    uint16 xpos_ = 0;                                     // legacy 0x94
    uint16 ypos_ = 0;                                     // legacy 0x96
    uint16 current_xpos_ = 0;                             // legacy 0xD1
    uint16 current_ypos_ = 0;                             // legacy 0xD3
    uint8 number_of_tiles_to_update_ = 0;                 // legacy 0xD84
    uint8 current_character_ = 0;                         // legacy 0xDB3
    uint8 current_life_count_ = 0;                        // legacy 0xDBE
    uint8 current_coin_count_ = 0;                        // legacy 0xDBF
    uint8 current_item_box_ = 0;                          // legacy 0xDC2
    uint16 overworld_xspeed_ = 0;                         // legacy 0xDCF
    uint16 overworld_yspeed_ = 0;                         // legacy 0xDD1
    uint16 current_characterx4_ = 0;                      // legacy 0xDD6
    uint8 mario_score_lo_ = 0;                            // legacy 0xF34
    uint8 mario_score_mid_ = 0;                           // legacy 0xF35
    uint8 mario_score_hi_ = 0;                            // legacy 0xF36
    uint8 luigi_score_lo_ = 0;                            // legacy 0xF37
    uint8 luigi_score_mid_ = 0;                           // legacy 0xF38
    uint8 luigi_score_hi_ = 0;                            // legacy 0xF39
    uint8 mario_bonus_stars_ = 0;                         // legacy 0xF48
    uint8 luigi_bonus_stars_ = 0;                         // legacy 0xF49
    uint16 overworld_sub_ypos_ = 0;                       // legacy 0x13D7
    uint8 sub_xpos_ = 0;                                  // legacy 0x13DA
    uint8 walking_frame_ = 0;                             // legacy 0x13DB
    uint8 sub_ypos_ = 0;                                  // legacy 0x13DC
    uint8 turning_around_flag_ = 0;                       // legacy 0x13DD
    uint8 override_walking_frames_ = 0;                   // legacy 0x13DE
    uint8 cape_image_ = 0;                                // legacy 0x13DF
    uint8 current_pose_ = 0;                              // legacy 0x13E0
    uint8 slope_player_is_on1_ = 0;                       // legacy 0x13E1
    uint8 spinjump_fireball_timer_ = 0;                   // legacy 0x13E2
    uint8 wall_walk_status_ = 0;                          // legacy 0x13E3
    uint8 pmeter_ = 0;                                    // legacy 0x13E4
    uint8 anim_speed_index_ = 0;                          // legacy 0x13E5
    uint16 cape_hitbox_x_ = 0;                            // legacy 0x13E9
    uint16 cape_hitbox_y_ = 0;                            // legacy 0x13EB
    uint8 sliding_on_ground_ = 0;                         // legacy 0x13ED
    uint8 slope_player_is_on2_ = 0;                       // legacy 0x13EE
    uint8 on_ground_flag_ = 0;                            // legacy 0x13EF
    uint8 facing_direction_on_net_door_ = 0;              // legacy 0x13F0
    uint8 current_layer_priority_ = 0;                    // legacy 0x13F9
    uint8 can_jump_out_of_water_ = 0;                     // legacy 0x13FA
    uint8 freeze_player_flag_ = 0;                        // legacy 0x13FB
    uint8 facing_directionx2_ = 0;                        // legacy 0x13FF
    uint8 cape_flying_phase_ = 0;                         // legacy 0x1407
    uint8 cape_glide_index_ = 0;                          // legacy 0x1408
    uint8 furthest_cape_dive_stage_ = 0;                  // legacy 0x1409
    uint8 spin_jump_flag_ = 0;                            // legacy 0x140D
    uint16 relative_position_needed_to_scroll_screen_ = 0;// legacy 0x142A
    uint8 carrying_something_flag1_ = 0;                  // legacy 0x1470
    uint8 carrying_something_flag2_ = 0;                  // legacy 0x148F
    uint8 anim_timer_ = 0;                                // legacy 0x1496
    uint16 on_tilting_platform_xpos_ = 0;                 // legacy 0x1436
    uint16 on_tilting_platform_ypos_ = 0;                 // legacy 0x1438
    uint8 disable_object_interaction_flag_ = 0;           // legacy 0x185C
    uint8 riding_yoshi_flag_ = 0;                         // legacy 0x187A
    uint8 relative_yposition_during_screen_shake_ = 0;    // legacy 0x188B
    uint8 star_kill_count_ = 0;                           // legacy 0x18D2

    // ----------------------------------------------------
    // Field accessors (preserve existing call sites)
    // ----------------------------------------------------
    uint8& current_power_up() { return current_power_up_; }
    uint8& current_state() { return current_state_; }
    uint8& in_air_flag() { return in_air_flag_; }
    uint8& ducking_flag() { return ducking_flag_; }
    uint8& climbing_flag() { return climbing_flag_; }
    uint8& swimming_flag() { return swimming_flag_; }
    uint8& facing_direction() { return facing_direction_; }
    uint8& blocked_flags() { return blocked_flags_; }
    uint8& hide_player_tile_flags() { return hide_player_tile_flags_; }
    uint8& sub_xspeed() { return sub_xspeed_; }
    uint8& xspeed() { return xspeed_; }
    uint8& sub_yspeed() { return sub_yspeed_; }
    uint8& yspeed() { return yspeed_; }
    uint16& on_screen_pos_x() { return on_screen_pos_x_; }
    uint16& on_screen_pos_y() { return on_screen_pos_y_; }
    uint8& timer_pipe_warping() { return timer_pipe_warping_; }
    uint8& pipe_action() { return pipe_action_; }
    uint8& collision_var8a() { return collision_var8a_; }
    uint8& collision_var8b() { return collision_var8b_; }
    uint8& collision_var8c() { return collision_var8c_; }
    uint8& ypos_in_block() { return ypos_in_block_; }
    uint8& vdir_push_out_of_block() { return vdir_push_out_of_block_; }
    uint8& xpos_in_block() { return xpos_in_block_; }
    uint8& hdir_block_touched() { return hdir_block_touched_; }
    uint16& xpos() { return xpos_; }
    uint16& ypos() { return ypos_; }
    uint16& current_xpos() { return current_xpos_; }
    uint16& current_ypos() { return current_ypos_; }
    uint8& number_of_tiles_to_update() { return number_of_tiles_to_update_; }
    uint8& current_character() { return current_character_; }
    uint8& current_life_count() { return current_life_count_; }
    uint8& current_coin_count() { return current_coin_count_; }
    uint8& current_item_box() { return current_item_box_; }
    uint16& overworld_xspeed() { return overworld_xspeed_; }
    uint16& overworld_yspeed() { return overworld_yspeed_; }
    uint16& current_characterx4() { return current_characterx4_; }
    uint8& mario_score_lo() { return mario_score_lo_; }
    uint8& mario_score_mid() { return mario_score_mid_; }
    uint8& mario_score_hi() { return mario_score_hi_; }
    uint8& luigi_score_lo() { return luigi_score_lo_; }
    uint8& luigi_score_mid() { return luigi_score_mid_; }
    uint8& luigi_score_hi() { return luigi_score_hi_; }
    uint8& mario_bonus_stars() { return mario_bonus_stars_; }
    uint8& luigi_bonus_stars() { return luigi_bonus_stars_; }
    uint16& overworld_sub_ypos() { return overworld_sub_ypos_; }
    uint8& sub_xpos() { return sub_xpos_; }
    uint8& walking_frame() { return walking_frame_; }
    uint8& sub_ypos() { return sub_ypos_; }
    uint8& turning_around_flag() { return turning_around_flag_; }
    uint8& override_walking_frames() { return override_walking_frames_; }
    uint8& cape_image() { return cape_image_; }
    uint8& current_pose() { return current_pose_; }
    uint8& slope_player_is_on1() { return slope_player_is_on1_; }
    uint8& spinjump_fireball_timer() { return spinjump_fireball_timer_; }
    uint8& wall_walk_status() { return wall_walk_status_; }
    uint8& pmeter() { return pmeter_; }
    uint8& anim_speed_index() { return anim_speed_index_; }
    uint16& cape_hitbox_x() { return cape_hitbox_x_; }
    uint16& cape_hitbox_y() { return cape_hitbox_y_; }
    uint8& sliding_on_ground() { return sliding_on_ground_; }
    uint8& slope_player_is_on2() { return slope_player_is_on2_; }
    uint8& on_ground_flag() { return on_ground_flag_; }
    uint8& facing_direction_on_net_door() { return facing_direction_on_net_door_; }
    uint8& current_layer_priority() { return current_layer_priority_; }
    uint8& can_jump_out_of_water() { return can_jump_out_of_water_; }
    uint8& freeze_player_flag() { return freeze_player_flag_; }
    uint8& facing_directionx2() { return facing_directionx2_; }
    uint8& cape_flying_phase() { return cape_flying_phase_; }
    uint8& cape_glide_index() { return cape_glide_index_; }
    uint8& furthest_cape_dive_stage() { return furthest_cape_dive_stage_; }
    uint8& spin_jump_flag() { return spin_jump_flag_; }
    uint16& relative_position_needed_to_scroll_screen() { return relative_position_needed_to_scroll_screen_; }
    uint8& carrying_something_flag1() { return carrying_something_flag1_; }
    uint8& carrying_something_flag2() { return carrying_something_flag2_; }
    uint8& anim_timer() { return anim_timer_; }
    uint16& on_tilting_platform_xpos() { return on_tilting_platform_xpos_; }
    uint16& on_tilting_platform_ypos() { return on_tilting_platform_ypos_; }
    uint8& disable_object_interaction_flag() { return disable_object_interaction_flag_; }
    uint8& riding_yoshi_flag() { return riding_yoshi_flag_; }
    uint8& relative_yposition_during_screen_shake() { return relative_yposition_during_screen_shake_; }
    uint8& star_kill_count() { return star_kill_count_; }

    // ----------------------------------------------------
    // Safe layout-independent helpers (replace pointer arithmetic)
    // ----------------------------------------------------
    uint16 xspeed_fixed() const {
        return static_cast<uint16>(sub_xspeed_ | (xspeed_ << 8));
    }
    void set_xspeed_fixed(uint16 v) {
        sub_xspeed_ = static_cast<uint8>(v);
        xspeed_ = static_cast<uint8>(v >> 8);
    }
    void add_xspeed_fixed(uint16 delta) {
        set_xspeed_fixed(static_cast<uint16>(xspeed_fixed() + delta));
    }

    uint16 collision_var8a_8b() const {
        return static_cast<uint16>(collision_var8a_ | (collision_var8b_ << 8));
    }
    void set_collision_var8a_8b(uint16 v) {
        collision_var8a_ = static_cast<uint8>(v);
        collision_var8b_ = static_cast<uint8>(v >> 8);
    }

    uint8& score_lo(int ch) { return ch ? luigi_score_lo_ : mario_score_lo_; }
    uint8& score_mid(int ch) { return ch ? luigi_score_mid_ : mario_score_mid_; }
    uint8& score_hi(int ch) { return ch ? luigi_score_hi_ : mario_score_hi_; }
    uint32 get_score(int ch) const {
        return ch ? (uint32(luigi_score_hi_) << 16 | uint32(luigi_score_mid_) << 8 | luigi_score_lo_)
                  : (uint32(mario_score_hi_) << 16 | uint32(mario_score_mid_) << 8 | mario_score_lo_);
    }
    void set_score(int ch, uint32 val) {
        score_hi(ch) = static_cast<uint8>(val >> 16);
        score_mid(ch) = static_cast<uint8>(val >> 8);
        score_lo(ch) = static_cast<uint8>(val);
    }
    void add_score(int ch, uint32 delta) {
        set_score(ch, get_score(ch) + delta);
    }

    uint8& bonus_stars(int ch) { return ch ? luigi_bonus_stars_ : mario_bonus_stars_; }
    uint16& overworld_speed_at(int byte_offset) { return byte_offset ? overworld_yspeed_ : overworld_xspeed_; }

    void Reset() {
        *this = Player_t{};
    }

    void ResetRange71to93() {
        current_state_ = 0;
        in_air_flag_ = 0;
        ducking_flag_ = 0;
        climbing_flag_ = 0;
        swimming_flag_ = 0;
        facing_direction_ = 0;
        blocked_flags_ = 0;
        hide_player_tile_flags_ = 0;
        sub_xspeed_ = 0;
        xspeed_ = 0;
        sub_yspeed_ = 0;
        yspeed_ = 0;
        on_screen_pos_x_ = 0;
        on_screen_pos_y_ = 0;
        timer_pipe_warping_ = 0;
        pipe_action_ = 0;
        collision_var8a_ = 0;
        collision_var8b_ = 0;
        collision_var8c_ = 0;
        ypos_in_block_ = 0;
        vdir_push_out_of_block_ = 0;
        xpos_in_block_ = 0;
        hdir_block_touched_ = 0;
    }

    void ResetRange13DAto1410() {
        sub_xpos_ = 0;
        walking_frame_ = 0;
        sub_ypos_ = 0;
        turning_around_flag_ = 0;
        override_walking_frames_ = 0;
        cape_image_ = 0;
        current_pose_ = 0;
        slope_player_is_on1_ = 0;
        spinjump_fireball_timer_ = 0;
        wall_walk_status_ = 0;
        pmeter_ = 0;
        anim_speed_index_ = 0;
        cape_hitbox_x_ = 0;
        cape_hitbox_y_ = 0;
        sliding_on_ground_ = 0;
        slope_player_is_on2_ = 0;
        on_ground_flag_ = 0;
        facing_direction_on_net_door_ = 0;
        current_layer_priority_ = 0;
        can_jump_out_of_water_ = 0;
        freeze_player_flag_ = 0;
        facing_directionx2_ = 0;
        cape_flying_phase_ = 0;
        cape_glide_index_ = 0;
        furthest_cape_dive_stage_ = 0;
        spin_jump_flag_ = 0;
    }

    void ResetRange1AtoD7() {
        ResetRange71to93();
        xpos_ = 0;
        ypos_ = 0;
        current_xpos_ = 0;
        current_ypos_ = 0;
    }

    void ResetRange13D7to1BA1() {
        overworld_sub_ypos_ = 0;
        ResetRange13DAto1410();
        relative_position_needed_to_scroll_screen_ = 0;
        carrying_something_flag1_ = 0;
        carrying_something_flag2_ = 0;
        anim_timer_ = 0;
        on_tilting_platform_xpos_ = 0;
        on_tilting_platform_ypos_ = 0;
        disable_object_interaction_flag_ = 0;
        riding_yoshi_flag_ = 0;
        relative_yposition_during_screen_shake_ = 0;
        star_kill_count_ = 0;
    }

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
