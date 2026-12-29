#include "common_rtl.h"
#include "entity.h"
#include "entity_manager.h"
#include "event_system.h"
#include "sprite_registry.h"
#include "funcs.h"

// Dynamic AOS sprite backing store decoupled from g_ram[12] (truly unlimited int32 slots).
std::vector<SpriteSlot> g_sprite_slots;
std::vector<uint8> g_spr_decrementing_table1fe2;
std::vector<uint8> g_spr_unused_table1fd6;

int32 g_spr_current_slotid_i32 = 0;
int32 g_spr_second_tracked_sprite_index_i32 = 0;
int32 g_spr_yoshi_slot_index_i32 = 0;
int32 g_spr_lakitu_cloud_slot_index_i32 = 0;
int32 g_player_disable_object_interaction_flag_i32 = 0;

// One entity pointer per sprite slot.
std::vector<Entity*> active_entities;

// Pointer-stable default entity instances used for non-migrated sprites.
std::vector<std::unique_ptr<Entity>> legacy_entities;

void SpritePool::Initialize() {
    if (g_sprite_slots.empty()) {
        EnsureSize(kInitialSlots);
    }
}

void SpritePool::EnsureSize(size_t needed) {
    size_t old_size = g_sprite_slots.size();
    if (needed <= old_size)
        return;

    g_sprite_slots.resize(needed);
    g_spr_decrementing_table1fe2.resize(needed, 0);
    g_spr_unused_table1fd6.resize(needed, 0);
    legacy_entities.reserve(needed);
    active_entities.resize(needed, nullptr);
    for (size_t i = old_size; i < needed; ++i) {
        legacy_entities.emplace_back(new Entity(static_cast<int32>(i)));
        active_entities[i] = legacy_entities[i].get();
    }
    EntityManager::EnsureSlotCapacity(needed);
}

int32 SpritePool::AllocateSlot(bool prefer_extended) {
    if (g_sprite_slots.empty())
        Initialize();

    const size_t n = g_sprite_slots.size();
    if (prefer_extended) {
        for (size_t i = 12; i < n; ++i) {
            if (g_sprite_slots[i].current_status == 0)
                return static_cast<int32>(i);
        }
    }
    for (size_t i = 0; i < (prefer_extended ? (n < 12 ? n : 12) : n); ++i) {
        if (g_sprite_slots[i].current_status == 0)
            return static_cast<int32>(i);
    }
    // Pool is full: grow dynamically with NO fixed upper limit!
    EnsureSize(n + 1);
    return static_cast<int32>(n);
}

void InitActiveEntities() {
    SpritePool::Initialize();
    for (size_t i = 0; i < active_entities.size(); ++i) {
        if (active_entities[i] && active_entities[i] != legacy_entities[i].get())
            delete active_entities[i];
        active_entities[i] = legacy_entities[i].get();
    }
    EntityManager::Initialize();
}

void ResetEntitySlot(int32 slot) {
    if (slot < 0)
        return;
    if (static_cast<size_t>(slot) >= active_entities.size())
        SpritePool::EnsureSize(static_cast<size_t>(slot) + 1);
    EntityManager::ClearSlotHooks(slot);
    if (active_entities[slot]) {
        uint8 old_id = active_entities[slot]->sprite_id;
        active_entities[slot]->OnClear();
        if (active_entities[slot] != legacy_entities[slot].get()) {
            EventSystem::EmitSpriteClear(slot, old_id);
            delete active_entities[slot];
        }
    }
    active_entities[slot] = legacy_entities[slot].get();
}

void AssignEntityForSlot(int32 slot, uint8 sprite_id) {
    ResetEntitySlot(slot);
    if (Entity* e = CreateEntityForSpriteId(sprite_id, slot)) {
        active_entities[slot] = e;
    }
    EventSystem::EmitSpriteInit(slot, sprite_id);
}

// -----------------------------------------------------------------------------
// Entity subclass implementations (exact 1:1 delegation to legacy routines)
// -----------------------------------------------------------------------------

void NakedKoopaEntity::Init()   { SprXXX_Generic_Init_StandardSpritesInit(slot); }
void NakedKoopaEntity::Update() { SprXXX_Generic_NakedKoopaEntry(slot); }

void GenericEnemyEntity::Init()   { SprXXX_Generic_Init_StandardSpritesInit(slot); }
void GenericEnemyEntity::Update() { SprXXX_Generic_SpinyEntry(slot); }

void BobOmbEntity::Init()   { Spr06F_DinoTorch_Init_01855D(slot); }
void BobOmbEntity::Update() { SprXXX_Generic_BobOmbEntry(slot); }

void KeyholeEntity::Init()   { Spr00E_Keyhole_Init(slot); }
void KeyholeEntity::Update() { Spr00E_Keyhole(slot); }

void ParaGoombaEntity::Init()   { SprXXX_Generic_Init_StandardSpritesInit(slot); }
void ParaGoombaEntity::Update() { Spr010_ParaGoomba(slot); }

void BulletBillEntity::Init()   { Spr01C_BulletBill_Init(slot); }
void BulletBillEntity::Update() { Spr01C_BulletBill(slot); }

void LakituEntity::Init()   { Spr01E_Lakitu_Init(slot); }
void LakituEntity::Update() { Spr01E_Lakitu(slot); }

void ThwompEntity::Init()   { Spr026_Thwomp_Init(slot); }
void ThwompEntity::Update() { Spr026_Thwomp(slot); }

void YoshiEntity::Init()   { Spr035_Yoshi_Init(slot); }
void YoshiEntity::Update() { Spr035_Yoshi(slot); }

void PSwitchEntity::Init()   { Spr03E_PSwitch_Init(slot); }
void PSwitchEntity::Update() { Spr03E_PSwitch(slot); }

void GoalSphereEntity::Init()   { Spr035_Yoshi_Init_Return(slot); }
void GoalSphereEntity::Update() { Spr04A_GoalSphere(slot); }

void PowerUpEntity::Init() { Spr076_Star_Init(slot); }
void PowerUpEntity::Update() {
    if (sprite_id == 0x75)
        SprXXX_PowerUps_FireFlowerEntry(slot);
    else
        SprXXX_PowerUps_StarEntry(slot);
}

void FeatherEntity::Init()   { Spr076_Star_Init(slot); }
void FeatherEntity::Update() { Spr077_Feather(slot); }

void KeyEntity::Init()   { Spr080_Key_Init(slot); }
void KeyEntity::Update() { Spr080_Key(slot); }

Entity* CreateEntityForSpriteId(uint8 sprite_id, int32 slot) {
    if (Entity* custom = SpriteRegistry::Create(sprite_id, slot))
        return custom;
    switch (sprite_id) {
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x03:
        return new NakedKoopaEntity(slot, sprite_id);
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x0F:
        return new GenericEnemyEntity(slot, sprite_id);
    case 0x0D:
        return new BobOmbEntity(slot);
    case 0x0E:
        return new KeyholeEntity(slot);
    case 0x10:
        return new ParaGoombaEntity(slot);
    case 0x1C:
        return new BulletBillEntity(slot);
    case 0x1E:
        return new LakituEntity(slot);
    case 0x26:
        return new ThwompEntity(slot);
    case 0x35:
        return new YoshiEntity(slot);
    case 0x3E:
        return new PSwitchEntity(slot);
    case 0x4A:
        return new GoalSphereEntity(slot);
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x78:
        return new PowerUpEntity(slot, sprite_id);
    case 0x77:
        return new FeatherEntity(slot);
    case 0x80:
        return new KeyEntity(slot);
    default:
        return CreateLegacyTableEntity(sprite_id, slot);
    }
}
