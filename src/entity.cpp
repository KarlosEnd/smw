#include "common_rtl.h"
#include "entity.h"
#include "entity_manager.h"
#include "event_system.h"
#include "sprite_registry.h"
#include "funcs.h"

// Full AOS sprite backing store decoupled from g_ram[12].
SpriteSlot g_sprite_slots[kMaxSpriteSlots] = {};
uint8 g_spr_decrementing_table1fe2[kMaxSpriteSlots] = {};
uint8 g_spr_unused_table1fd6[kMaxSpriteSlots] = {};

// One entity pointer per sprite slot.
Entity* active_entities[kMaxSpriteSlots] = {};

// Default entity instance used for all legacy (non-migrated) sprites.
// Avoids heap allocation for sprites without a dedicated subclass.
Entity legacy_entities[kMaxSpriteSlots] = {
    Entity(0),  Entity(1),  Entity(2),  Entity(3),  Entity(4),  Entity(5),  Entity(6),  Entity(7),
    Entity(8),  Entity(9),  Entity(10), Entity(11), Entity(12), Entity(13), Entity(14), Entity(15),
    Entity(16), Entity(17), Entity(18), Entity(19), Entity(20), Entity(21), Entity(22), Entity(23),
    Entity(24), Entity(25), Entity(26), Entity(27), Entity(28), Entity(29), Entity(30), Entity(31),
    Entity(32), Entity(33), Entity(34), Entity(35), Entity(36), Entity(37), Entity(38), Entity(39),
    Entity(40), Entity(41), Entity(42), Entity(43), Entity(44), Entity(45), Entity(46), Entity(47),
    Entity(48), Entity(49), Entity(50), Entity(51), Entity(52), Entity(53), Entity(54), Entity(55),
    Entity(56), Entity(57), Entity(58), Entity(59), Entity(60), Entity(61), Entity(62), Entity(63),
};

void InitActiveEntities() {
    for (int i = 0; i < kMaxSpriteSlots; i++) {
        if (active_entities[i] && active_entities[i] != &legacy_entities[i])
            delete active_entities[i];
        active_entities[i] = &legacy_entities[i];
    }
    EntityManager::Initialize();
}

void ResetEntitySlot(uint8 slot) {
    EntityManager::ClearSlotHooks(slot);
    if (active_entities[slot]) {
        uint8 old_id = active_entities[slot]->sprite_id;
        active_entities[slot]->OnClear();
        if (active_entities[slot] != &legacy_entities[slot]) {
            EventSystem::EmitSpriteClear(slot, old_id);
            delete active_entities[slot];
        }
    }
    active_entities[slot] = &legacy_entities[slot];
}

void AssignEntityForSlot(uint8 slot, uint8 sprite_id) {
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

Entity* CreateEntityForSpriteId(uint8 sprite_id, uint8 slot) {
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
