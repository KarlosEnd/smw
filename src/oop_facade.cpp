#include "common_rtl.h"
#include "funcs.h"
#include "variables.h"
#include "smw_rtl.h"
#include "game.h"
#include "player.h"
#include "sprite.h"
#include "overworld.h"
#include "level.h"
#include "misc_state.h"

// -----------------------------------------------------------------------------
// Game facade
// -----------------------------------------------------------------------------
GameMode Game::CurrentMode() {
    return static_cast<GameMode>(misc.game_mode());
}

void Game::SetMode(GameMode mode) {
    misc.game_mode() = static_cast<uint8>(mode);
}

void Game::ProcessMode() {
    InitAndMainLoop_ProcessGameMode();
}

void Game::RunOneFrame() {
    SmwRunOneFrameOfGame();
}

void Game::PollInputs() {
    PollJoypadInputs();
}

// -----------------------------------------------------------------------------
// Player_t methods
// -----------------------------------------------------------------------------
void Player_t::UpdateState() {
    GameMode14_InLevel_HandlePlayerState();
}

void Player_t::HandlePhysics() {
    HandlePlayerPhysics();
}

void Player_t::CheckPitFall() {
    PlayerState00_CheckPlayerPitFall();
}

void Player_t::HandleEndOfLevel() {
    PlayerState00_HandleEndOfLevel();
}

void Player_t::HandleLRScrolling() {
    PlayerState00_HandleLRScrolling();
}

void Player_t::ResetLevelCollision() {
    ResetPlayerLevelCollisionRAM();
}

void Player_t::Hurt() {
    DamagePlayer_Hurt();
}

void Player_t::Kill() {
    DamagePlayer_Kill();
}

void Player_t::KillAndDisableButtons() {
    DamagePlayer_KillAndDisableButtons();
}

void Player_t::SetHurtAnimationTimer(uint8 a) {
    DamagePlayer_SetHurtAnimationTimer(a);
}

PlayerData Player_t::CaptureNative() const {
    PlayerData d;
    Player_t& self = const_cast<Player_t&>(*this);
    d.current_power_up = self.current_power_up();
    d.current_state = self.current_state();
    d.in_air_flag = self.in_air_flag();
    d.ducking_flag = self.ducking_flag();
    d.climbing_flag = self.climbing_flag();
    d.swimming_flag = self.swimming_flag();
    d.facing_direction = self.facing_direction();
    d.blocked_flags = self.blocked_flags();

    d.xpos = self.xpos();
    d.ypos = self.ypos();
    d.sub_xpos = self.sub_xpos();
    d.sub_ypos = self.sub_ypos();
    d.xspeed = self.xspeed();
    d.yspeed = self.yspeed();
    d.sub_xspeed = self.sub_xspeed();
    d.sub_yspeed = self.sub_yspeed();

    d.current_character = self.current_character();
    d.lives = self.current_life_count();
    d.coins = self.current_coin_count();
    d.item_box = self.current_item_box();
    d.score_mario = static_cast<uint32>(self.mario_score_lo()) |
                    (static_cast<uint32>(self.mario_score_mid()) << 8) |
                    (static_cast<uint32>(self.mario_score_hi()) << 16);
    d.score_luigi = static_cast<uint32>(self.luigi_score_lo()) |
                    (static_cast<uint32>(self.luigi_score_mid()) << 8) |
                    (static_cast<uint32>(self.luigi_score_hi()) << 16);

    d.pmeter = self.pmeter();
    d.spin_jump_flag = self.spin_jump_flag();
    d.sliding_on_ground = self.sliding_on_ground();
    d.on_ground_flag = self.on_ground_flag();
    d.carrying_something = self.carrying_something_flag1();
    d.riding_yoshi_flag = self.riding_yoshi_flag();
    d.cape_flying_phase = self.cape_flying_phase();
    d.cape_glide_index = self.cape_glide_index();
    d.current_pose = self.current_pose();
    d.anim_timer = self.anim_timer();
    d.walking_frame = self.walking_frame();
    d.star_kill_count = self.star_kill_count();
    d.freeze_player_flag = self.freeze_player_flag();
    return d;
}

