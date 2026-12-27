#include "common_rtl.h"
#include "entity.h"
#include "funcs.h"

// One entity pointer per sprite slot.
Entity* active_entities[12] = {};

// Default entity instance used for all legacy (non-migrated) sprites.
// This avoids heap allocation: all legacy sprites share a single static
// Entity per slot that just calls the original C jump table.
Entity legacy_entities[12] = {
    Entity(0), Entity(1), Entity(2), Entity(3),
    Entity(4), Entity(5), Entity(6), Entity(7),
    Entity(8), Entity(9), Entity(10), Entity(11)
};

void InitActiveEntities() {
    for (int i = 0; i < 12; i++) {
        if (active_entities[i] && active_entities[i] != &legacy_entities[i])
            delete active_entities[i];
        active_entities[i] = &legacy_entities[i];
    }
}

void KeyholeEntity::Update() {
    Spr00E_Keyhole(slot);
}

Entity* CreateEntityForSpriteId(uint8 sprite_id, uint8 slot) {
    if (sprite_id == 0x0E) {
        return new KeyholeEntity(slot);
    }
    // Default: return nullptr to signal "use legacy entity"
    return nullptr;
}
