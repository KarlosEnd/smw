#include "event_system.h"

namespace {
    std::vector<EventSystem::VoidCallback> g_on_frame_update;
    std::vector<EventSystem::VoidCallback> g_on_level_load;
    std::vector<EventSystem::LevelCompleteCallback> g_on_level_complete;
    std::vector<EventSystem::JumpCallback> g_on_player_jump;
    std::vector<EventSystem::DamageCallback> g_on_player_hurt;
    std::vector<EventSystem::VoidCallback> g_on_player_death;
    std::vector<EventSystem::SpriteCallback> g_on_sprite_init;
    std::vector<EventSystem::SpriteCallback> g_on_sprite_clear;
    std::vector<EventSystem::SpriteCallback> g_on_enemy_stomp;
    std::vector<EventSystem::SpriteCallback> g_on_item_collected;
    std::vector<EventSystem::SpriteCallback> g_on_sprite_spawned;
    std::vector<EventSystem::SpriteCallback> g_on_sprite_destroyed;
    std::vector<EventSystem::VoidCallback> g_on_player_powerup_changed;
}

void EventSystem::SubscribeFrameUpdate(VoidCallback cb)             { g_on_frame_update.push_back(std::move(cb)); }
void EventSystem::SubscribeLevelLoad(VoidCallback cb)               { g_on_level_load.push_back(std::move(cb)); }
void EventSystem::SubscribeLevelComplete(LevelCompleteCallback cb)  { g_on_level_complete.push_back(std::move(cb)); }
void EventSystem::SubscribePlayerJump(JumpCallback cb)              { g_on_player_jump.push_back(std::move(cb)); }
void EventSystem::SubscribePlayerHurt(DamageCallback cb)            { g_on_player_hurt.push_back(std::move(cb)); }
void EventSystem::SubscribePlayerDeath(VoidCallback cb)             { g_on_player_death.push_back(std::move(cb)); }
void EventSystem::SubscribeSpriteInit(SpriteCallback cb)            { g_on_sprite_init.push_back(std::move(cb)); }
void EventSystem::SubscribeSpriteClear(SpriteCallback cb)           { g_on_sprite_clear.push_back(std::move(cb)); }
void EventSystem::SubscribeEnemyStomp(SpriteCallback cb)            { g_on_enemy_stomp.push_back(std::move(cb)); }
void EventSystem::SubscribeItemCollected(SpriteCallback cb)         { g_on_item_collected.push_back(std::move(cb)); }
void EventSystem::SubscribeSpriteSpawned(SpriteCallback cb)           { g_on_sprite_spawned.push_back(std::move(cb)); }
void EventSystem::SubscribeSpriteDestroyed(SpriteCallback cb)         { g_on_sprite_destroyed.push_back(std::move(cb)); }
void EventSystem::SubscribePlayerPowerupChanged(VoidCallback cb)      { g_on_player_powerup_changed.push_back(std::move(cb)); }

void EventSystem::ClearAll() {
    g_on_frame_update.clear();
    g_on_level_load.clear();
    g_on_level_complete.clear();
    g_on_player_jump.clear();
    g_on_player_hurt.clear();
    g_on_player_death.clear();
    g_on_sprite_init.clear();
    g_on_sprite_clear.clear();
    g_on_enemy_stomp.clear();
    g_on_item_collected.clear();
    g_on_sprite_spawned.clear();
    g_on_sprite_destroyed.clear();
    g_on_player_powerup_changed.clear();
}

void EventSystem::EmitFrameUpdate() {
    if (g_on_frame_update.empty()) return;
    for (auto& cb : g_on_frame_update) cb();
}

void EventSystem::EmitLevelLoad() {
    if (g_on_level_load.empty()) return;
    for (auto& cb : g_on_level_load) cb();
}

void EventSystem::EmitLevelComplete(uint8 exit_action) {
    if (g_on_level_complete.empty()) return;
    for (auto& cb : g_on_level_complete) cb(exit_action);
}

void EventSystem::EmitPlayerJump(bool is_spin_jump) {
    if (g_on_player_jump.empty()) return;
    for (auto& cb : g_on_player_jump) cb(is_spin_jump);
}

void EventSystem::EmitPlayerHurt(uint8 powerup_before) {
    if (g_on_player_hurt.empty()) return;
    for (auto& cb : g_on_player_hurt) cb(powerup_before);
}

void EventSystem::EmitPlayerDeath() {
    if (g_on_player_death.empty()) return;
    for (auto& cb : g_on_player_death) cb();
}

void EventSystem::EmitSpriteInit(int32 slot, uint8 sprite_id) {
    if (g_on_sprite_init.empty()) return;
    for (auto& cb : g_on_sprite_init) cb(slot, sprite_id);
}

void EventSystem::EmitSpriteClear(int32 slot, uint8 sprite_id) {
    if (g_on_sprite_clear.empty()) return;
    for (auto& cb : g_on_sprite_clear) cb(slot, sprite_id);
}

void EventSystem::EmitEnemyStomp(int32 slot, uint8 sprite_id) {
    if (g_on_enemy_stomp.empty()) return;
    for (auto& cb : g_on_enemy_stomp) cb(slot, sprite_id);
}

void EventSystem::EmitItemCollected(int32 slot, uint8 sprite_id) {
    if (g_on_item_collected.empty()) return;
    for (auto& cb : g_on_item_collected) cb(slot, sprite_id);
}

void EventSystem::EmitSpriteSpawned(int32 slot, uint8 sprite_id) {
    if (g_on_sprite_spawned.empty()) return;
    for (auto& cb : g_on_sprite_spawned) cb(slot, sprite_id);
}

void EventSystem::EmitSpriteDestroyed(int32 slot, uint8 sprite_id) {
    if (g_on_sprite_destroyed.empty()) return;
    for (auto& cb : g_on_sprite_destroyed) cb(slot, sprite_id);
}

void EventSystem::EmitPlayerPowerupChanged() {
    if (g_on_player_powerup_changed.empty()) return;
    for (auto& cb : g_on_player_powerup_changed) cb();
}
