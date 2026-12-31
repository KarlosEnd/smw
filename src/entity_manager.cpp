#include "entity_manager.h"
#include "audio_manager.h"
#include "collision.h"
#include "entity.h"
#include "event_system.h"
#include "ext_sprite.h"
#include "cluster_sprite.h"
#include "overworld_sprite.h"
#include "funcs.h"
#include "game_flags.h"
#include "yoshi.h"
#include "io.h"
#include "level_collision.h"
#include "player.h"
#include "sprite.h"
#include "timers.h"
#include "variables.h"
#include <cmath>
#include <unordered_map>

extern "C" {
#include "third_party/lua/lua.h"
#include "third_party/lua/lauxlib.h"
}

namespace {
std::vector<Entity *> g_dynamic_entities;
std::vector<uint8> g_slot_persistent;
std::vector<EntityManager::SlotHooks> g_slot_hooks;
std::unordered_map<uint8, EntityManager::SlotHooks> g_type_hooks;
EntityManager::SlotHooks g_global_hooks;
std::unordered_map<std::string, EntityManager::BehaviorOverride>
    g_type_behavior_overrides;
EntityManager::BehaviorOverride g_global_behavior_override;

// Componentes per-instance (Fase 3).
std::unordered_map<std::string, EntityManager::ComponentDef> g_components;
std::unordered_map<int32, std::vector<std::string>> g_entity_components;

int32 g_next_dynamic_id = 1000;
bool g_hooks_installed = false;
bool g_updating = false;
std::unordered_set<int32> g_custom_entity_slots;
} // namespace

void EntityManager::EnsureSlotCapacity(size_t count) {
  if (count > g_slot_persistent.size())
    g_slot_persistent.resize(count, 0);
  if (count > g_slot_hooks.size())
    g_slot_hooks.resize(count);
}

void EntityManager::Initialize() {
  ClearDynamic();
  ClearAllSlotPersistence();
  ClearAllSlotHooks();
  ClearAllComponents();
  if (!g_hooks_installed) {
    g_hooks_installed = true;
    EventSystem::SubscribeFrameUpdate([]() { EntityManager::UpdateDynamic(); });
    EventSystem::SubscribeLevelLoad([]() {
      EntityManager::ClearDynamic();
      EntityManager::ClearAllSlotPersistence();
      EntityManager::ClearAllSlotHooks();
      EntityManager::ClearEntityComponents();
    });
  }
}

namespace {
void AttachCustomEntitySlot(Entity *entity) {
  if (!entity || entity->slot < 0)
    return;
  int32 k = entity->slot;
  SpritePool::EnsureSize(static_cast<size_t>(k) + 1);
  Sprite s(k);
  s.spriteid() = entity->sprite_id;
  s.current_status() = SpritePool::kStatusCustomEntity;
  s.table157c() = (entity->vx < 0.0f) ? 1 : 0;
  s.table1588() = 0;
  s.table15d0() = 0;
  s.table1632() = 0;
  s.table164a() = 0;
  s.slope_surface_its_on() = 0;
  s.no_level_collision_flag() = 0;
  s.decrementing_table15ac() = 0;
  s.property_bits1656() = 0;
  s.property_bits1662() = 0;
  s.property_bits166e() = 0;
  s.property_bits167a() = 0;
  s.property_bits1686() = 0;
  s.property_bits190f() = 0;
  entity->SyncToSlot();
  active_entities[k] = entity;
  EntityManager::MarkCustomSlot(k);
}

void DetachCustomEntitySlot(Entity *entity) {
  if (!entity || entity->slot < 0)
    return;
  int32 k = entity->slot;
  if (static_cast<size_t>(k) < active_entities.size() &&
      active_entities[k] == entity) {
    active_entities[k] = legacy_entities[k].get();
  }
  if (static_cast<size_t>(k) < SpritePool::Count() &&
      (g_sprite_slots[k].current_status == SpritePool::kStatusCustomEntity ||
       EntityManager::IsCustomEntitySlot(k))) {
    g_sprite_slots[k].current_status = 0;
    g_sprite_slots[k].spriteid = 0;
  }
  entity->slot = SpritePool::kNoSlot;
  EntityManager::UnmarkCustomSlot(k);
}
} // namespace

Entity *EntityManager::SpawnDynamic(Entity *entity) {
  if (!entity)
    return nullptr;
  entity->is_dynamic = true;
  entity->pending_destroy = false;
  if (entity->slot < 0)
    entity->slot = SpritePool::kNoSlot;
  entity->dynamic_id = g_next_dynamic_id++;
  g_dynamic_entities.push_back(entity);
  if (entity->slot >= 0) {
    AttachCustomEntitySlot(entity);
  }
  entity->Init();
  if (entity->slot >= 0 && !entity->pending_destroy) {
    entity->SyncToSlot();
  }
  EventSystem::EmitSpriteInit(entity->slot, entity->sprite_id);
  return entity;
}

Entity *EntityManager::FindById(int32 dynamic_id) {
  for (Entity *e : g_dynamic_entities) {
    if (e && !e->pending_destroy && e->dynamic_id == dynamic_id)
      return e;
  }
  return nullptr;
}

