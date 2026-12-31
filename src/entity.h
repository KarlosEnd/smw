#ifndef SMW_ENTITY_H_
#define SMW_ENTITY_H_

#include "collision.h"
#include "mirror.h"
#include "render_manager.h"
#include "sprite.h"
#include "types.h"
#include <memory>
#include <string>
#include <unordered_map>

// Forward declarations of the original sprite dispatch tables (defined in
// smw_01.cpp)
extern void (*kUnk_1817d[201])(int32 k);
extern void (*kSprStatus08SpriteNormalPtrs[201])(int32 k);

// Variables globales de scratch RAM del bucle de sprites (definidas en entity.cpp).
// Necesarias para ejecutar rutinas de colisión vanilla fuera del contexto
// normal de ProcessNormalSprites().
extern int32 g_spr_current_slotid_i32;
extern int32 g_spr_second_tracked_sprite_index_i32;

// Reusable built-in SMW behavior flags for dynamic entities (Etapa B).
enum EntityBehaviorFlags : uint32 {
  kBehavior_None = 0,
  kBehavior_Gravity = 1u << 0,
  kBehavior_SolidTerrain = 1u
                           << 1, // Real Map16 floor / ceiling / wall collision
  kBehavior_WalkPatrol =
      1u << 2, // Keeps horizontal walking speed & auto-flips sprite
  kBehavior_TurnOnWall = 1u << 3,  // Reverses vx on hitting a real Map16 wall
  kBehavior_TurnOnLedge = 1u << 4, // Reverses vx at ledges (like Red Koopa)
  kBehavior_Stompable =
      1u << 5, // Mario bounces on top, SFX stomp, calls OnStomp()
  kBehavior_HurtsPlayer = 1u << 6, // Calls player.Hurt() on side/bottom overlap
  kBehavior_StarKillable = 1u << 7, // Destroyed when touched during Star power
  kBehavior_FireballKillable = 1u
                               << 8, // Hit by player fireballs (ExtSprite 0x05)
  kBehavior_ShellKillable = 1u
                            << 9, // Hit by kicked/moving shells (status 9/10)
  kBehavior_Carryable = 1u
                        << 10, // Player can pick up and carry this entity
};

// Base class for all entity types.
// Entities wrap a sprite slot (0-11) backed by g_ram so memory layout and
// game behavior stay 100% identical to C while providing true OOP dispatch.
class Entity {
public:
  int32 slot; // Dynamic sprite slot index (0..N), -1 for non-legacy dynamic
              // entities
  uint8 sprite_id; // Sprite ID this entity instance was created for
  int32 dynamic_id =
      0; // Unique monotonic ID assigned by EntityManager (0 for legacy)
  bool is_dynamic =
      false; // True when owned by EntityManager's std::vector<Entity*>
  bool pending_destroy = false;
  bool persistent =
      true; // True = do not auto-despawn/reset when leaving screen

  // Native PC-side transform/physics/visual state for dynamic (non-g_ram)
  // entities.
  std::string type_name;
  float x = 0.0f;
  float y = 0.0f;
  float vx = 0.0f;
  float vy = 0.0f;
  float width = 16.0f;
  float height = 16.0f;
  // Custom hitbox for collision detection. When hitbox_w/hitbox_h are > 0,
  // GetHitbox() uses them instead of width/height. Offsets are relative to
  // the entity's x/y position. This allows mods to create sprites of any size
  // (e.g. 32x32 Bowser, 8x8 coins) without being limited to 16x16.
  float hitbox_w = 0.0f;   // 0 = use width
  float hitbox_h = 0.0f;   // 0 = use height
  float hitbox_ox = 0.0f;  // X offset from entity position
  float hitbox_oy = 0.0f;  // Y offset from entity position
  bool use_physics = true;
  bool use_gravity = false;
  float gravity = 0.25f;
  uint32 behaviors = kBehavior_None;
  bool on_ground = false;
  bool hit_wall = false;
  bool hit_ceiling = false;
  bool is_carried = false;   // Player is carrying this entity (like a shell)
  bool is_kicked = false;    // Entity is flying as a kicked shell
  bool is_stunned = false;   // Entity was stomped, sitting on ground waiting to be picked up
  int32 kick_grace = 0;      // Frames of post-kick/release damage grace (SMW 154C)
  std::string texture_id;
  int32 draw_layer = 110;
  bool flip_x = false;
  bool flip_y = false;
  uint8 opacity = 255;
  std::unordered_map<std::string, double> props;

  explicit Entity(int32 k, uint8 id = 0xFF) : slot(k), sprite_id(id) {}
  virtual ~Entity() = default;

  // Convenience accessor for this entity's g_ram-backed Sprite state.
  Sprite sprite() const { return Sprite(slot); }

  // Mark a dynamic entity for safe removal at the end of the update step.
  void Destroy() { pending_destroy = true; }

  // Engine-agnostic AABB hitbox (for legacy slots uses SMW clipping table;
  // for dynamic entities uses native x/y/width/height, or custom hitbox
  // dimensions if hitbox_w/hitbox_h are set > 0).
  virtual Hitbox GetHitbox() const {
    if (is_dynamic || slot >= SpritePool::Count()) {
      float hw = hitbox_w > 0.0f ? hitbox_w : width;
      float hh = hitbox_h > 0.0f ? hitbox_h : height;
      float hx = x + hitbox_ox;
      float hy = y + hitbox_oy;
      return Hitbox{static_cast<int32>(hx), static_cast<int32>(hy),
                    static_cast<int32>(hw), static_cast<int32>(hh)};
    }
    CollInfo ci{};
    Hitbox::GetSpriteClippingA(slot, &ci);
    return Hitbox::FromCollInfoA(ci);
  }

