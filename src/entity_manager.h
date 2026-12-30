#pragma once

#include <functional>
#include <string>
#include <vector>
#include "types.h"

struct lua_State;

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

    // Called from ProcessNormalSprites() for slots with status == kStatusCustomEntity (0x07).
    // Runs custom entity Lua update + original SMW physics INSIDE the vanilla sprite loop
    // so global sprite scratch state is completely consistent with vanilla sprites.
    static void UpdateCustomSlot(int32 slot);

    // Update all dynamic entities: fallback physics (for slot < 0 only),
    // custom<->player / custom<->vanilla / custom<->custom collisions, Draw(),
    // and safe deferred destruction.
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
    static void SetSlotPersistent(int32 slot, bool persistent);
    static bool IsSlotPersistent(int32 slot);
    static void ClearAllSlotPersistence();

    // Per-instance override hooks for legacy sprite slots.
    // When unset, overhead is a single bool check with 0% impact on vanilla SMW.
    struct SlotHooks {
        bool active = false;
        bool disable_ai = false;
        std::function<void(int32 slot)> on_update;
        std::function<void(int32 slot)> on_clear;
    };
    static void SetSlotHooks(int32 slot, const SlotHooks& hooks);
    static bool RunSlotUpdateHook(int32 slot); // Returns true to skip vanilla AI
    static void ClearSlotHooks(int32 slot);
    static void ClearAllSlotHooks();

    // Per-type & global hooks for legacy vanilla sprite slots.
    static void SetTypeHooks(uint8 sprite_id, const SlotHooks& hooks);
    static void ClearTypeHooks(uint8 sprite_id);
    static void ClearAllTypeHooks();
    static void SetGlobalHooks(const SlotHooks& hooks);
    static void ClearGlobalHooks();

    // Behavior overrides (per-type and global) for dynamic entities.
    // Resolution order: base -> type (force_on/off) -> global (force_on/off).
    struct BehaviorOverride {
        uint32 force_on = 0;
        uint32 force_off = 0;
    };
    static void SetTypeBehaviorOverride(const std::string& type_name, const BehaviorOverride& ov);
    static BehaviorOverride GetTypeBehaviorOverride(const std::string& type_name);
    static void ClearTypeBehaviorOverride(const std::string& type_name);
    static void ClearAllTypeBehaviorOverrides();

    static void SetGlobalBehaviorOverride(uint32 flag, int state); // 1=force on, 0=force off, -1=clear
    static BehaviorOverride GetGlobalBehaviorOverride();
    static void ClearGlobalBehaviorOverride();

    static uint32 GetEffectiveBehaviors(const Entity* e);

    // -------------------------------------------------------------------------
    // Componentes per-instance (Fase 3).
    // Un componente es un paquete de flags de comportamiento (kBehavior_*)
    // que se suman a e->behaviors de una instancia específica, más callbacks
    // Lua opcionales (on_update, on_stomp, on_shell_hit, on_fireball_hit,
    // on_player_collide, on_entity_collide, on_clear).
    // Los componentes NO llaman a funciones originales de SMW desde C++;
    // solo agregan flags que el engine ya entiende en UpdateDynamic(),
    // y exponen callbacks que se invocan desde ScriptedEntity (Lua).
    // -------------------------------------------------------------------------
    struct ComponentDef {
        uint32 behavior_flags = 0;          // flags que este componente añade
        int on_update_ref = -2;             // LUA_NOREF
        int on_stomp_ref = -2;              // LUA_NOREF
        int on_shell_hit_ref = -2;          // LUA_NOREF
        int on_fireball_hit_ref = -2;       // LUA_NOREF
        int on_player_collide_ref = -2;     // LUA_NOREF
        int on_entity_collide_ref = -2;     // LUA_NOREF
        int on_clear_ref = -2;              // LUA_NOREF
    };

    // Registra un componente globalmente (una vez por nombre).
    static void RegisterComponent(const std::string& name, const ComponentDef& def);

    // Obtiene la definición de un componente registrado (nullptr si no existe).
    static const ComponentDef* GetComponentDef(const std::string& name);

    // Aplica un componente a una instancia específica (per-instance, no global).
    static void AddComponent(int32 dynamic_id, const std::string& name);

    // Quita un componente de una instancia específica.
    static void RemoveComponent(int32 dynamic_id, const std::string& name);

    // Consulta si una instancia tiene un componente.
    static bool HasComponent(int32 dynamic_id, const std::string& name);

    // Lista los nombres de componentes de una instancia.
    static std::vector<std::string> GetComponents(int32 dynamic_id);

    // Lista los nombres de todos los componentes registrados.
    static std::vector<std::string> ListComponents();

    // Suma los behavior_flags de todos los componentes de una instancia.
    static uint32 GetComponentBehaviorFlags(int32 dynamic_id);

    // Limpia solo los componentes adjuntos a instancias (llamado en level load).
    // Mantiene intactas las definiciones registradas por mods en g_components.
    static void ClearEntityComponents();

    // Limpia todos los componentes y sus definiciones (llamado en shutdown).
    // Si se pasa L, libera las referencias Lua de los callbacks.
    static void ClearAllComponents(lua_State* L = nullptr);
};