bool EntityManager::DestroyById(int32 dynamic_id) {
  Entity *e = FindById(dynamic_id);
  if (!e)
    return false;
  e->Destroy();
  return true;
}

std::vector<Entity *> EntityManager::FindByType(const std::string &type_name) {
  std::vector<Entity *> out;
  for (Entity *e : g_dynamic_entities) {
    if (e && !e->pending_destroy && e->type_name == type_name)
      out.push_back(e);
  }
  return out;
}

void EntityManager::UpdateCustomSlot(int32 slot) {
  if (slot < 0 || static_cast<size_t>(slot) >= active_entities.size())
    return;
  Entity *e = active_entities[slot];
  if (!e || !e->is_dynamic || e->pending_destroy)
    return;

  // Respect vanilla game pause and sprite lock (Draw still runs in UpdateDynamic).
  if (game_flags.pause() != 0 || game_flags.sprites_locked() != 0)
    return;

  const uint32 bh = GetEffectiveBehaviors(e);

  // Normal state: regular physics (gravity + level collision + walking).
  // No carried/kicked/stunned logic here — that lives in Lua now.
  e->hit_wall = false;
  e->hit_ceiling = false;
  const bool prev_updating = g_updating;
  g_updating = true;
  e->Update();
  g_updating = prev_updating;
  if (e->pending_destroy)
    return;
  if (e->use_physics) {
    e->SyncToSlot();
    Sprite s(slot);
    s.no_level_collision_flag() = (bh & kBehavior_SolidTerrain) ? 0 : 1;
    s.property_bits1656() = 0;

    // Execute the exact original SMW physics INSIDE ProcessNormalSprites()
    // where sprites.current_slotid() == slot and global scratch RAM is valid.
    if (e->use_gravity || (bh & kBehavior_Gravity)) {
      HandleNormalSpriteGravity(slot);
    } else {
      UpdateNormalSpritePosition_Y(slot);
      UpdateNormalSpritePosition_X(slot);
      if (bh & kBehavior_SolidTerrain) {
        HandleNormalSpriteLevelCollision(slot);
      }
    }

    // HandleNormalSpriteLevelCollision sets status = 5 when touching lava.
    if (s.current_status() == 5) {
      s.current_status() = SpritePool::kStatusCustomEntity;
      e->Destroy();
      return;
    }

    e->on_ground = (CheckNormalSpriteLevelColl_Floor(slot) != 0);
    e->hit_ceiling = (CheckNormalSpriteLevelColl_Ceiling(slot) != 0);
    e->hit_wall = (CheckNormalSpriteLevelColl_Wall(slot) != 0);

    if (e->on_ground) {
      SetNormalSpriteYSpeedBasedOnSlope(slot);
    }
    if (e->hit_ceiling) {
      s.yspeed() = 0;
    }
    if (e->hit_wall) {
      if (bh & kBehavior_TurnOnWall) {
        ChangeNormalSpriteDirection(slot);
      } else {
        s.xspeed() = 0;
      }
    }

    e->SyncFromSlot();

    // Red Koopa style ledge turn when walking on solid ground.
    if ((bh & kBehavior_TurnOnLedge) && e->on_ground && e->vx != 0.0f) {
      int32 probe_x = (e->vx > 0.0f)
                          ? static_cast<int32>(e->x + e->width + 1.0f)
                          : static_cast<int32>(e->x - 1.0f);
      int32 probe_y = static_cast<int32>(e->y + e->height + 2.0f);
      if (!LevelCollision::IsSolidAt(probe_x, probe_y)) {
        ChangeNormalSpriteDirection_FlipXSpeedAndDirection(slot);
        e->SyncFromSlot();
      }
    }

    if (bh & kBehavior_WalkPatrol) {
      e->flip_x = (e->vx < 0.0f);
    }
  } else {
    // Keep slot position in sync for Lua/vanilla queries even when physics is off.
    e->SyncToSlot();
  }
}

void EntityManager::MarkCustomSlot(int32 slot) {
  g_custom_entity_slots.insert(slot);
}

void EntityManager::UnmarkCustomSlot(int32 slot) {
  g_custom_entity_slots.erase(slot);
}

bool EntityManager::IsCustomEntitySlot(int32 slot) {
  return g_custom_entity_slots.count(slot) > 0;
}

