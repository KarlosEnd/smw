#include "event_system.h"

namespace {
    std::vector<EventSystem::VoidCallback> g_on_frame_update;
    std::vector<EventSystem::VoidCallback> g_on_level_load;
    std::vector<EventSystem::DamageCallback> g_on_player_hurt;
    std::vector<EventSystem::VoidCallback> g_on_player_death;
    std::vector<EventSystem::SpriteCallback> g_on_sprite_init;
    std::vector<EventSystem::SpriteCallback> g_on_sprite_clear;
}

void EventSystem::SubscribeFrameUpdate(VoidCallback cb)  { g_on_frame_update.push_back(std::move(cb)); }
void EventSystem::SubscribeLevelLoad(VoidCallback cb)    { g_on_level_load.push_back(std::move(cb)); }
void EventSystem::SubscribePlayerHurt(DamageCallback cb) { g_on_player_hurt.push_back(std::move(cb)); }
void EventSystem::SubscribePlayerDeath(VoidCallback cb)  { g_on_player_death.push_back(std::move(cb)); }
void EventSystem::SubscribeSpriteInit(SpriteCallback cb) { g_on_sprite_init.push_back(std::move(cb)); }
void EventSystem::SubscribeSpriteClear(SpriteCallback cb){ g_on_sprite_clear.push_back(std::move(cb)); }

void EventSystem::ClearAll() {
    g_on_frame_update.clear();
    g_on_level_load.clear();
    g_on_player_hurt.clear();
    g_on_player_death.clear();
    g_on_sprite_init.clear();
    g_on_sprite_clear.clear();
}

void EventSystem::EmitFrameUpdate() {
    if (g_on_frame_update.empty()) return;
    for (auto& cb : g_on_frame_update) cb();
}

void EventSystem::EmitLevelLoad() {
    if (g_on_level_load.empty()) return;
    for (auto& cb : g_on_level_load) cb();
}

void EventSystem::EmitPlayerHurt(uint8 powerup_before) {
    if (g_on_player_hurt.empty()) return;
    for (auto& cb : g_on_player_hurt) cb(powerup_before);
}

void EventSystem::EmitPlayerDeath() {
    if (g_on_player_death.empty()) return;
    for (auto& cb : g_on_player_death) cb();
}

void EventSystem::EmitSpriteInit(uint8 slot, uint8 sprite_id) {
    if (g_on_sprite_init.empty()) return;
    for (auto& cb : g_on_sprite_init) cb(slot, sprite_id);
}

void EventSystem::EmitSpriteClear(uint8 slot, uint8 sprite_id) {
    if (g_on_sprite_clear.empty()) return;
    for (auto& cb : g_on_sprite_clear) cb(slot, sprite_id);
}