void Player_t::ApplyNative(const PlayerData& d) {
    current_power_up() = d.current_power_up;
    current_state() = d.current_state;
    in_air_flag() = d.in_air_flag;
    ducking_flag() = d.ducking_flag;
    climbing_flag() = d.climbing_flag;
    swimming_flag() = d.swimming_flag;
    facing_direction() = d.facing_direction;
    blocked_flags() = d.blocked_flags;

    xpos() = d.xpos;
    ypos() = d.ypos;
    sub_xpos() = d.sub_xpos;
    sub_ypos() = d.sub_ypos;
    xspeed() = d.xspeed;
    yspeed() = d.yspeed;
    sub_xspeed() = d.sub_xspeed;
    sub_yspeed() = d.sub_yspeed;

    current_character() = d.current_character;
    current_life_count() = d.lives;
    current_coin_count() = d.coins;
    current_item_box() = d.item_box;
    mario_score_lo() = static_cast<uint8>(d.score_mario & 0xFF);
    mario_score_mid() = static_cast<uint8>((d.score_mario >> 8) & 0xFF);
    mario_score_hi() = static_cast<uint8>((d.score_mario >> 16) & 0xFF);
    luigi_score_lo() = static_cast<uint8>(d.score_luigi & 0xFF);
    luigi_score_mid() = static_cast<uint8>((d.score_luigi >> 8) & 0xFF);
    luigi_score_hi() = static_cast<uint8>((d.score_luigi >> 16) & 0xFF);

    pmeter() = d.pmeter;
    spin_jump_flag() = d.spin_jump_flag;
    sliding_on_ground() = d.sliding_on_ground;
    on_ground_flag() = d.on_ground_flag;
    carrying_something_flag1() = d.carrying_something;
    riding_yoshi_flag() = d.riding_yoshi_flag;
    cape_flying_phase() = d.cape_flying_phase;
    cape_glide_index() = d.cape_glide_index;
    current_pose() = d.current_pose;
    anim_timer() = d.anim_timer;
    walking_frame() = d.walking_frame;
    star_kill_count() = d.star_kill_count;
    freeze_player_flag() = d.freeze_player_flag;
}

Hitbox Player_t::GetHitbox() const {
    CollInfo ci{};
    Hitbox::GetMarioClipping(&ci);
    return Hitbox::FromCollInfoB(ci);
}

// -----------------------------------------------------------------------------
// Sprite methods
// -----------------------------------------------------------------------------
void Sprite::add_xpos(uint16 x) {
    AddHiLo(&xpos_hi(), &xpos_lo(), x);
}

void Sprite::add_ypos(uint16 y) {
    AddHiLo(&ypos_hi(), &ypos_lo(), y);
}

void Sprite::add_xypos(uint16 x, uint16 y) {
    AddHiLo(&xpos_hi(), &xpos_lo(), x);
    AddHiLo(&ypos_hi(), &ypos_lo(), y);
}

// -----------------------------------------------------------------------------
// Overworld_t methods
// -----------------------------------------------------------------------------
void Overworld_t::UpdateProcess() {
    HandleCurrentOverworldProcess();
}

void Overworld_t::SwitchBetweenSubmaps() {
    OwProcess0A_SwitchBetweenSubmaps();
}

void Overworld_t::ActivateEvents() {
    OwProcess01_ActivateEvents();
}

void Overworld_t::ProcessSprite(uint8 k) {
    ProcessOverworldSprites(k);
}

// -----------------------------------------------------------------------------
// LevelLoader_t methods
// -----------------------------------------------------------------------------
void LevelLoader_t::ProcessExtendedObject() {
    ProcessExtendedObjects();
}

void LevelLoader_t::ProcessTilesetObject() {
    ProcessStandardAndTilesetSpecificObjects();
}

void LevelLoader_t::GenerateTile() {
    ::GenerateTile();
}
