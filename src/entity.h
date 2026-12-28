#ifndef SMW_ENTITY_H_
#define SMW_ENTITY_H_

#include <memory>
#include <string>
#include <unordered_map>
#include "types.h"
#include "sprite.h"
#include "collision.h"
#include "mirror.h"
#include "render_manager.h"

// Forward declarations of the original sprite dispatch tables (defined in smw_01.cpp)
extern void (*kUnk_1817d[201])(uint8 k);
extern void (*kSprStatus08SpriteNormalPtrs[201])(uint8 k);

// Reusable built-in SMW behavior flags for dynamic entities (Etapa B).
enum EntityBehaviorFlags : uint32 {
    kBehavior_None         = 0,
    kBehavior_Gravity      = 1u << 0,
    kBehavior_SolidTerrain = 1u << 1, // Real Map16 floor / ceiling / wall collision
    kBehavior_WalkPatrol   = 1u << 2, // Keeps horizontal walking speed & auto-flips sprite
    kBehavior_TurnOnWall   = 1u << 3, // Reverses vx on hitting a real Map16 wall
    kBehavior_TurnOnLedge  = 1u << 4, // Reverses vx at ledges (like Red Koopa)
    kBehavior_Stompable    = 1u << 5, // Mario bounces on top, SFX stomp, calls OnStomp()
    kBehavior_HurtsPlayer      = 1u << 6, // Calls player.Hurt() on side/bottom overlap
    kBehavior_StarKillable     = 1u << 7, // Destroyed when touched during Star power
    kBehavior_FireballKillable = 1u << 8, // Hit by player fireballs (ExtSprite 0x05)
    kBehavior_ShellKillable    = 1u << 9, // Hit by kicked/moving shells (status 9/10)
};

// Base class for all entity types.
// Entities wrap a sprite slot (0-11) backed by g_ram so memory layout and
// game behavior stay 100% identical to C while providing true OOP dispatch.
class Entity {
public:
    uint8 slot;              // Sprite slot index (0-11), same as the legacy 'k' (0xFF for dynamic)
    uint8 sprite_id;         // Sprite ID this entity instance was created for
    int32 dynamic_id = 0;    // Unique monotonic ID assigned by EntityManager (0 for legacy)
    bool is_dynamic = false; // True when owned by EntityManager's std::vector<Entity*>
    bool pending_destroy = false;
    bool persistent = true;  // True = do not auto-despawn/reset when leaving screen

    // Native PC-side transform/physics/visual state for dynamic (non-g_ram) entities.
    std::string type_name;
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    float width = 16.0f;
    float height = 16.0f;
    bool use_physics = true;
    bool use_gravity = false;
    float gravity = 0.25f;
    uint32 behaviors = kBehavior_None;
    bool on_ground = false;
    bool hit_wall = false;
    bool hit_ceiling = false;
    std::string texture_id;
    int32 draw_layer = 110;
    bool flip_x = false;
    bool flip_y = false;
    uint8 opacity = 255;
    std::unordered_map<std::string, double> props;

    explicit Entity(uint8 k, uint8 id = 0xFF) : slot(k), sprite_id(id) {}
    virtual ~Entity() = default;

    // Convenience accessor for this entity's g_ram-backed Sprite state.
    Sprite sprite() const { return Sprite(slot); }

    // Mark a dynamic entity for safe removal at the end of the update step.
    void Destroy() { pending_destroy = true; }

    // Engine-agnostic AABB hitbox (for legacy slots uses SMW clipping table;
    // for dynamic entities uses native x/y/width/height).
    virtual Hitbox GetHitbox() const {
        if (is_dynamic || slot >= SpritePool::Count()) {
            return Hitbox{
                static_cast<int32>(x),
                static_cast<int32>(y),
                static_cast<int32>(width),
                static_cast<int32>(height)
            };
        }
        CollInfo ci{};
        Hitbox::GetSpriteClippingA(slot, &ci);
        return Hitbox::FromCollInfoA(ci);
    }

    // Called once when the sprite enters status 01 (initialization) or is spawned dynamically.
    virtual void Init() {
        if (!is_dynamic && slot < SpritePool::Count())
            kUnk_1817d[Sprite(slot).spriteid()](slot);
    }

    // Called every frame when the sprite's current_status == 8 (normal/active) or dynamic.
    virtual void Update() {
        if (!is_dynamic && slot < SpritePool::Count())
            kSprStatus08SpriteNormalPtrs[Sprite(slot).spriteid()](slot);
    }

    // Called every frame for dynamic entities that have a texture_id assigned.
    virtual void Draw() {
        if (!is_dynamic || texture_id.empty())
            return;
        SpriteDrawCmd cmd;
        cmd.texture_id = texture_id;
        cmd.x = static_cast<int32>(x) - static_cast<int32>(mirror.current_layer1_xpos());
        cmd.y = static_cast<int32>(y) - static_cast<int32>(mirror.current_layer1_ypos());
        cmd.w = static_cast<int32>(width);
        cmd.h = static_cast<int32>(height);
        cmd.layer = draw_layer;
        cmd.flip_x = flip_x;
        cmd.flip_y = flip_y;
        cmd.opacity = opacity;
        RenderManager::SubmitSpriteOverlay(cmd);
    }

    // Called when a dynamic entity's hitbox overlaps the player's hitbox.
    virtual void OnPlayerCollide() {}

    // Called when Mario stomps a kBehavior_Stompable dynamic entity.
    // Return true to suppress default destroy behavior.
    virtual bool OnStomp() { return false; }

    // Called when hit by a player fireball / kicked shell (return true to suppress default destroy).
    virtual bool OnFireballHit() { return false; }
    virtual bool OnShellHit() { return false; }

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

// Global active entities pool (one per dynamic sprite slot).
extern std::vector<Entity*> active_entities;

// Pointer-stable legacy entity instances (one per slot), used for non-migrated sprites.
extern std::vector<std::unique_ptr<Entity>> legacy_entities;

// Initializes the dynamic sprite pool and active entities.
void InitActiveEntities();

// Clears the slot back to its static legacy entity (calling OnClear first).
void ResetEntitySlot(uint8 slot);

// Assigns the appropriate Entity subclass (or legacy fallback) for slot/sprite_id.
void AssignEntityForSlot(uint8 slot, uint8 sprite_id);

#endif // SMW_ENTITY_H_
