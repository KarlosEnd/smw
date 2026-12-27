#pragma once

#include <functional>
#include <vector>
#include "types.h"

class Entity;

// Etapa B hybrid entity manager:
// - Keeps the 12 legacy g_ram-backed sprite slots (active_entities[12]) intact
//   for 100% original SMW physics/OAM/collision fidelity.
// - Adds an unlimited dynamic std::vector<Entity*> pool for modern/mod entities
//   with safe deferred destruction during Update().
class EntityManager {
public:
    static void Initialize();

    // Spawn a heap-allocated custom entity (EntityManager takes ownership).
    // Marks it dynamic, calls Init(), and emits EventSystem::EmitSpriteInit.
    static Entity* SpawnDynamic(Entity* entity);

    // Update all dynamic entities and garbage-collect any marked Destroy().
    static void UpdateDynamic();

    // Destroy all dynamic entities (automatically invoked on level load).
    static void ClearDynamic();

    // Iterate over every dynamic entity.
    static void ForEachDynamic(const std::function<void(Entity*)>& fn);

    // Iterate over every active entity (legacy slots with status != 0 + dynamic entities).
    static void ForEachActive(const std::function<void(Entity*)>& fn);

    static size_t DynamicCount();
    static size_t LegacyActiveCount();
    static size_t TotalActiveCount() { return LegacyActiveCount() + DynamicCount(); }
    static const std::vector<Entity*>& DynamicEntities();
};
