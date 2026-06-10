#ifndef SMW_ENTITY_H_
#define SMW_ENTITY_H_

#include "types.h"
#include "sprite.h"

// Forward declaration of the original jump table (defined in smw_01.cpp)
extern void (*kSprStatus08SpriteNormalPtrs[201])(uint8 k);

// Base class for all entity types.
// Entities wrap a sprite slot (0-11) and provide virtual dispatch
// as a replacement for the C-style jump table.
class Entity {
public:
    uint8 slot; // The sprite slot index (0-11), same as the old 'k'

    Entity(uint8 k) : slot(k) {}
    virtual ~Entity() = default;

    // Called every frame when the sprite's current_status == 8 (normal/active).
    // Subclasses override this to implement custom AI.
    virtual void Update() {
        // Default: delegate to the original C jump table (legacy behavior)
        kSprStatus08SpriteNormalPtrs[Sprite(slot).spriteid()](slot);
    }
};

class KeyholeEntity : public Entity {
public:
    KeyholeEntity(uint8 k) : Entity(k) {}
    void Update() override;
};

// Factory function: returns a new Entity subclass for a given sprite ID,
// or nullptr to use the default (legacy) Entity behavior.
// Defined in entity.cpp. New enemy classes register here.
Entity* CreateEntityForSpriteId(uint8 sprite_id, uint8 slot);

// Global active entities array (one per sprite slot).
// Managed by the sprite lifecycle: allocated on Init, freed on death/empty.
extern Entity* active_entities[12];

// Static legacy entity instances (one per slot), used for non-migrated sprites.
extern Entity legacy_entities[12];

// Initializes all slots to legacy entities.
void InitActiveEntities();

#endif // SMW_ENTITY_H_
