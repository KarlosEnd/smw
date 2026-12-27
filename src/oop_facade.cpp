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