void EntityManager::UpdateDynamic() {
  if (g_dynamic_entities.empty())
    return;

  // Freeze custom Lua entities when the game is paused or sprites are locked,
  // while continuing to draw them so they stay visible on screen.
  if (game_flags.pause() != 0 || game_flags.sprites_locked() != 0) {
    for (Entity *e : g_dynamic_entities) {
      if (e && !e->pending_destroy) {
        e->Draw();
      }
    }
    return;
  }

  // Build player hitbox once for overlap callbacks.
  CollInfo pci{};
  Hitbox::GetMarioClipping(&pci);
  Hitbox player_hb = Hitbox::FromCollInfoB(pci);

  g_updating = true;
  // Index-based loop stays safe if an entity spawns more dynamic entities
  // during Update().
  for (size_t i = 0; i < g_dynamic_entities.size(); ++i) {
    Entity *e = g_dynamic_entities[i];
    if (!e || e->pending_destroy)
      continue;

    if (e->kick_grace > 0) {
      e->kick_grace--;
    }

    const bool has_unified_slot =
        (e->slot >= 0 && static_cast<size_t>(e->slot) < SpritePool::Count() &&
         EntityManager::IsCustomEntitySlot(e->slot));
    const uint8 slot_status =
        has_unified_slot ? g_sprite_slots[e->slot].current_status : 0;
    const uint32 bh = GetEffectiveBehaviors(e);

    // If a vanilla routine (e.g. SprStatus02_Dead -> SubOffscreen) cleared the
    // custom entity's slot, destroy the dynamic entity cleanly.
    if (has_unified_slot && slot_status == 0) {
      e->Destroy();
      continue;
    }

    // If the custom entity is in a vanilla lifecycle status (e.g. 2=dead,
    // 3=smushed, 4=spin kill, 5=lava death, 9/10/11), sync position & flips
    // straight from Sprite(slot) after ProcessNormalSprites() ran the original
    // SMW routine — zero duplicated physics, zero double Update() calls.
    if (has_unified_slot && slot_status != SpritePool::kStatusCustomEntity) {
      e->SyncFromSlot();
      if (slot_status >= 2 && slot_status <= 5) {
        if (!e->pending_destroy) {
          e->Draw();
        }
        continue;
      }
    }

    // Unified entities (slot >= 0, IsCustomEntitySlot) already ran Update() and
    // original SMW physics INSIDE ProcessNormalSprites().
    // Only run Update() + fallback physics here for entities without a slot.
    if (!has_unified_slot) {
      e->hit_wall = false;
      e->hit_ceiling = false;
      e->Update();
      if (e->pending_destroy)
        continue;

      if (e->use_physics) {
        if (e->use_gravity || (bh & kBehavior_Gravity)) {
          e->vy += e->gravity;
          if (e->vy > 4.5f)
            e->vy = 4.5f;
        }

        if (bh & kBehavior_WalkPatrol) {
          e->flip_x = (e->vx < 0.0f);
        }

        // Horizontal movement + real Map16 wall collision (fallback)
        float next_x = e->x + e->vx;
        if (bh & kBehavior_SolidTerrain) {
          int32 y_top = static_cast<int32>(e->y) + 2;
          int32 y_bot = static_cast<int32>(e->y + e->height) - 3;
          if (e->vx > 0.0f) {
            int32 rx = static_cast<int32>(next_x + e->width);
            if (LevelCollision::IsSolidAt(rx, y_top) ||
                LevelCollision::IsSolidAt(rx, y_bot)) {
              e->x = static_cast<float>((rx & ~15) - e->width);
              e->hit_wall = true;
              e->vx = (bh & kBehavior_TurnOnWall) ? -e->vx : 0.0f;
            } else {
              e->x = next_x;
            }
          } else if (e->vx < 0.0f) {
            int32 lx = static_cast<int32>(next_x);
            if (LevelCollision::IsSolidAt(lx, y_top) ||
                LevelCollision::IsSolidAt(lx, y_bot)) {
              e->x = static_cast<float>((lx & ~15) + 16);
              e->hit_wall = true;
              e->vx = (bh & kBehavior_TurnOnWall) ? -e->vx : 0.0f;
            } else {
              e->x = next_x;
            }
          }
        } else {
          e->x = next_x;
        }

        // Vertical movement + real Map16 floor / ceiling collision (fallback)
        float next_y = e->y + e->vy;
        e->on_ground = false;
        if (bh & kBehavior_SolidTerrain) {
          int32 x_left = static_cast<int32>(e->x) + 2;
          int32 x_right = static_cast<int32>(e->x + e->width) - 3;
          if (e->vy >= 0.0f) {
            int32 by = static_cast<int32>(next_y + e->height);
            if (LevelCollision::IsFloorSolid(x_left, x_right, by)) {
              e->y = static_cast<float>((by & ~15) - e->height);
              e->vy = 0.0f;
              e->on_ground = true;
            } else {
              e->y = next_y;
            }
          } else {
            int32 ty = static_cast<int32>(next_y);
            if (LevelCollision::IsFloorSolid(x_left, x_right, ty)) {
              e->y = static_cast<float>((ty & ~15) + 16);
              e->vy = 0.0f;
              e->hit_ceiling = true;
            } else {
              e->y = next_y;
            }
          }

          if ((bh & kBehavior_TurnOnLedge) && e->on_ground && e->vx != 0.0f) {
            int32 probe_x = (e->vx > 0.0f)
                                ? static_cast<int32>(e->x + e->width + 1.0f)
                                : static_cast<int32>(e->x - 1.0f);
            int32 probe_y = static_cast<int32>(e->y + e->height + 2.0f);
            if (!LevelCollision::IsSolidAt(probe_x, probe_y)) {
              e->vx = -e->vx;
            }
          }
        } else {
          e->y = next_y;
        }
      }
    }

    // Player collision + reusable SMW behaviors (star kill, stomp, hurt).
    // State transitions (carried/kicked/stunned) are handled in Lua now.
    Hitbox ehb = e->GetHitbox();
    if (ehb.Intersects(player_hb)) {
      // Carried entities: just notify, no C++ state transitions.
      if (e->is_carried) {
        e->OnPlayerCollide();
      }
      // Star kill.
      else if ((bh & kBehavior_StarKillable) && timers.star_power() != 0) {
        AudioManager::PlaySfx1(0x13);
        e->Destroy();
      }
      // Stomp from above: bounce player, notify Lua (Lua decides stunned).
      else if ((bh & kBehavior_Stompable) &&
               static_cast<int8>(player.yspeed()) > 0 &&
               (player_hb.y + player_hb.h) <= (ehb.y + 10)) {
        AudioManager::PlaySfx1(0x13);
        player.yspeed() =
            static_cast<uint8>(static_cast<int8>(-0x3C));
        e->OnStomp();
      }
      // Side/bottom contact -> player takes damage.
      // Only kicked entities moving horizontally outside grace hurt the player.
      else if ((bh & kBehavior_HurtsPlayer) && timers.player_hurt() == 0 &&
               e->is_kicked && e->kick_grace <= 0 &&
               std::fabs(e->vx) >= 1.5f) {
        player.Hurt();
        e->OnPlayerCollide();
      } else {
        // No reusable behavior matched; still notify the entity so Lua can
        // handle pickup/throw for normal, stunned, or carried entities.
        e->OnPlayerCollide();
      }
    }

    // Reusable fireball kill check (ExtSprite ID 0x05 = player fireball)
    if (!e->pending_destroy && (bh & kBehavior_FireballKillable)) {
      for (uint8 fi = 0; fi < 10; ++fi) {
        ExtSprite fb(fi);
        if (fb.spriteid() != 0x05)
          continue;
        Hitbox fhb{static_cast<int32>(fb.xpos()), static_cast<int32>(fb.ypos()),
                   8, 8};
        if (ehb.Intersects(fhb)) {
          fb.spriteid() = 0x0F; // Turn fireball into smoke puff
          fb.decrementing_table176f() = 0x0F;
          AudioManager::PlaySfx1(0x03);
          if (!e->OnFireballHit()) {
            e->Destroy();
          }
          break;
        }
      }
    }

    // Reusable kicked/moving shell kill check (all dynamic pool legacy slots,
    // status 9 or 10)
    if (!e->pending_destroy && (bh & kBehavior_ShellKillable)) {
      for (size_t sk = 0; sk < SpritePool::Count(); ++sk) {
        Sprite sh(static_cast<int32>(sk));
        uint8 st = sh.current_status();
        if (st != 10 && !(st == 9 && static_cast<int8>(sh.xspeed()) != 0))
          continue;
        CollInfo sci{};
        Hitbox::GetSpriteClippingA(static_cast<int32>(sk), &sci);
        Hitbox shb = Hitbox::FromCollInfoA(sci);
        if (ehb.Intersects(shb)) {
          AudioManager::PlaySfx1(0x13);
          if (!e->OnShellHit()) {
            bool is_custom_with_slot =
                e->slot >= 0 &&
                static_cast<size_t>(e->slot) < SpritePool::Count() &&
                EntityManager::IsCustomEntitySlot(e->slot);
            if (!is_custom_with_slot) {
              e->Destroy();
            }
          }
          break;
        }
      }
    }

    // Collision against ALL active legacy sprite slots (custom <-> vanilla).
    // Lets a custom shell hit a vanilla Goomba, a custom enemy get hit by a
    // vanilla shell, etc. The entity decides what to do via OnEntityCollide.
    //
    // NOTE: Sprite hitboxes from GetSpriteClippingA are in world coordinates
    // (same space as dynamic entity hitboxes), no camera conversion needed.
    if (!e->pending_destroy) {
      for (size_t sk = 0; sk < SpritePool::Count(); ++sk) {
        uint8 st = g_sprite_slots[sk].current_status;
        if (st == 0 || st == SpritePool::kStatusCustomEntity ||
            EntityManager::IsCustomEntitySlot(static_cast<int32>(sk)))
          continue;
        if (e->slot >= 0 && e->slot == static_cast<int32>(sk))
          continue; // same slot, skip
        Sprite sh(static_cast<int32>(sk));
        CollInfo sci{};
        Hitbox::GetSpriteClippingA(static_cast<int32>(sk), &sci);
        Hitbox shb = Hitbox::FromCollInfoA(sci);
        if (ehb.Intersects(shb)) {
          e->OnEntityCollide(static_cast<int32>(sk), sh.spriteid(), false);
          if (e->pending_destroy)
            break;
        }
      }
    }

    // Collision against other dynamic entities (custom <-> custom).
    // Loop j = i + 1 so each pair fires exactly once per frame without shadowing i.
    if (!e->pending_destroy) {
      for (size_t j = i + 1; j < g_dynamic_entities.size(); ++j) {
        Entity *other = g_dynamic_entities[j];
        if (!other || other->pending_destroy)
          continue;
        Hitbox ohb = other->GetHitbox();
        if (ehb.Intersects(ohb)) {
          e->OnEntityCollide(other->dynamic_id, other->sprite_id, true);
          other->OnEntityCollide(e->dynamic_id, e->sprite_id, true);
          if (e->pending_destroy)
            break;
        }
      }
    }

    if (!e->pending_destroy) {
      // Sync position/flips from Sprite(slot) for custom entities in vanilla
      // lifecycle states (8=normal, 9=stunned, 10=kicked, 11=carried, etc.)
      // so Entity::Draw() renders the PNG custom at the correct position.
      // States 2..5 already synced + drew above; state 0x07 synced in
      // UpdateCustomSlot; state 0 destroyed above.
      if (has_unified_slot &&
          slot_status != SpritePool::kStatusCustomEntity &&
          slot_status != 0) {
        e->SyncFromSlot();
      }
      e->Draw();
    }
  }
  g_updating = false;

  for (size_t i = 0; i < g_dynamic_entities.size();) {
    Entity *e = g_dynamic_entities[i];
    if (!e || e->pending_destroy) {
      if (e) {
        int32 old_slot = e->slot;
        uint8 id = e->sprite_id;
        e->OnClear();
        EventSystem::EmitSpriteClear(old_slot, id);
        DetachCustomEntitySlot(e);
        // Limpiar componentes de esta instancia al destruirla.
        g_entity_components.erase(e->dynamic_id);
        delete e;
      }
      g_dynamic_entities.erase(g_dynamic_entities.begin() +
                               static_cast<std::ptrdiff_t>(i));
    } else {
      ++i;
    }
  }
}

