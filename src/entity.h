#ifndef SMW_ENTITY_H_
#define SMW_ENTITY_H_

#include "types.h"
#include "sprite.h"
#include "collision.h"

// Forward declarations of the original sprite dispatch tables (defined in smw_01.cpp)
extern void (*kUnk_1817d[201])(uint8 k);
extern void (*kSprStatus08SpriteNormalPtrs[201])(uint8 k);

// Base class for all entity types.
// Entities wrap a sprite slot (0-11) backed by g_ram so memory layout and
// game behavior stay 100% identical to C while providing true OOP dispatch.
class Entity {
public:
    uint8 slot;              // Sprite slot index (0-11), same as the legacy 'k' (0xFF for dynamic)
    uint8 sprite_id;         // Sprite ID this entity instance was created for
    bool is_dynamic = false; // True when owned by EntityManager's std::vector<Entity*>
    bool pending_destroy = false;

    explicit Entity(uint8 k, uint8 id = 0xFF) : slot(k), sprite_id(id) {}
    virtual ~Entity() = default;

    // Convenience accessor for this entity's g_ram-backed Sprite state.
    Sprite sprite() const { return Sprite(slot); }

    // Mark a dynamic entity for safe removal at the end of the update step.
    void Destroy() { pending_destroy = true; }

    // Engine-agnostic AABB hitbox (for legacy slots 0..11 uses SMW clipping table).
    virtual Hitbox GetHitbox() const {
        if (is_dynamic || slot >= 12)
            return Hitbox{};
        CollInfo ci{};
        Hitbox::GetSpriteClippingA(slot, &ci);
        return Hitbox::FromCollInfoA(ci);
    }

    // Called once when the sprite enters status 01 (initialization) or is spawned dynamically.
    virtual void Init() {
        if (!is_dynamic && slot < 12)
            kUnk_1817d[Sprite(slot).spriteid()](slot);
    }

    // Called every frame when the sprite's current_status == 8 (normal/active) or dynamic.
    virtual void Update() {
        if (!is_dynamic && slot < 12)
            kSprStatus08SpriteNormalPtrs[Sprite(slot).spriteid()](slot);
    }

    // Called when the sprite slot is cleared/destroyed (status 00) or replaced.
    virtual void OnClear() {}
};

// -----------------------------------------------------------------------------
// Migrated Entity Subclasses (exact 1:1 behavior with original C routines)
// -----------------------------------------------------------------------------

class NakedKoopaEntity : public Entity {
public:
    NakedKoopaEntity(uint8 k, uint8 id) : Entity(k, id) {}
    void Init() override;
    void Update() override;
};

class GenericEnemyEntity : public Entity {
public:
    GenericEnemyEntity(uint8 k, uint8 id) : Entity(k, id) {}
    void Init() override;
    void Update() override;
};

class BobOmbEntity : public Entity {
public:
    explicit BobOmbEntity(uint8 k) : Entity(k, 0x0D) {}
    void Init() override;
    void Update() override;
};

class KeyholeEntity : public Entity {
public:
    explicit KeyholeEntity(uint8 k) : Entity(k, 0x0E) {}
    void Init() override;
    void Update() override;
};

class ParaGoombaEntity : public Entity {
public:
    explicit ParaGoombaEntity(uint8 k) : Entity(k, 0x10) {}
    void Init() override;
    void Update() override;
};

class BulletBillEntity : public Entity {
public:
    explicit BulletBillEntity(uint8 k) : Entity(k, 0x1C) {}
    void Init() override;
    void Update() override;
};

class LakituEntity : public Entity {
public:
    explicit LakituEntity(uint8 k) : Entity(k, 0x1E) {}
    void Init() override;
    void Update() override;
};

class ThwompEntity : public Entity {
public:
    explicit ThwompEntity(uint8 k) : Entity(k, 0x26) {}
    void Init() override;
    void Update() override;
};

class YoshiEntity : public Entity {
public:
    explicit YoshiEntity(uint8 k) : Entity(k, 0x35) {}
    void Init() override;
    void Update() override;
};

class PSwitchEntity : public Entity {
public:
    explicit PSwitchEntity(uint8 k) : Entity(k, 0x3E) {}
    void Init() override;
    void Update() override;
};

class GoalSphereEntity : public Entity {
public:
    explicit GoalSphereEntity(uint8 k) : Entity(k, 0x4A) {}
    void Init() override;
    void Update() override;
};

class PowerUpEntity : public Entity {
public:
    PowerUpEntity(uint8 k, uint8 id) : Entity(k, id) {}
    void Init() override;
    void Update() override;
};

class FeatherEntity : public Entity {
public:
    explicit FeatherEntity(uint8 k) : Entity(k, 0x77) {}
    void Init() override;
    void Update() override;
};

class KeyEntity : public Entity {
public:
    explicit KeyEntity(uint8 k) : Entity(k, 0x80) {}
    void Init() override;
    void Update() override;
};

// Factory function: returns a new Entity subclass for a given sprite ID,
// or nullptr to use the default (legacy) Entity behavior.
Entity* CreateEntityForSpriteId(uint8 sprite_id, uint8 slot);

// Generated fallback factory covering all remaining sprite IDs (0x00..0xC8).
Entity* CreateLegacyTableEntity(uint8 sprite_id, uint8 slot);

// Global active entities array (one per sprite slot).
extern Entity* active_entities[12];

// Static legacy entity instances (one per slot), used for non-migrated sprites.
extern Entity legacy_entities[12];

// Initializes all slots to legacy entities.
void InitActiveEntities();

// Clears the slot back to its static legacy entity (calling OnClear first).
void ResetEntitySlot(uint8 slot);

// Assigns the appropriate Entity subclass (or legacy fallback) for slot/sprite_id.
void AssignEntityForSlot(uint8 slot, uint8 sprite_id);

#endif // SMW_ENTITY_H_
