#include "common_rtl.h"
#include "entity.h"
#include "entity_manager.h"
#include "event_system.h"
#include "sprite_registry.h"
#include "funcs.h"

// One entity pointer per sprite slot.
Entity* active_entities[12] = {};

// Default entity instance used for all legacy (non-migrated) sprites.
// Avoids heap allocation for sprites without a dedicated subclass.
Entity legacy_entities[12] = {
    Entity(0), Entity(1), Entity(2), Entity(3),
    Entity(4), Entity(5), Entity(6), Entity(7),
    Entity(8), Entity(9), Entity(10), Entity(11)
};

void InitActiveEntities() {
    for (int i = 0; i < 12; i++) {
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
