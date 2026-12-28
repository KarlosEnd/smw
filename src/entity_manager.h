#pragma once

#include <functional>
#include <string>
#include <vector>
#include "types.h"

class Entity;

// Etapa B hybrid entity manager:
// - Keeps the 12 legacy g_ram-backed sprite slots (active_entities[12]) intact
//   for 100% original SMW physics/OAM/collision fidelity.
// - Adds an unlimited dynamic std::vector<Entity*> pool for modern/mod entities
//   with unique IDs, optional physics/player-hitbox callbacks, PNG rendering,
//   and safe deferred destruction during Update().
class EntityManager {
public:
    static void Initialize();

    // Spawn a heap-allocated custom entity (EntityManager takes ownership).
    // Assigns a unique dynamic_id, marks it dynamic, calls Init(), and emits EmitSpriteInit.
    static Entity* SpawnDynamic(Entity* entity);

    // Lookup / lifecycle helpers for dynamic entities.
    static Entity* FindById(int32 dynamic_id);
    static bool DestroyById(int32 dynamic_id);
    static std::vector<Entity*> FindByType(const std::string& type_name);

    // Update all dynamic entities, integrate optional physics, check player hitbox
    // overlap, submit Draw() commands, and garbage-collect any marked Destroy().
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

    // Persistence flag for legacy sprite slots: prevents SubOffscreen
    // from despawning or resetting the sprite when leaving the screen.
    static void EnsureSlotCapacity(size_t count);
    static void SetSlotPersistent(uint8 slot, bool persistent);
    static bool IsSlotPersistent(uint8 slot);
    static void ClearAllSlotPersistence();

    // Per-instance override hooks for legacy sprite slots (0..11).
    // When unset, overhead is a single bool check with 0% impact on vanilla SMW.
    struct SlotHooks {
        bool active = false;
        bool disable_ai = false;
        std::function<void(uint8 slot)> on_update;
        std::function<void(uint8 slot)> on_clear;
    };
    static void SetSlotHooks(uint8 slot, const SlotHooks& hooks);
    static bool RunSlotUpdateHook(uint8 slot); // Returns true to skip vanilla AI
    static void ClearSlotHooks(uint8 slot);
    static void ClearAllSlotHooks();
};