void EntityManager::ClearDynamic() {
  if (g_dynamic_entities.empty())
    return;
  if (g_updating) {
    for (Entity *e : g_dynamic_entities) {
      if (e)
        e->pending_destroy = true;
    }
    return;
  }
  for (Entity *e : g_dynamic_entities) {
    if (!e)
      continue;
    int32 old_slot = e->slot;
    uint8 id = e->sprite_id;
    e->OnClear();
    EventSystem::EmitSpriteClear(old_slot, id);
    DetachCustomEntitySlot(e);
    // Limpiar componentes de esta instancia al destruirla.
    g_entity_components.erase(e->dynamic_id);
    delete e;
  }
  g_dynamic_entities.clear();
}

void EntityManager::ForEachDynamic(const std::function<void(Entity *)> &fn) {
  if (!fn)
    return;
  for (Entity *e : g_dynamic_entities) {
    if (e && !e->pending_destroy)
      fn(e);
  }
}

void EntityManager::ForEachActive(const std::function<void(Entity *)> &fn) {
  if (!fn)
    return;
  for (size_t k = 0; k < SpritePool::Count(); ++k) {
    if (Sprite(static_cast<uint8>(k)).current_status() != 0 &&
        active_entities[k])
      fn(active_entities[k]);
  }
  ForEachDynamic(fn);
}

