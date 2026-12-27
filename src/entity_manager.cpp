#include "entity_manager.h"
#include "entity.h"
#include "event_system.h"
#include "sprite.h"
#include "variables.h"

namespace {
    std::vector<Entity*> g_dynamic_entities;
    bool g_hooks_installed = false;
    bool g_updating = false;
}

void EntityManager::Initialize() {
    ClearDynamic();
    if (!g_hooks_installed) {
        g_hooks_installed = true;
        EventSystem::SubscribeFrameUpdate([]() {
            EntityManager::UpdateDynamic();
        });
        EventSystem::SubscribeLevelLoad([]() {
            EntityManager::ClearDynamic();
        });
    }
}

Entity* EntityManager::SpawnDynamic(Entity* entity) {
    if (!entity)
        return nullptr;
    entity->is_dynamic = true;
    entity->pending_destroy = false;
    entity->slot = 0xFF;
    g_dynamic_entities.push_back(entity);
    entity->Init();
    EventSystem::EmitSpriteInit(0xFF, entity->sprite_id);
    return entity;
}

void EntityManager::UpdateDynamic() {
    if (g_dynamic_entities.empty())
        return;

    g_updating = true;
    // Index-based loop stays safe if an entity spawns more dynamic entities during Update().
    for (size_t i = 0; i < g_dynamic_entities.size(); ++i) {
        Entity* e = g_dynamic_entities[i];
        if (e && !e->pending_destroy) {
            e->Update();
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
