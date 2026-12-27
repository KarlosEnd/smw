#pragma once

#include <functional>
#include "types.h"

class Entity;

// Dynamic sprite/entity factory registry for modding.
// Checked before the built-in Entity subclasses in CreateEntityForSpriteId(),
// allowing mods to register new enemies or override existing sprite IDs cleanly.
struct SpriteRegistry {
    using EntityFactory = std::function<Entity*(uint8 sprite_id, uint8 slot)>;

    static void Register(uint8 sprite_id, EntityFactory factory);
    static void Unregister(uint8 sprite_id);
    static void Clear();
    static Entity* Create(uint8 sprite_id, uint8 slot);
};
