#include "common_rtl.h"
#include "entity.h"
#include "entity_manager.h"
#include "event_system.h"
#include "sprite_registry.h"
#include "funcs.h"
#include <algorithm>
#include <cmath>

// Dynamic AOS sprite backing store decoupled from g_ram[12] (truly unlimited int32 slots).
std::vector<SpriteSlot> g_sprite_slots;
std::vector<uint8> g_spr_decrementing_table1fe2;
std::vector<uint8> g_spr_unused_table1fd6;

int32 g_spr_current_slotid_i32 = 0;
int32 g_spr_second_tracked_sprite_index_i32 = 0;
int32 g_spr_yoshi_slot_index_i32 = 0;
int32 g_spr_lakitu_cloud_slot_index_i32 = 0;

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
        if (active_entities[i] && active_entities[i] != legacy_entities[i].get() &&
            !active_entities[i]->is_dynamic) {
            delete active_entities[i];
        }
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
        // Dynamic entities are owned by EntityManager; detach without deleting.
        if (active_entities[slot]->is_dynamic) {
            active_entities[slot] = legacy_entities[slot].get();
            return;
        }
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

void Entity::SyncToSlot() {
    if (slot < 0)
        return;
    Sprite s(slot);
    // Align entity's bottom (y + height) with SMW's clipping-0 floor probe
    // (ypos + 16) without negative offset underflow near y = 0.
    const float foot_offset = (height > 16.0f) ? (height - 16.0f) : 0.0f;
    const float sx = x;
    const float sy = y + foot_offset;

    const float fx_floor = std::floor(sx);
    const float fy_floor = std::floor(sy);
    int32 x_int = static_cast<int32>(fx_floor);
    int32 y_int = static_cast<int32>(fy_floor);
    long x_sub = std::lround((sx - fx_floor) * 256.0f);
    long y_sub = std::lround((sy - fy_floor) * 256.0f);
    if (x_sub >= 256) { ++x_int; x_sub -= 256; }
    if (y_sub >= 256) { ++y_int; y_sub -= 256; }

    s.set_xpos(static_cast<uint16>(x_int));
    s.set_ypos(static_cast<uint16>(y_int));
    s.sub_xpos() = static_cast<uint8>(std::clamp(x_sub, 0L, 255L));
    s.sub_ypos() = static_cast<uint8>(std::clamp(y_sub, 0L, 255L));

    long vx_fixed = std::clamp(std::lround(vx * 16.0f), -128L, 127L);
    long vy_fixed = std::clamp(std::lround(vy * 16.0f), -128L, 127L);
    s.xspeed() = static_cast<uint8>(static_cast<int8>(vx_fixed));
    s.yspeed() = static_cast<uint8>(static_cast<int8>(vy_fixed));
}

void Entity::SyncFromSlot() {
    if (slot < 0)
        return;
    Sprite s(slot);
    const float foot_offset = (height > 16.0f) ? (height - 16.0f) : 0.0f;
    x = static_cast<float>(static_cast<int16>(s.xpos())) + static_cast<float>(s.sub_xpos()) / 256.0f;
    y = static_cast<float>(static_cast<int16>(s.ypos())) + static_cast<float>(s.sub_ypos()) / 256.0f - foot_offset;
    vx = static_cast<float>(static_cast<int8>(s.xspeed())) / 16.0f;
    vy = static_cast<float>(static_cast<int8>(s.yspeed())) / 16.0f;
    // Inherit vertical flip set by vanilla routines (e.g. SprStatus02_Dead sets table15f6 |= 0x80)
    // without clobbering a flip_y explicitly requested by Lua when property_bits190f doesn't set it.
    if ((s.current_status() == 2 || s.current_status() == 5) &&
        (s.table15f6() & 0x80) != 0) {
        flip_y = true;
    }
}