size_t EntityManager::DynamicCount() { return g_dynamic_entities.size(); }

size_t EntityManager::LegacyActiveCount() {
  size_t count = 0;
  for (size_t k = 0; k < SpritePool::Count(); ++k) {
    uint8 st = g_sprite_slots[k].current_status;
    if (st != 0 && st != SpritePool::kStatusCustomEntity)
      ++count;
  }
  return count;
}

const std::vector<Entity *> &EntityManager::DynamicEntities() {
  return g_dynamic_entities;
}

void EntityManager::SetSlotPersistent(int32 slot, bool persistent) {
  if (slot < 0)
    return;
  EnsureSlotCapacity(static_cast<size_t>(slot) + 1);
  g_slot_persistent[slot] = persistent ? 1 : 0;
}

bool EntityManager::IsSlotPersistent(int32 slot) {
  return slot >= 0 && static_cast<size_t>(slot) < g_slot_persistent.size() &&
         g_slot_persistent[slot] != 0;
}

void EntityManager::ClearAllSlotPersistence() {
  for (uint8 &p : g_slot_persistent)
    p = 0;
}

void EntityManager::SetSlotHooks(int32 slot, const SlotHooks &hooks) {
  if (slot < 0)
    return;
  EnsureSlotCapacity(static_cast<size_t>(slot) + 1);
  g_slot_hooks[slot] = hooks;
  g_slot_hooks[slot].active = true;
}

bool EntityManager::RunSlotUpdateHook(int32 slot) {
  if (slot < 0)
    return false;
  bool skip = false;
  // 1. Per-instance hook
  if (static_cast<size_t>(slot) < g_slot_hooks.size() &&
      g_slot_hooks[slot].active) {
    if (g_slot_hooks[slot].on_update)
      g_slot_hooks[slot].on_update(slot);
    if (g_slot_hooks[slot].disable_ai)
      skip = true;
  }
  // 2. Per-type hook (by vanilla sprite_id)
  if (!g_type_hooks.empty() &&
      static_cast<size_t>(slot) < SpritePool::Count()) {
    uint8 sid = Sprite(slot).spriteid();
    auto it = g_type_hooks.find(sid);
    if (it != g_type_hooks.end() && it->second.active) {
      if (it->second.on_update)
        it->second.on_update(slot);
      if (it->second.disable_ai)
        skip = true;
    }
  }
  // 3. Global hook
  if (g_global_hooks.active) {
    if (g_global_hooks.on_update)
      g_global_hooks.on_update(slot);
    if (g_global_hooks.disable_ai)
      skip = true;
  }
  return skip;
}

