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
    using SpriteCallback = std::function<void(uint8 slot, uint8 sprite_id)>;
    using DamageCallback = std::function<void(uint8 powerup_before)>;

    static void SubscribeFrameUpdate(VoidCallback cb);
    static void SubscribeLevelLoad(VoidCallback cb);
    static void SubscribePlayerHurt(DamageCallback cb);
    static void SubscribePlayerDeath(VoidCallback cb);
    static void SubscribeSpriteInit(SpriteCallback cb);
    static void SubscribeSpriteClear(SpriteCallback cb);

    static void ClearAll();

    static void EmitFrameUpdate();
    static void EmitLevelLoad();
    static void EmitPlayerHurt(uint8 powerup_before);
    static void EmitPlayerDeath();
    static void EmitSpriteInit(uint8 slot, uint8 sprite_id);
    static void EmitSpriteClear(uint8 slot, uint8 sprite_id);
};
