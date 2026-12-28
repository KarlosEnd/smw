#include "entity_manager.h"
#include "collision.h"
#include "entity.h"
#include "event_system.h"
#include "player.h"
#include "sprite.h"
#include "variables.h"

namespace {
    std::vector<Entity*> g_dynamic_entities;
    bool g_slot_persistent[12] = {};
    int32 g_next_dynamic_id = 1000;
    bool g_hooks_installed = false;
    bool g_updating = false;
}

void EntityManager::Initialize() {
    ClearDynamic();
    ClearAllSlotPersistence();
    if (!g_hooks_installed) {
        g_hooks_installed = true;
        EventSystem::SubscribeFrameUpdate([]() {
            EntityManager::UpdateDynamic();
        });
        EventSystem::SubscribeLevelLoad([]() {
            EntityManager::ClearDynamic();
            EntityManager::ClearAllSlotPersistence();
        });
    }
}

Entity* EntityManager::SpawnDynamic(Entity* entity) {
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

Entity* EntityManager::FindById(int32 dynamic_id) {
    for (Entity* e : g_dynamic_entities) {
        if (e && !e->pending_destroy && e->dynamic_id == dynamic_id)
            return e;
    }
    return nullptr;
}

bool EntityManager::DestroyById(int32 dynamic_id) {
    Entity* e = FindById(dynamic_id);
    if (!e) return false;
    e->Destroy();
    return true;
}

std::vector<Entity*> EntityManager::FindByType(const std::string& type_name) {
    std::vector<Entity*> out;
    for (Entity* e : g_dynamic_entities) {
        if (e && !e->pending_destroy && e->type_name == type_name)
            out.push_back(e);
    }
    return out;
}

void EntityManager::UpdateDynamic() {
    if (g_dynamic_entities.empty())
        return;

    // Build player hitbox once for overlap callbacks.
    CollInfo pci{};
    Hitbox::GetMarioClipping(&pci);
    Hitbox player_hb = Hitbox::FromCollInfoB(pci);

    g_updating = true;
    // Index-based loop stays safe if an entity spawns more dynamic entities during Update().
    for (size_t i = 0; i < g_dynamic_entities.size(); ++i) {
        Entity* e = g_dynamic_entities[i];
        if (!e || e->pending_destroy)
            continue;
        e->Update();
        if (e->pending_destroy)
            continue;
        if (e->use_physics) {
            if (e->use_gravity)
                e->vy += e->gravity;
            e->x += e->vx;
            e->y += e->vy;
        }
        if (e->GetHitbox().Intersects(player_hb)) {
            e->OnPlayerCollide();
        }
        if (!e->pending_destroy) {
            e->Draw();
        }
    }
    g_updating = false;

    for (size_t i = 0; i < g_dynamic_entities.size(); ) {
        Entity* e = g_dynamic_entities[i];
        if (!e || e->pending_destroy) {
            if (e) {
                uint8 id = e->sprite_id;
                e->OnClear();
                EventSystem::EmitSpriteClear(0xFF, id);
                delete e;
            }
            g_dynamic_entities.erase(g_dynamic_entities.begin() + static_cast<std::ptrdiff_t>(i));
        } else {
            ++i;
        }
    }
}

void EntityManager::ClearDynamic() {
    if (g_dynamic_entities.empty())
        return;
    if (g_updating) {
        for (Entity* e : g_dynamic_entities) {
            if (e) e->pending_destroy = true;
        }
        return;
    }
    for (Entity* e : g_dynamic_entities) {
        if (!e) continue;
        uint8 id = e->sprite_id;
        e->OnClear();
        EventSystem::EmitSpriteClear(0xFF, id);
        delete e;
    }
    g_dynamic_entities.clear();
}

void EntityManager::ForEachDynamic(const std::function<void(Entity*)>& fn) {
    if (!fn) return;
    for (Entity* e : g_dynamic_entities) {
        if (e && !e->pending_destroy)
            fn(e);
    }
}

void EntityManager::ForEachActive(const std::function<void(Entity*)>& fn) {
    if (!fn) return;
    for (uint8 k = 0; k < 12; ++k) {
        if (Sprite(k).current_status() != 0 && active_entities[k])
            fn(active_entities[k]);
    }
    ForEachDynamic(fn);
}

size_t EntityManager::DynamicCount() {
    return g_dynamic_entities.size();
}

size_t EntityManager::LegacyActiveCount() {
    size_t count = 0;
    for (uint8 k = 0; k < 12; ++k) {
        if (Sprite(k).current_status() != 0)
            ++count;
    }
    return count;
}

const std::vector<Entity*>& EntityManager::DynamicEntities() {
    return g_dynamic_entities;
}

void EntityManager::SetSlotPersistent(uint8 slot, bool persistent) {
    if (slot < 12)
        g_slot_persistent[slot] = persistent;
}

bool EntityManager::IsSlotPersistent(uint8 slot) {
    return slot < 12 && g_slot_persistent[slot];
}

void EntityManager::ClearAllSlotPersistence() {
    for (int i = 0; i < 12; ++i)
        g_slot_persistent[i] = false;
}
