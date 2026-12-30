#pragma once

#include <functional>
#include <vector>
#include "types.h"

// Lightweight C++ Event/Message bus designed as the foundation for a future
// modloader / Lua scripting layer.
// When no listeners are subscribed, each Emit* call is a single empty() check
// with zero overhead and zero change to original SMW behavior.
struct EventSystem {
    using VoidCallback = std::function<void()>;
    using SpriteCallback = std::function<void(int32 slot, uint8 sprite_id)>;
    using DamageCallback = std::function<void(uint8 powerup_before)>;
    using JumpCallback = std::function<void(bool is_spin_jump)>;
    using LevelCompleteCallback = std::function<void(uint8 exit_action)>;

    static void SubscribeFrameUpdate(VoidCallback cb);
    static void SubscribeLevelLoad(VoidCallback cb);
    static void SubscribeLevelComplete(LevelCompleteCallback cb);
    static void SubscribePlayerJump(JumpCallback cb);
    static void SubscribePlayerHurt(DamageCallback cb);
    static void SubscribePlayerDeath(VoidCallback cb);
    static void SubscribeSpriteInit(SpriteCallback cb);
    static void SubscribeSpriteClear(SpriteCallback cb);
    static void SubscribeEnemyStomp(SpriteCallback cb);
    static void SubscribeItemCollected(SpriteCallback cb);

    // Nuevos eventos para mods
    static void SubscribeSpriteSpawned(SpriteCallback cb);
    static void SubscribeSpriteDestroyed(SpriteCallback cb);
    static void SubscribePlayerPowerupChanged(VoidCallback cb);

    static void ClearAll();

    static void EmitFrameUpdate();
    static void EmitLevelLoad();
    static void EmitLevelComplete(uint8 exit_action);
    static void EmitPlayerJump(bool is_spin_jump);
    static void EmitPlayerHurt(uint8 powerup_before);
    static void EmitPlayerDeath();
    static void EmitSpriteInit(int32 slot, uint8 sprite_id);
    static void EmitSpriteClear(int32 slot, uint8 sprite_id);
    static void EmitEnemyStomp(int32 slot, uint8 sprite_id);
    static void EmitItemCollected(int32 slot, uint8 sprite_id);

    // Nuevos emits
    static void EmitSpriteSpawned(int32 slot, uint8 sprite_id);
    static void EmitSpriteDestroyed(int32 slot, uint8 sprite_id);
    static void EmitPlayerPowerupChanged();
};