void EntityManager::ClearSlotHooks(int32 slot) {
  if (slot >= 0 && static_cast<size_t>(slot) < g_slot_hooks.size() &&
      g_slot_hooks[slot].active) {
    auto cb = g_slot_hooks[slot].on_clear;
    g_slot_hooks[slot] = {};
    if (cb)
      cb(slot);
  }
}

void EntityManager::ClearAllSlotHooks() {
  for (SlotHooks &h : g_slot_hooks)
    h = {};
}

void EntityManager::SetTypeHooks(uint8 sprite_id, const SlotHooks &hooks) {
  g_type_hooks[sprite_id] = hooks;
  g_type_hooks[sprite_id].active = true;
}

void EntityManager::ClearTypeHooks(uint8 sprite_id) {
  g_type_hooks.erase(sprite_id);
}

void EntityManager::ClearAllTypeHooks() { g_type_hooks.clear(); }

void EntityManager::SetGlobalHooks(const SlotHooks &hooks) {
  g_global_hooks = hooks;
  g_global_hooks.active = true;
}

void EntityManager::ClearGlobalHooks() { g_global_hooks = {}; }

void EntityManager::SetTypeBehaviorOverride(const std::string &type_name,
                                            const BehaviorOverride &ov) {
  g_type_behavior_overrides[type_name] = ov;
}

EntityManager::BehaviorOverride
EntityManager::GetTypeBehaviorOverride(const std::string &type_name) {
  auto it = g_type_behavior_overrides.find(type_name);
  if (it != g_type_behavior_overrides.end())
    return it->second;
  return {};
}

void EntityManager::ClearTypeBehaviorOverride(const std::string &type_name) {
  g_type_behavior_overrides.erase(type_name);
}

void EntityManager::ClearAllTypeBehaviorOverrides() {
  g_type_behavior_overrides.clear();
}

void EntityManager::SetGlobalBehaviorOverride(uint32 flag, int state) {
  if (state == 1) {
    g_global_behavior_override.force_on |= flag;
    g_global_behavior_override.force_off &= ~flag;
  } else if (state == 0) {
    g_global_behavior_override.force_off |= flag;
    g_global_behavior_override.force_on &= ~flag;
  } else {
    g_global_behavior_override.force_on &= ~flag;
    g_global_behavior_override.force_off &= ~flag;
  }
}

EntityManager::BehaviorOverride EntityManager::GetGlobalBehaviorOverride() {
  return g_global_behavior_override;
}

void EntityManager::ClearGlobalBehaviorOverride() {
  g_global_behavior_override = {};
}

uint32 EntityManager::GetEffectiveBehaviors(const Entity *e) {
  if (!e)
    return 0;
  uint32 bh = e->behaviors;

  // Sumar flags de componentes añadidos a esta instancia específica.
  bh |= GetComponentBehaviorFlags(e->dynamic_id);

  auto it = g_type_behavior_overrides.find(e->type_name);
  if (it != g_type_behavior_overrides.end()) {
    bh = (bh | it->second.force_on) & ~it->second.force_off;
  }
  bh = (bh | g_global_behavior_override.force_on) &
       ~g_global_behavior_override.force_off;
  return bh;
}

void EntityManager::RegisterComponent(const std::string& name,
                                      const ComponentDef& def) {
  g_components[name] = def;
}

const EntityManager::ComponentDef* EntityManager::GetComponentDef(
    const std::string& name) {
  auto it = g_components.find(name);
  if (it == g_components.end())
    return nullptr;
  return &it->second;
}

void EntityManager::AddComponent(int32 dynamic_id, const std::string& name) {
  auto it = g_components.find(name);
  if (it == g_components.end())
    return; // Componente no registrado
  auto& comps = g_entity_components[dynamic_id];
  for (const auto& c : comps) {
    if (c == name)
      return; // Ya tiene este componente
  }
  comps.push_back(name);
}

void EntityManager::RemoveComponent(int32 dynamic_id, const std::string& name) {
  auto it = g_entity_components.find(dynamic_id);
  if (it == g_entity_components.end())
    return;
  auto& comps = it->second;
  comps.erase(std::remove(comps.begin(), comps.end(), name), comps.end());
  if (comps.empty())
    g_entity_components.erase(it);
}

bool EntityManager::HasComponent(int32 dynamic_id,
                                 const std::string& name) {
  auto it = g_entity_components.find(dynamic_id);
  if (it == g_entity_components.end())
    return false;
  for (const auto& c : it->second) {
    if (c == name)
      return true;
  }
  return false;
}

std::vector<std::string> EntityManager::GetComponents(int32 dynamic_id) {
  auto it = g_entity_components.find(dynamic_id);
  if (it == g_entity_components.end())
    return {};
  return it->second;
}

std::vector<std::string> EntityManager::ListComponents() {
  std::vector<std::string> names;
  for (const auto& kv : g_components)
    names.push_back(kv.first);
  return names;
}

