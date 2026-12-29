#include "entity_manager.h"
#include "audio_manager.h"
#include "collision.h"
#include "entity.h"
#include "event_system.h"
#include "ext_sprite.h"
#include "game_flags.h"
#include "level_collision.h"
#include "player.h"
#include "sprite.h"
#include "timers.h"
#include "variables.h"
#include <unordered_map>

namespace {
std::vector<Entity *> g_dynamic_entities;
std::vector<uint8> g_slot_persistent;
std::vector<EntityManager::SlotHooks> g_slot_hooks;
std::unordered_map<uint8, EntityManager::SlotHooks> g_type_hooks;
EntityManager::SlotHooks g_global_hooks;
std::unordered_map<std::string, EntityManager::BehaviorOverride>
    g_type_behavior_overrides;
EntityManager::BehaviorOverride g_global_behavior_override;
int32 g_next_dynamic_id = 1000;
bool g_hooks_installed = false;
bool g_updating = false;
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
  if (!g_hooks_installed) {
    g_hooks_installed = true;
    EventSystem::SubscribeFrameUpdate([]() { EntityManager::UpdateDynamic(); });
    EventSystem::SubscribeLevelLoad([]() {
      EntityManager::ClearDynamic();
      EntityManager::ClearAllSlotPersistence();
      EntityManager::ClearAllSlotHooks();
    });
  }
}

Entity *EntityManager::SpawnDynamic(Entity *entity) {
  if (!entity)
    return nullptr;
  entity->is_dynamic = true;
  entity->pending_destroy = false;
  entity->slot = 0xFF;
  entity->dynamic_id = g_next_dynamic_id++;
  g_dynamic_entities.push_back(entity);
  entity->Init();
  EventSystem::EmitSpriteInit(0xFF, entity->sprite_id);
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
    e->hit_wall = false;
    e->hit_ceiling = false;
    e->Update();
    if (e->pending_destroy)
      continue;

    const uint32 bh = GetEffectiveBehaviors(e);
    if (e->use_physics) {
      if (e->use_gravity || (bh & kBehavior_Gravity)) {
        e->vy += e->gravity;
        if (e->vy > 4.5f)
          e->vy = 4.5f;
      }

      if (bh & kBehavior_WalkPatrol) {
        e->flip_x = (e->vx < 0.0f);
      }

      // Horizontal movement + real Map16 wall collision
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
            if (bh & kBehavior_TurnOnWall)
              e->vx = -e->vx;
            else
              e->vx = 0.0f;
          } else {
            e->x = next_x;
          }
        } else if (e->vx < 0.0f) {
          int32 lx = static_cast<int32>(next_x);
          if (LevelCollision::IsSolidAt(lx, y_top) ||
              LevelCollision::IsSolidAt(lx, y_bot)) {
            e->x = static_cast<float>((lx & ~15) + 16);
            e->hit_wall = true;
            if (bh & kBehavior_TurnOnWall)
              e->vx = -e->vx;
            else
              e->vx = 0.0f;
          } else {
            e->x = next_x;
          }
        }
      } else {
        e->x = next_x;
      }

      // Vertical movement + real Map16 floor / ceiling collision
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

        // Turn on ledge when walking on solid ground (Red Koopa style)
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

    // Player collision + reusable SMW behaviors (star kill, stomp, hurt)
    Hitbox ehb = e->GetHitbox();
    if (ehb.Intersects(player_hb)) {
      if ((bh & kBehavior_StarKillable) && timers.star_power() != 0) {
        AudioManager::PlaySfx1(0x13);
        e->Destroy();
      } else if ((bh & kBehavior_Stompable) &&
                 static_cast<int8>(player.yspeed()) > 0 &&
                 (player_hb.y + player_hb.h) <= (ehb.y + 10)) {
        // Mario landed on top -> classic stomp bounce
        AudioManager::PlaySfx1(0x13);
        player.yspeed() =
            static_cast<uint8>(static_cast<int8>(-0x3C));
        if (!e->OnStomp()) {
          e->Destroy();
        }
      } else if ((bh & kBehavior_HurtsPlayer) && timers.player_hurt() == 0) {
        // Side/bottom contact -> player takes damage
        player.Hurt();
        e->OnPlayerCollide();
      } else {
        // No reusable behavior matched; still notify the entity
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
            e->Destroy();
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
        if (g_sprite_slots[sk].current_status == 0)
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
    // Lets two custom entities interact (e.g. a shell hitting another enemy).
    if (!e->pending_destroy) {
      for (size_t i = 0; i < g_dynamic_entities.size(); ++i) {
        Entity *other = g_dynamic_entities[i];
        if (!other || other == e || other->pending_destroy)
          continue;
        Hitbox ohb = other->GetHitbox();
        if (ehb.Intersects(ohb)) {
          e->OnEntityCollide(other->dynamic_id, other->sprite_id, true);
          // Also notify the other entity so it can react too
          other->OnEntityCollide(e->dynamic_id, e->sprite_id, true);
          if (e->pending_destroy)
            break;
        }
      }
    }

    if (!e->pending_destroy) {
      e->Draw();
    }
  }
  g_updating = false;

  for (size_t i = 0; i < g_dynamic_entities.size();) {
    Entity *e = g_dynamic_entities[i];
    if (!e || e->pending_destroy) {
      if (e) {
        uint8 id = e->sprite_id;
        e->OnClear();
        EventSystem::EmitSpriteClear(0xFF, id);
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
    uint8 id = e->sprite_id;
    e->OnClear();
    EventSystem::EmitSpriteClear(0xFF, id);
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
    if (g_sprite_slots[k].current_status != 0)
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
  auto it = g_type_behavior_overrides.find(e->type_name);
  if (it != g_type_behavior_overrides.end()) {
    bh = (bh | it->second.force_on) & ~it->second.force_off;
  }
  bh = (bh | g_global_behavior_override.force_on) &
       ~g_global_behavior_override.force_off;
  return bh;
}