  // Called once when the sprite enters status 01 (initialization) or is spawned
  // dynamically.
  virtual void Init() {
    if (!is_dynamic && slot < SpritePool::Count())
      kUnk_1817d[Sprite(slot).spriteid()](slot);
  }

  // Called every frame when the sprite's current_status == 8 (normal/active) or
  // dynamic.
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
    cmd.x = static_cast<int32>(x) -
            static_cast<int32>(mirror.current_layer1_xpos());
    cmd.y = static_cast<int32>(y) -
            static_cast<int32>(mirror.current_layer1_ypos());
    cmd.w = static_cast<int32>(width);
    cmd.h = static_cast<int32>(height);
    cmd.layer = draw_layer;
    cmd.flip_x = flip_x;
    cmd.flip_y = flip_y;
    cmd.opacity = opacity;
    if (slot >= 0 && static_cast<size_t>(slot) < SpritePool::Count()) {
      cmd.ppu_priority = (Sprite(slot).table1632() != 0) ? 1 : 2;
    }
    RenderManager::SubmitSpriteOverlay(cmd);
  }

  // Sincroniza Entity (float x/y/vx/vy) -> Sprite(slot) (int fijo + subpixel),
  // para poder usar las funciones originales de SMW
  // (HandleNormalSpriteGravity, HandleNormalSpriteLevelCollision, etc.).
  void SyncToSlot();

  // Sincroniza Sprite(slot) -> Entity (float x/y/vx/vy) después de usar
  // las funciones originales de SMW.
  void SyncFromSlot();

  // Called when a dynamic entity's hitbox overlaps the player's hitbox.
  virtual void OnPlayerCollide() {}

  // Called when a dynamic entity's hitbox overlaps another entity
  // (legacy sprite slot or another dynamic entity).
  // other_slot: sprite slot index if legacy, or 0xFF if dynamic.
  // other_sprite_id: sprite id of the other entity.
  // other_is_dynamic: true if the other is a dynamic Entity, false if legacy slot.
  virtual void OnEntityCollide(int32 other_slot, uint8 other_sprite_id, bool other_is_dynamic) {}

  // Called when Mario stomps a kBehavior_Stompable dynamic entity.
  // Return true to suppress default destroy behavior.
  virtual bool OnStomp() { return false; }

  // Called when hit by a player fireball / kicked shell (return true to
  // suppress default destroy).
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
  NakedKoopaEntity(int32 k, uint8 id) : Entity(k, id) {}
  void Init() override;
  void Update() override;
};

class GenericEnemyEntity : public Entity {
public:
  GenericEnemyEntity(int32 k, uint8 id) : Entity(k, id) {}
  void Init() override;
  void Update() override;
};

class BobOmbEntity : public Entity {
public:
  explicit BobOmbEntity(int32 k) : Entity(k, 0x0D) {}
  void Init() override;
  void Update() override;
};

class KeyholeEntity : public Entity {
public:
  explicit KeyholeEntity(int32 k) : Entity(k, 0x0E) {}
  void Init() override;
  void Update() override;
};

class ParaGoombaEntity : public Entity {
public:
  explicit ParaGoombaEntity(int32 k) : Entity(k, 0x10) {}
  void Init() override;
  void Update() override;
};

class BulletBillEntity : public Entity {
public:
  explicit BulletBillEntity(int32 k) : Entity(k, 0x1C) {}
  void Init() override;
  void Update() override;
};

class LakituEntity : public Entity {
public:
  explicit LakituEntity(int32 k) : Entity(k, 0x1E) {}
  void Init() override;
  void Update() override;
};

class ThwompEntity : public Entity {
public:
  explicit ThwompEntity(int32 k) : Entity(k, 0x26) {}
  void Init() override;
  void Update() override;
};

class YoshiEntity : public Entity {
public:
  explicit YoshiEntity(int32 k) : Entity(k, 0x35) {}
  void Init() override;
  void Update() override;
};

class PSwitchEntity : public Entity {
public:
  explicit PSwitchEntity(int32 k) : Entity(k, 0x3E) {}
  void Init() override;
  void Update() override;
};

class GoalSphereEntity : public Entity {
public:
  explicit GoalSphereEntity(int32 k) : Entity(k, 0x4A) {}
  void Init() override;
  void Update() override;
};

class PowerUpEntity : public Entity {
public:
  PowerUpEntity(int32 k, uint8 id) : Entity(k, id) {}
  void Init() override;
  void Update() override;
};

class FeatherEntity : public Entity {
public:
  explicit FeatherEntity(int32 k) : Entity(k, 0x77) {}
  void Init() override;
  void Update() override;
};

class KeyEntity : public Entity {
public:
  explicit KeyEntity(int32 k) : Entity(k, 0x80) {}
  void Init() override;
  void Update() override;
};

// Factory function: returns a new Entity subclass for a given sprite ID,
// or nullptr to use the default (legacy) Entity behavior.
Entity *CreateEntityForSpriteId(uint8 sprite_id, int32 slot);

// Generated fallback factory covering all remaining sprite IDs (0x00..0xC8).
Entity *CreateLegacyTableEntity(uint8 sprite_id, int32 slot);

// Global active entities pool (one per dynamic sprite slot).
extern std::vector<Entity *> active_entities;

// Pointer-stable legacy entity instances (one per slot), used for non-migrated
// sprites.
extern std::vector<std::unique_ptr<Entity>> legacy_entities;

// Initializes the dynamic sprite pool and active entities.
void InitActiveEntities();

// Clears the slot back to its static legacy entity (calling OnClear first).
void ResetEntitySlot(int32 slot);

// Assigns the appropriate Entity subclass (or legacy fallback) for
// slot/sprite_id.
void AssignEntityForSlot(int32 slot, uint8 sprite_id);

#endif // SMW_ENTITY_H_