uint32 EntityManager::GetComponentBehaviorFlags(int32 dynamic_id) {
  auto it = g_entity_components.find(dynamic_id);
  if (it == g_entity_components.end())
    return 0;
  uint32 flags = 0;
  for (const auto& name : it->second) {
    auto cit = g_components.find(name);
    if (cit != g_components.end())
      flags |= cit->second.behavior_flags;
  }
  return flags;
}

void EntityManager::ClearEntityComponents() {
  g_entity_components.clear();
}

void EntityManager::ClearAllComponents(lua_State* L) {
  if (L) {
    for (auto& kv : g_components) {
      auto& def = kv.second;
      auto unref = [L](int& r) {
        if (r != -2) {
          luaL_unref(L, LUA_REGISTRYINDEX, r);
          r = -2;
        }
      };
      unref(def.on_update_ref);
      unref(def.on_stomp_ref);
      unref(def.on_shell_hit_ref);
      unref(def.on_fireball_hit_ref);
      unref(def.on_player_collide_ref);
      unref(def.on_entity_collide_ref);
      unref(def.on_clear_ref);
    }
  }
  g_components.clear();
  g_entity_components.clear();
}

// ---------------------------------------------------------------------------
// Módulos vanilla de SMW expuestos a Lua
// ---------------------------------------------------------------------------

void EntityManager::SyncToSlot(int32 slot) {
  if (slot < 0 || static_cast<size_t>(slot) >= active_entities.size())
    return;
  Entity* e = active_entities[slot];
  if (e) e->SyncToSlot();
}

void EntityManager::SyncFromSlot(int32 slot) {
  if (slot < 0 || static_cast<size_t>(slot) >= active_entities.size())
    return;
  Entity* e = active_entities[slot];
  if (e) e->SyncFromSlot();
}

void EntityManager::ApplyGravity(int32 slot) {
  HandleNormalSpriteGravity(slot);
}

void EntityManager::ApplyLevelCollision(int32 slot) {
  HandleNormalSpriteLevelCollision(slot);
}

void EntityManager::ApplyPositionX(int32 slot) {
  UpdateNormalSpritePosition_X(slot);
}

void EntityManager::ApplyPositionY(int32 slot) {
  UpdateNormalSpritePosition_Y(slot);
}

bool EntityManager::CheckFloor(int32 slot) {
  return CheckNormalSpriteLevelColl_Floor(slot) != 0;
}

bool EntityManager::CheckWall(int32 slot) {
  return CheckNormalSpriteLevelColl_Wall(slot) != 0;
}

bool EntityManager::CheckCeiling(int32 slot) {
  return CheckNormalSpriteLevelColl_Ceiling(slot) != 0;
}

void EntityManager::SetYSpeedBasedOnSlope(int32 slot) {
  SetNormalSpriteYSpeedBasedOnSlope(slot);
}

void EntityManager::ChangeDirection(int32 slot) {
  ChangeNormalSpriteDirection(slot);
}

void EntityManager::PositionNextToPlayer(int32 slot) {
  SprStatus0B_Carried_01A0B1(slot);
}

int8 EntityManager::GetKickSpeed(int32 index) {
  if (index < 0) index = 0;
  if (index > 3) index = 3;
  return static_cast<int8>(kSprStatus0B_Carried_ShellXSpeed[index]);
}

bool EntityManager::IsPlayerCarrying() {
  return player.carrying_something_flag1() != 0 ||
         player.carrying_something_flag2() != 0;
}

uint8 EntityManager::GetPlayerCarryingFlag1() {
  return player.carrying_something_flag1();
}

uint8 EntityManager::GetPlayerCarryingFlag2() {
  return player.carrying_something_flag2();
}

void EntityManager::SetPlayerCarrying(uint8 f1, uint8 f2) {
  player.carrying_something_flag1() = f1;
  player.carrying_something_flag2() = f2;
}

bool EntityManager::IsPlayerHoldingRun() {
  return (io.controller_hold1() & 0x40) != 0;
}

bool EntityManager::IsPlayerHoldingDown() {
  return (io.controller_hold1() & 0x80) != 0;
}

int8 EntityManager::GetPlayerFacingDirection() {
  return static_cast<int8>(player.facing_direction());
}

int8 EntityManager::GetPlayerXSpeed() {
  return static_cast<int8>(player.xspeed());
}

int8 EntityManager::GetPlayerYSpeed() {
  return static_cast<int8>(player.yspeed());
}

bool EntityManager::IsPlayerOnYoshi() {
  return player.riding_yoshi_flag() != 0;
}

void EntityManager::PlayerHurt() {
  player.Hurt();
}

void EntityManager::PlayerStompBounce() {
  player.yspeed() = static_cast<uint8>(static_cast<int8>(-0x3C));
}

uint8 EntityManager::SpawnExtSprite(uint8 sprite_id, int16 x, int16 y, int8 xspeed, int8 yspeed) {
  // Busca un slot libre de ext sprite (spriteid == 0)
  for (uint8 k = 0; k < 10; ++k) {
    ExtSprite es(k);
    if (es.spriteid() == 0) {
      es.spriteid() = sprite_id;
      es.set_xpos(static_cast<uint16>(x));
      es.set_ypos(static_cast<uint16>(y));
      es.xspeed() = static_cast<uint8>(xspeed);
      es.yspeed() = static_cast<uint8>(yspeed);
      es.decrementing_table176f() = 0;
      es.table1765() = 0;
      es.table1779() = 0;
      return k;
    }
  }
  return 0xFF; // No hay slots libres
}

uint8 EntityManager::SpawnClusterSprite(uint8 sprite_id, int16 x, int16 y, int8 xspeed, int8 yspeed) {
  // Busca un slot libre de cluster sprite (spriteid == 0)
  for (uint8 k = 0; k < 20; ++k) {
    ClusterSprite cs(k);
    if (cs.spriteid() == 0) {
      cs.spriteid() = sprite_id;
      cs.set_xpos(static_cast<uint16>(x));
      cs.set_ypos(static_cast<uint16>(y));
      // Los cluster sprites usan tables específicas para velocidad/estado
      cs.table0f4a() = 0;
      cs.table0f72() = static_cast<uint8>(xspeed);
      cs.table0f86() = static_cast<uint8>(yspeed);
      cs.table0f9a() = 0;
      cs.table1e52() = 0;
      cs.table1e66() = 0;
      cs.table1e7a() = 0;
      cs.table1e8e() = 0;
      return k;
    }
  }
  return 0xFF; // No hay slots libres
}

uint8 EntityManager::SpawnOverworldSprite(uint8 sprite_id, int16 x, int16 y, int8 xspeed, int8 yspeed) {
  // Busca un slot libre de overworld sprite (spriteid == 0)
  for (uint8 k = 0; k < 16; ++k) {
    OverworldSprite os(k);
    if (os.spriteid() == 0) {
      os.spriteid() = sprite_id;
      os.set_xpos(static_cast<uint16>(x));
      os.set_ypos(static_cast<uint16>(y));
      os.zpos_lo() = 0;
      os.zpos_hi() = 0;
      os.xspeed() = static_cast<uint8>(xspeed);
      os.yspeed() = static_cast<uint8>(yspeed);
      os.zspeed() = 0;
      os.sub_xpos() = 0;
      os.sub_ypos() = 0;
      os.sub_zpos() = 0;
      os.table0df5() = 0;
      os.table0e05() = 0;
      os.table0e15() = 0;
      os.table0e25() = 0;
      return k;
    }
  }
  return 0xFF; // No hay slots libres
}

bool EntityManager::CheckSpriteToSpriteCollision(int32 slot1, int32 slot2) {
  if (slot1 < 0 || slot2 < 0)
    return false;
  if (static_cast<size_t>(slot1) >= SpritePool::Count() ||
      static_cast<size_t>(slot2) >= SpritePool::Count())
    return false;

  // Configurar el contexto de scratch RAM que las rutinas vanilla esperan.
  // g_spr_current_slotid_i32 debe apuntar al primer sprite para que las
  // funciones de colisión usen las tablas correctas.
  int32 saved_current = g_spr_current_slotid_i32;
  int32 saved_second = g_spr_second_tracked_sprite_index_i32;
  g_spr_current_slotid_i32 = slot1;
  g_spr_second_tracked_sprite_index_i32 = slot2;

  // Ejecutar la rutina vanilla de colisión sprite-to-sprite.
  CheckNormalSpriteToNormalSpriteColl_01A6D9(slot1, slot2);

  // Restaurar el contexto.
  g_spr_current_slotid_i32 = saved_current;
  g_spr_second_tracked_sprite_index_i32 = saved_second;

  return true;
}

void EntityManager::StunSprite(int32 slot) {
  SprStatus09_Stunned(slot);
}

void EntityManager::KickSprite(int32 slot) {
  SprStatus0A_Kicked(slot);
}

void EntityManager::CarrySprite(int32 slot) {
  SprStatus0B_Carried(slot);
}

void EntityManager::GivePlayerStarPower() {
  ::GivePlayerStarPower();
}

void EntityManager::SpawnPlayerFireball() {
  ::SpawnPlayerFireball();
}

void EntityManager::SpawnScoreSpriteAtPlayerPosition(uint8 type) {
  ::SpawnScoreSpriteAtPlayerPosition(type);
}

void EntityManager::SpawnSparkles(int32 slot) {
  SpawnSparklesSpriteEntry(slot);
}

void EntityManager::SpawnNormalSpriteTurnAroundSmoke(int32 slot) {
  ::SpawnNormalSpriteTurnAroundSmoke(slot);
}

void EntityManager::DamageSpriteByShell(int32 shell_slot, int32 target_slot) {
  sub_1A685(shell_slot, target_slot);
}

void EntityManager::BounceSpriteOff(int32 slot) {
  ChangeNormalSpriteDirection_FlipXSpeedAndDirection(slot);
}

uint8 EntityManager::YoshiGetSwallowTimer() {
  return yoshi.swallow_timer();
}

uint8 EntityManager::YoshiGetKeyInMouth() {
  return yoshi.key_in_mouth_flag();
}
