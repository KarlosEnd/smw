#include "common_rtl.h"
#include "entity.h"
#include "funcs.h"

// Auto-generated OOP Entity subclasses covering all remaining SMW sprite IDs
// (0x00..0xC8). Each class delegates 1:1 to the exact original Init/Update
// routines from kUnk_1817d and kSprStatus08SpriteNormalPtrs so behavior is
// 100% identical to C while giving every sprite type a real C++ Entity class.

// Sprite ID(s): 0x08
class Generic_GreenParaKoopaEntry_08Entity final : public Entity {
public:
    Generic_GreenParaKoopaEntry_08Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_StandardSpritesInit(slot); }
    void Update() override { SprXXX_Generic_GreenParaKoopaEntry(slot); }
};

// Sprite ID(s): 0x09
class Generic_GreenParaKoopaEntry_09Entity final : public Entity {
public:
    Generic_GreenParaKoopaEntry_09Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init(slot); }
    void Update() override { SprXXX_Generic_GreenParaKoopaEntry(slot); }
};

// Sprite ID(s): 0x0A
class Generic_VerticalRedParaKoopaEntry_0AEntity final : public Entity {
public:
    Generic_VerticalRedParaKoopaEntry_0AEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_StandardSpritesInit(slot); }
    void Update() override { SprXXX_Generic_VerticalRedParaKoopaEntry(slot); }
};

// Sprite ID(s): 0x0B
class Generic_HorizontalRedParaKoopaEntry_0BEntity final : public Entity {
public:
    Generic_HorizontalRedParaKoopaEntry_0BEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_StandardSpritesInit(slot); }
    void Update() override { SprXXX_Generic_HorizontalRedParaKoopaEntry(slot); }
};

// Sprite ID(s): 0x0C, 0x11, 0x13
class Generic_SpinyEntry_0CEntity final : public Entity {
public:
    Generic_SpinyEntry_0CEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_StandardSpritesInit(slot); }
    void Update() override { SprXXX_Generic_SpinyEntry(slot); }
};

// Sprite ID(s): 0x12
class Unused_Init_Return_12Entity final : public Entity {
public:
    Unused_Init_Return_12Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr012_Unused_Init(slot); }
    void Update() override { Spr012_Unused_Init_Return(slot); }
};

// Sprite ID(s): 0x14
class SpinyEgg_14Entity final : public Entity {
public:
    SpinyEgg_14Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_StandardSpritesInit(slot); }
    void Update() override { Spr014_SpinyEgg(slot); }
};

// Sprite ID(s): 0x15
class VerticalCheepCheep_15Entity final : public Entity {
public:
    VerticalCheepCheep_15Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_FixedMovementCheepCheep_Init_Return(slot); }
    void Update() override { Spr016_VerticalCheepCheep(slot); }
};

// Sprite ID(s): 0x16
class VerticalCheepCheep_16Entity final : public Entity {
public:
    VerticalCheepCheep_16Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr016_VerticalCheepCheep_Init(slot); }
    void Update() override { Spr016_VerticalCheepCheep(slot); }
};

// Sprite ID(s): 0x17
class GeneratorCheepCheep_17Entity final : public Entity {
public:
    GeneratorCheepCheep_17Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr017_GeneratorCheepCheep_Init(slot); }
    void Update() override { Spr017_GeneratorCheepCheep(slot); }
};

// Sprite ID(s): 0x18
class SurfaceJumpingCheepCheep_18Entity final : public Entity {
public:
    SurfaceJumpingCheepCheep_18Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr017_GeneratorCheepCheep_Init(slot); }
    void Update() override { Spr018_SurfaceJumpingCheepCheep(slot); }
};

// Sprite ID(s): 0x19
class PSwitch_19Entity final : public Entity {
public:
    PSwitch_19Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr019_DisplayMessage_Init(slot); }
    void Update() override { Spr03E_PSwitch(slot); }
};

// Sprite ID(s): 0x1A
class ClassicPiranhaPlant_1AEntity final : public Entity {
public:
    ClassicPiranhaPlant_1AEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_RegularPiranhaPlant_Init_ShiftSpriteDown(slot); }
    void Update() override { Spr01A_ClassicPiranhaPlant(slot); }
};

// Sprite ID(s): 0x1B, 0x7C, 0xA1, 0xA2, 0xA8, 0xAE, 0xB2, 0xB7, 0xB8, 0xB9, 0xBB, 0xBE, 0xC4, 0xC7, 0xC8
class SprStatus08_Return_1BEntity final : public Entity {
public:
    SprStatus08_Return_1BEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0x1D
class HoppingFlame_1DEntity final : public Entity {
public:
    HoppingFlame_1DEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_StandardSpritesInit(slot); }
    void Update() override { Spr01D_HoppingFlame(slot); }
};

// Sprite ID(s): 0x1F
class MagiKoopa_1FEntity final : public Entity {
public:
    MagiKoopa_1FEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr01F_MagiKoopa_Init(slot); }
    void Update() override { Spr01F_MagiKoopa(slot); }
};

// Sprite ID(s): 0x20
class Magic_20Entity final : public Entity {
public:
    Magic_20Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_Return(slot); }
    void Update() override { Spr020_Magic(slot); }
};

// Sprite ID(s): 0x21
class PowerUps_StarEntry_21Entity final : public Entity {
public:
    PowerUps_StarEntry_21Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_MakeSpriteFacePlayerV(slot); }
    void Update() override { SprXXX_PowerUps_StarEntry(slot); }
};

// Sprite ID(s): 0x22, 0x23
class NetKoopas_22Entity final : public Entity {
public:
    NetKoopas_22Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_NetKoopas_Init_VerticalNetKoopaEntry(slot); }
    void Update() override { SprXXX_NetKoopas(slot); }
};

// Sprite ID(s): 0x24, 0x25
class NetKoopas_24Entity final : public Entity {
public:
    NetKoopas_24Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_NetKoopas_Init_HorizontalNetKoopaEntry(slot); }
    void Update() override { SprXXX_NetKoopas(slot); }
};

// Sprite ID(s): 0x27
class Thwimp_27Entity final : public Entity {
public:
    Thwimp_27Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr026_Thwomp_Init_Return(slot); }
    void Update() override { Spr027_Thwimp(slot); }
};

// Sprite ID(s): 0x28
class NonBossBoos_BigBooEntry_28Entity final : public Entity {
public:
    NonBossBoos_BigBooEntry_28Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Eeries_Init_SetInitialFrameCounter(slot); }
    void Update() override { SprXXX_NonBossBoos_BigBooEntry(slot); }
};

// Sprite ID(s): 0x29
class KoopaKids_29Entity final : public Entity {
public:
    KoopaKids_29Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr029_KoopaKids_Init(slot); }
    void Update() override { Spr029_KoopaKids(slot); }
};

// Sprite ID(s): 0x2A
class ClassicPiranhaPlant_2AEntity final : public Entity {
public:
    ClassicPiranhaPlant_2AEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_RegularPiranhaPlant_Init(slot); }
    void Update() override { Spr01A_ClassicPiranhaPlant(slot); }
};

// Sprite ID(s): 0x2B
class SumoLightning_2BEntity final : public Entity {
public:
    SumoLightning_2BEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr02B_SumoLightning(slot); }
};

// Sprite ID(s): 0x2C
class YoshiEgg_2CEntity final : public Entity {
public:
    YoshiEgg_2CEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr02C_YoshiEgg_Init(slot); }
    void Update() override { Spr02C_YoshiEgg(slot); }
};

// Sprite ID(s): 0x2D
class Key_Init_2DEntity final : public Entity {
public:
    Key_Init_2DEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr080_Key_Init(slot); }
    void Update() override { SprStatus08_Return(slot); }
};

// Sprite ID(s): 0x2E
class Sparky_2EEntity final : public Entity {
public:
    Sparky_2EEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_WallFollowers_Init_SpikeTopEntry(slot); }
    void Update() override { Spr0A5_Sparky(slot); }
};

// Sprite ID(s): 0x2F
class PortableSpringboard_2FEntity final : public Entity {
public:
    PortableSpringboard_2FEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr02F_PortableSpringboard(slot); }
};

// Sprite ID(s): 0x30, 0x31, 0x32
class BonyBeetle_30Entity final : public Entity {
public:
    BonyBeetle_30Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_MakeSpriteFacePlayerV(slot); }
    void Update() override { Spr031_BonyBeetle(slot); }
};

// Sprite ID(s): 0x33
class Podoboo_33Entity final : public Entity {
public:
    Podoboo_33Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr033_Podoboo_Init(slot); }
    void Update() override { Spr033_Podoboo(slot); }
};

// Sprite ID(s): 0x34
class LudwigFireball_34Entity final : public Entity {
public:
    LudwigFireball_34Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr034_LudwigFireball(slot); }
};

// Sprite ID(s): 0x36
class SprStatus08_Return_36Entity final : public Entity {
public:
    SprStatus08_Return_36Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { /* no-op (NULL in legacy table) */ }
};

// Sprite ID(s): 0x37
class NonBossBoos_BooEntry_37Entity final : public Entity {
public:
    NonBossBoos_BooEntry_37Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Eeries_Init_SetInitialFrameCounter(slot); }
    void Update() override { SprXXX_NonBossBoos_BooEntry(slot); }
};

// Sprite ID(s): 0x38, 0x39
class Eeries_38Entity final : public Entity {
public:
    Eeries_38Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Eeries_Init(slot); }
    void Update() override { SprXXX_Eeries(slot); }
};

// Sprite ID(s): 0x3A, 0x3B
class Sparky_3AEntity final : public Entity {
public:
    Sparky_3AEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_WallFollowers_Init_01841B(slot); }
    void Update() override { Spr0A5_Sparky(slot); }
};

// Sprite ID(s): 0x3C
class Sparky_3CEntity final : public Entity {
public:
    Sparky_3CEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_WallFollowers_Init_WallFollowUrchinEntry(slot); }
    void Update() override { Spr0A5_Sparky(slot); }
};

// Sprite ID(s): 0x3D
class RipVanFish_3DEntity final : public Entity {
public:
    RipVanFish_3DEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_WallFollowers_Init_RipVanFishEntry(slot); }
    void Update() override { Spr03D_RipVanFish(slot); }
};

// Sprite ID(s): 0x3F, 0x40
class ParachuteGoomba_3FEntity final : public Entity {
public:
    ParachuteGoomba_3FEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr03F_ParachuteGoomba(slot); }
};

// Sprite ID(s): 0x41, 0x42, 0x43
class Dolphins_41Entity final : public Entity {
public:
    Dolphins_41Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr081_ChangingItem_Init_Return(slot); }
    void Update() override { SprXXX_Dolphins(slot); }
};

// Sprite ID(s): 0x44
class TorpedoTed_44Entity final : public Entity {
public:
    TorpedoTed_44Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr081_ChangingItem_Init_Return(slot); }
    void Update() override { Spr044_TorpedoTed(slot); }
};

// Sprite ID(s): 0x45
class DirectionalCoins_45Entity final : public Entity {
public:
    DirectionalCoins_45Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr045_DirectionalCoins(slot); }
};

// Sprite ID(s): 0x46
class DigginChuck_46Entity final : public Entity {
public:
    DigginChuck_46Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr095_ClappinChuck_Init_DigginChuckEntry(slot); }
    void Update() override { Spr046_DigginChuck(slot); }
};

// Sprite ID(s): 0x47
class SwimmingAndJumpingCheepCheep_47Entity final : public Entity {
public:
    SwimmingAndJumpingCheepCheep_47Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr035_Yoshi_Init_Return(slot); }
    void Update() override { Spr047_SwimmingAndJumpingCheepCheep(slot); }
};

// Sprite ID(s): 0x48
class DigginChuckRock_48Entity final : public Entity {
public:
    DigginChuckRock_48Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr035_Yoshi_Init_Return(slot); }
    void Update() override { Spr048_DigginChuckRock(slot); }
};

// Sprite ID(s): 0x49
class ShiftingPipe_49Entity final : public Entity {
public:
    ShiftingPipe_49Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr049_ShiftingPipe_Init(slot); }
    void Update() override { Spr049_ShiftingPipe(slot); }
};

// Sprite ID(s): 0x4B
class PipeLakitu_4BEntity final : public Entity {
public:
    PipeLakitu_4BEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_RegularPiranhaPlant_Init_ShiftSpriteDown(slot); }
    void Update() override { Spr04B_PipeLakitu(slot); }
};

// Sprite ID(s): 0x4C
class ExplodingBlock_4CEntity final : public Entity {
public:
    ExplodingBlock_4CEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr04C_ExplodingBlock_Init_MainV(slot); }
    void Update() override { Spr04C_ExplodingBlock(slot); }
};

// Sprite ID(s): 0x4D, 0x4E
class LedgeMontyMole_4DEntity final : public Entity {
public:
    LedgeMontyMole_4DEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr01E_Lakitu_Init_SetLakituType(slot); }
    void Update() override { Spr04E_LedgeMontyMole(slot); }
};

// Sprite ID(s): 0x4F, 0x50
class JumpingPiranhaPlant_4FEntity final : public Entity {
public:
    JumpingPiranhaPlant_4FEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_RegularPiranhaPlant_Init_ShiftSpriteDown(slot); }
    void Update() override { Spr04F_JumpingPiranhaPlant(slot); }
};

// Sprite ID(s): 0x51, 0xAB, 0xBF, 0xC2, 0xC3, 0xC5
class Generic_Init_MakeSpriteFacePlayerV_51Entity final : public Entity {
public:
    Generic_Init_MakeSpriteFacePlayerV_51Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_MakeSpriteFacePlayerV(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0x52
class MovingLedgeHole_52Entity final : public Entity {
public:
    MovingLedgeHole_52Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr052_MovingLedgeHole_Init(slot); }
    void Update() override { Spr052_MovingLedgeHole(slot); }
};

// Sprite ID(s): 0x53
class SprStatus08_Return_53Entity final : public Entity {
public:
    SprStatus08_Return_53Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { SprStatus08_Return(slot); }
};

// Sprite ID(s): 0x54
class ClimbingNetDoor_54Entity final : public Entity {
public:
    ClimbingNetDoor_54Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr054_ClimbingNetDoor_Init(slot); }
    void Update() override { Spr054_ClimbingNetDoor(slot); }
};

// Sprite ID(s): 0x55, 0x57
class VerticalRockPlatform_55Entity final : public Entity {
public:
    VerticalRockPlatform_55Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr057_VerticalCheckerboardPlatform_Init(slot); }
    void Update() override { Spr058_VerticalRockPlatform(slot); }
};

// Sprite ID(s): 0x56, 0x58
class VerticalRockPlatform_56Entity final : public Entity {
public:
    VerticalRockPlatform_56Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_BuoyantPlatformsAndMine_Init_Return(slot); }
    void Update() override { Spr058_VerticalRockPlatform(slot); }
};

// Sprite ID(s): 0x59
class TurnBlockBridge_HorizontalAndVerticalTurnBlockBridgeEntry_59Entity final : public Entity {
public:
    TurnBlockBridge_HorizontalAndVerticalTurnBlockBridgeEntry_59Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_BuoyantPlatformsAndMine_Init_HorizontalTurnBlockBridgeEntry(slot); }
    void Update() override { SprXXX_TurnBlockBridge_HorizontalAndVerticalTurnBlockBridgeEntry(slot); }
};

// Sprite ID(s): 0x5A
class TurnBlockBridge_HorizontalTurnBlockBridgeEntry_5AEntity final : public Entity {
public:
    TurnBlockBridge_HorizontalTurnBlockBridgeEntry_5AEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_BuoyantPlatformsAndMine_Init_HorizontalTurnBlockBridgeEntry(slot); }
    void Update() override { SprXXX_TurnBlockBridge_HorizontalTurnBlockBridgeEntry(slot); }
};

// Sprite ID(s): 0x5B, 0x5D
class BuoyantPlatformsAndMine_01B563_5BEntity final : public Entity {
public:
    BuoyantPlatformsAndMine_01B563_5BEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_BuoyantPlatformsAndMine_Init_InitFloatingPlat(slot); }
    void Update() override { SprXXX_BuoyantPlatformsAndMine_01B563(slot); }
};

// Sprite ID(s): 0x5C
class BuoyantPlatformsAndMine_01B563_5CEntity final : public Entity {
public:
    BuoyantPlatformsAndMine_01B563_5CEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_BuoyantPlatformsAndMine_Init_BuoyantCheckboardPlatformEntry(slot); }
    void Update() override { SprXXX_BuoyantPlatformsAndMine_01B563(slot); }
};

// Sprite ID(s): 0x5E
class BuoyantPlatformsAndMine_FloatingOrangePlatformEntry_5EEntity final : public Entity {
public:
    BuoyantPlatformsAndMine_FloatingOrangePlatformEntry_5EEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_BuoyantPlatformsAndMine_Init_FloatingOrangePlatformEntry(slot); }
    void Update() override { SprXXX_BuoyantPlatformsAndMine_FloatingOrangePlatformEntry(slot); }
};

// Sprite ID(s): 0x5F
class BrownChainedPlatform_5FEntity final : public Entity {
public:
    BrownChainedPlatform_5FEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr05F_BrownChainedPlatform_Init(slot); }
    void Update() override { Spr05F_BrownChainedPlatform(slot); }
};

// Sprite ID(s): 0x60
class FlatPalaceSwitch_60Entity final : public Entity {
public:
    FlatPalaceSwitch_60Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr060_FlatPalaceSwitch_Init(slot); }
    void Update() override { Spr060_FlatPalaceSwitch(slot); }
};

// Sprite ID(s): 0x61
class SkullRaft_61Entity final : public Entity {
public:
    SkullRaft_61Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr061_SkullRaft_Init(slot); }
    void Update() override { Spr061_SkullRaft(slot); }
};

// Sprite ID(s): 0x62
class LineGuided_LineFuzzyPlats_62Entity final : public Entity {
public:
    LineGuided_LineFuzzyPlats_62Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_LineGuided_Init_BrownLineGuidePlatformEntry(slot); }
    void Update() override { SprXXX_LineGuided_LineFuzzyPlats(slot); }
};

// Sprite ID(s): 0x63
class LineGuided_LineFuzzyPlats_63Entity final : public Entity {
public:
    LineGuided_LineFuzzyPlats_63Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_LineGuided_Init_CheckerboardLineGuidePlatformEntry(slot); }
    void Update() override { SprXXX_LineGuided_LineFuzzyPlats(slot); }
};

// Sprite ID(s): 0x64
class LineGuided_ChainsawEntry_64Entity final : public Entity {
public:
    LineGuided_ChainsawEntry_64Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_LineGuided_Init_LineGuideRopeEntry(slot); }
    void Update() override { SprXXX_LineGuided_ChainsawEntry(slot); }
};

// Sprite ID(s): 0x65, 0x66
class LineGuided_ChainsawEntry_65Entity final : public Entity {
public:
    LineGuided_ChainsawEntry_65Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_LineGuided_Init_ChainsawEntry(slot); }
    void Update() override { SprXXX_LineGuided_ChainsawEntry(slot); }
};

// Sprite ID(s): 0x67
class LineGuided_LineGuideGrinderEntry_67Entity final : public Entity {
public:
    LineGuided_LineGuideGrinderEntry_67Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_LineGuided_Init_ChainsawEntry(slot); }
    void Update() override { SprXXX_LineGuided_LineGuideGrinderEntry(slot); }
};

// Sprite ID(s): 0x68
class LineGuided_LineFuzzyPlats_68Entity final : public Entity {
public:
    LineGuided_LineFuzzyPlats_68Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_LineGuided_Init_ChainsawEntry(slot); }
    void Update() override { SprXXX_LineGuided_LineFuzzyPlats(slot); }
};

// Sprite ID(s): 0x69
class ParachutingEnemy_Return_69Entity final : public Entity {
public:
    ParachutingEnemy_Return_69Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_ParachutingEnemy_Return(slot); }
    void Update() override { SprXXX_ParachutingEnemy_Return(slot); }
};

// Sprite ID(s): 0x6A
class CoinGameCloud_6AEntity final : public Entity {
public:
    CoinGameCloud_6AEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr06A_CoinGameCloud(slot); }
};

// Sprite ID(s): 0x6B
class WallSpringboard_6BEntity final : public Entity {
public:
    WallSpringboard_6BEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr081_ChangingItem_Init_Return(slot); }
    void Update() override { SprXXX_WallSpringboard(slot); }
};

// Sprite ID(s): 0x6C
class WallSpringboard_6CEntity final : public Entity {
public:
    WallSpringboard_6CEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr06C_RightWallSpringboard_Init(slot); }
    void Update() override { SprXXX_WallSpringboard(slot); }
};

// Sprite ID(s): 0x6D
class DinoRhino_6DEntity final : public Entity {
public:
    DinoRhino_6DEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr06E_DinoRhino(slot); }
};

// Sprite ID(s): 0x6E, 0x6F
class DinoRhino_6EEntity final : public Entity {
public:
    DinoRhino_6EEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr06E_DinoRhino_Init(slot); }
    void Update() override { Spr06E_DinoRhino(slot); }
};

// Sprite ID(s): 0x70
class Pokey_70Entity final : public Entity {
public:
    Pokey_70Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr070_Pokey_Init(slot); }
    void Update() override { Spr070_Pokey(slot); }
};

// Sprite ID(s): 0x71, 0x72
class SuperKoopas_71Entity final : public Entity {
public:
    SuperKoopas_71Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr071_RedCapeSuperKoopa_Init(slot); }
    void Update() override { SprXXX_SuperKoopas(slot); }
};

// Sprite ID(s): 0x73
class SuperKoopas_73Entity final : public Entity {
public:
    SuperKoopas_73Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr073_GroundSuperKoopa_Init(slot); }
    void Update() override { SprXXX_SuperKoopas(slot); }
};

// Sprite ID(s): 0x79
class VineHead_79Entity final : public Entity {
public:
    VineHead_79Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_Return(slot); }
    void Update() override { Spr079_VineHead(slot); }
};

// Sprite ID(s): 0x7A
class Generic_Init_Return_7AEntity final : public Entity {
public:
    Generic_Init_Return_7AEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_Return(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0x7B
class GoalTape_7BEntity final : public Entity {
public:
    GoalTape_7BEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr07B_GoalTape_Init(slot); }
    void Update() override { Spr07B_GoalTape(slot); }
};

// Sprite ID(s): 0x7D, 0x7E, 0x7F
class Key_7DEntity final : public Entity {
public:
    Key_7DEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr080_Key(slot); }
};

// Sprite ID(s): 0x81
class PowerUps_ChangingItemEntry_81Entity final : public Entity {
public:
    PowerUps_ChangingItemEntry_81Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr081_ChangingItem_Init(slot); }
    void Update() override { SprXXX_PowerUps_ChangingItemEntry(slot); }
};

// Sprite ID(s): 0x82
class BonusGame_82Entity final : public Entity {
public:
    BonusGame_82Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr082_BonusGame_Init(slot); }
    void Update() override { Spr082_BonusGame(slot); }
};

// Sprite ID(s): 0x83, 0x84
class LeftFlyingBlock_83Entity final : public Entity {
public:
    LeftFlyingBlock_83Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr085_Unused(slot); }
    void Update() override { Spr083_LeftFlyingBlock(slot); }
};

// Sprite ID(s): 0x85
class Sprite85_85Entity final : public Entity {
public:
    Sprite85_85Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr085_Unused(slot); }
};

// Sprite ID(s): 0x86
class Wiggler_86Entity final : public Entity {
public:
    Wiggler_86Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr086_Wiggler_Init(slot); }
    void Update() override { Spr086_Wiggler(slot); }
};

// Sprite ID(s): 0x87
class LakituCloud_87Entity final : public Entity {
public:
    LakituCloud_87Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr087_LakituCloud(slot); }
};

// Sprite ID(s): 0x88
class WingedCage_88Entity final : public Entity {
public:
    WingedCage_88Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr088_WingedCage_Init(slot); }
    void Update() override { Spr088_WingedCage(slot); }
};

// Sprite ID(s): 0x89
class Layer3Smasher_89Entity final : public Entity {
public:
    Layer3Smasher_89Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr081_ChangingItem_Init_Return(slot); }
    void Update() override { Spr089_Layer3Smasher(slot); }
};

// Sprite ID(s): 0x8A
class Bird_8AEntity final : public Entity {
public:
    Bird_8AEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr08A_Bird(slot); }
};

// Sprite ID(s): 0x8B
class FireplaceSmoke_8BEntity final : public Entity {
public:
    FireplaceSmoke_8BEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr08B_FireplaceSmoke(slot); }
};

// Sprite ID(s): 0x8C
class SideExitAndFireplace_8CEntity final : public Entity {
public:
    SideExitAndFireplace_8CEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr019_DisplayMessage_Init(slot); }
    void Update() override { Spr08C_SideExitAndFireplace(slot); }
};

// Sprite ID(s): 0x8D
class GhostHouseDoor_8DEntity final : public Entity {
public:
    GhostHouseDoor_8DEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr08D_GhostHouseDoor(slot); }
};

// Sprite ID(s): 0x8E
class WarpHole_8EEntity final : public Entity {
public:
    WarpHole_8EEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr08E_WarpHole(slot); }
};

// Sprite ID(s): 0x8F
class ScalePlatform_8FEntity final : public Entity {
public:
    ScalePlatform_8FEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr08F_ScalePlatform_Init(slot); }
    void Update() override { Spr08F_ScalePlatform(slot); }
};

// Sprite ID(s): 0x90
class GreenGasBubble_90Entity final : public Entity {
public:
    GreenGasBubble_90Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_MakeSpriteFacePlayerV(slot); }
    void Update() override { Spr090_GreenGasBubble(slot); }
};

// Sprite ID(s): 0x91, 0x96
class DigginChuck_91Entity final : public Entity {
public:
    DigginChuck_91Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr091_CharginChuck_Init(slot); }
    void Update() override { Spr046_DigginChuck(slot); }
};

// Sprite ID(s): 0x92, 0x93
class DigginChuck_92Entity final : public Entity {
public:
    DigginChuck_92Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr095_ClappinChuck_Init_BouncinChuckEntry(slot); }
    void Update() override { Spr046_DigginChuck(slot); }
};

// Sprite ID(s): 0x94
class DigginChuck_94Entity final : public Entity {
public:
    DigginChuck_94Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr095_ClappinChuck_Init_WhistlinChuckEntry(slot); }
    void Update() override { Spr046_DigginChuck(slot); }
};

// Sprite ID(s): 0x95
class DigginChuck_95Entity final : public Entity {
public:
    DigginChuck_95Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr095_ClappinChuck_Init(slot); }
    void Update() override { Spr046_DigginChuck(slot); }
};

// Sprite ID(s): 0x97
class DigginChuck_97Entity final : public Entity {
public:
    DigginChuck_97Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr095_ClappinChuck_Init_PuntinChuckEntry(slot); }
    void Update() override { Spr046_DigginChuck(slot); }
};

// Sprite ID(s): 0x98
class DigginChuck_98Entity final : public Entity {
public:
    DigginChuck_98Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr095_ClappinChuck_Init_PitchinChuckEntry(slot); }
    void Update() override { Spr046_DigginChuck(slot); }
};

// Sprite ID(s): 0x99
class VolcanoLotus_99Entity final : public Entity {
public:
    VolcanoLotus_99Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr035_Yoshi_Init_Return(slot); }
    void Update() override { Spr099_VolcanoLotus(slot); }
};

// Sprite ID(s): 0x9A
class SumoBro_9AEntity final : public Entity {
public:
    SumoBro_9AEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr09A_SumoBro_Init(slot); }
    void Update() override { Spr09A_SumoBro(slot); }
};

// Sprite ID(s): 0x9B
class HammerBro_9BEntity final : public Entity {
public:
    HammerBro_9BEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr09B_HammerBro_Init(slot); }
    void Update() override { Spr09B_HammerBro(slot); }
};

// Sprite ID(s): 0x9C
class HammerBroPlatform_9CEntity final : public Entity {
public:
    HammerBroPlatform_9CEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr09C_HammerBroPlatform(slot); }
};

// Sprite ID(s): 0x9D
class BubbleWithSprite_9DEntity final : public Entity {
public:
    BubbleWithSprite_9DEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr09D_BubbleWithSprite_Init(slot); }
    void Update() override { Spr09D_BubbleWithSprite(slot); }
};

// Sprite ID(s): 0x9E
class BallNChain_9EEntity final : public Entity {
public:
    BallNChain_9EEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr09E_BallNChain_Init(slot); }
    void Update() override { Spr09E_BallNChain(slot); }
};

// Sprite ID(s): 0x9F
class BallNChain_9FEntity final : public Entity {
public:
    BallNChain_9FEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr09F_BanzaiBill_Init(slot); }
    void Update() override { Spr09E_BallNChain(slot); }
};

// Sprite ID(s): 0xA0
class ActivateBowserBattle_Init_A0Entity final : public Entity {
public:
    ActivateBowserBattle_Init_A0Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0A0_ActivateBowserBattle_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xA3
class BallNChain_A3Entity final : public Entity {
public:
    BallNChain_A3Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr09E_BallNChain_Init_GreyChainedPlatformEntry(slot); }
    void Update() override { Spr09E_BallNChain(slot); }
};

// Sprite ID(s): 0xA4
class BuoyantPlatformsAndMine_SpikeBallEntry_A4Entity final : public Entity {
public:
    BuoyantPlatformsAndMine_SpikeBallEntry_A4Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_BuoyantPlatformsAndMine_Init_SpikeBallEntry(slot); }
    void Update() override { SprXXX_BuoyantPlatformsAndMine_SpikeBallEntry(slot); }
};

// Sprite ID(s): 0xA5, 0xA6
class Sparky_A5Entity final : public Entity {
public:
    Sparky_A5Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_WallFollowers_Init_SparkyEntry(slot); }
    void Update() override { Spr0A5_Sparky(slot); }
};

// Sprite ID(s): 0xA7
class IggyBall_A7Entity final : public Entity {
public:
    IggyBall_A7Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr0A7_IggyBall(slot); }
};

// Sprite ID(s): 0xA9
class Reznor_Init_A9Entity final : public Entity {
public:
    Reznor_Init_A9Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0A9_Reznor_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xAA
class Fishbone_Init_AAEntity final : public Entity {
public:
    Fishbone_Init_AAEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0AA_Fishbone_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xAC
class DownFirstWoodenSpike_Init_ACEntity final : public Entity {
public:
    DownFirstWoodenSpike_Init_ACEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0AC_DownFirstWoodenSpike_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xAD
class UpDownFirstWoodenSpike_Init_ADEntity final : public Entity {
public:
    UpDownFirstWoodenSpike_Init_ADEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0AD_UpDownFirstWoodenSpike_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xAF
class NonBossBoos_BooEntry_AFEntity final : public Entity {
public:
    NonBossBoos_BooEntry_AFEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { SprXXX_NonBossBoos_BooEntry(slot); }
};

// Sprite ID(s): 0xB0, 0xB6
class ReflectingEnemy_Init_B0Entity final : public Entity {
public:
    ReflectingEnemy_Init_B0Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_ReflectingEnemy_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xB1
class CreateEatBlock_Init_B1Entity final : public Entity {
public:
    CreateEatBlock_Init_B1Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0B1_CreateEatBlock_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xB3
class BowserStatueFire_Init_B3Entity final : public Entity {
public:
    BowserStatueFire_Init_B3Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0B3_BowserStatueFire_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xB4
class NonLineGuideGrinder_B4Entity final : public Entity {
public:
    NonLineGuideGrinder_B4Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprXXX_Generic_Init_MakeSpriteFacePlayerV(slot); }
    void Update() override { Spr0B4_NonLineGuideGrinder(slot); }
};

// Sprite ID(s): 0xB5
class Podoboo_B5Entity final : public Entity {
public:
    Podoboo_B5Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { SprStatus08_Return(slot); }
    void Update() override { Spr033_Podoboo(slot); }
};

// Sprite ID(s): 0xBA
class TimedPlatform_Init_BAEntity final : public Entity {
public:
    TimedPlatform_Init_BAEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0BA_TimedPlatform_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xBC
class BowserStatue_Init_BCEntity final : public Entity {
public:
    BowserStatue_Init_BCEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0BC_BowserStatue_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xBD
class SlidingNakedBlueKoopa_Init_BDEntity final : public Entity {
public:
    SlidingNakedBlueKoopa_Init_BDEntity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0BD_SlidingNakedBlueKoopa_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xC0
class SinkingLavaPlatform_Init_C0Entity final : public Entity {
public:
    SinkingLavaPlatform_Init_C0Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0C0_SinkingLavaPlatform_Init(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xC1
class Lakitu_Init_SetLakituType_C1Entity final : public Entity {
public:
    Lakitu_Init_SetLakituType_C1Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr01E_Lakitu_Init_SetLakituType(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

// Sprite ID(s): 0xC6
class SinkingLavaPlatform_Init_Return_C6Entity final : public Entity {
public:
    SinkingLavaPlatform_Init_Return_C6Entity(int32 k, uint8 id) : Entity(k, id) {}
    void Init() override { Spr0C0_SinkingLavaPlatform_Init_Return(slot); }
    void Update() override { HandleExtraSprites(slot); }
};

Entity* CreateLegacyTableEntity(uint8 sprite_id, int32 slot) {
    switch (sprite_id) {
    case 0x08: return new Generic_GreenParaKoopaEntry_08Entity(slot, sprite_id);
    case 0x09: return new Generic_GreenParaKoopaEntry_09Entity(slot, sprite_id);
    case 0x0A: return new Generic_VerticalRedParaKoopaEntry_0AEntity(slot, sprite_id);
    case 0x0B: return new Generic_HorizontalRedParaKoopaEntry_0BEntity(slot, sprite_id);
    case 0x0C: return new Generic_SpinyEntry_0CEntity(slot, sprite_id);
    case 0x11: return new Generic_SpinyEntry_0CEntity(slot, sprite_id);
    case 0x13: return new Generic_SpinyEntry_0CEntity(slot, sprite_id);
    case 0x12: return new Unused_Init_Return_12Entity(slot, sprite_id);
    case 0x14: return new SpinyEgg_14Entity(slot, sprite_id);
    case 0x15: return new VerticalCheepCheep_15Entity(slot, sprite_id);
    case 0x16: return new VerticalCheepCheep_16Entity(slot, sprite_id);
    case 0x17: return new GeneratorCheepCheep_17Entity(slot, sprite_id);
    case 0x18: return new SurfaceJumpingCheepCheep_18Entity(slot, sprite_id);
    case 0x19: return new PSwitch_19Entity(slot, sprite_id);
    case 0x1A: return new ClassicPiranhaPlant_1AEntity(slot, sprite_id);
    case 0x1B: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0x7C: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xA1: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xA2: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xA8: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xAE: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xB2: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xB7: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xB8: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xB9: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xBB: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xBE: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xC4: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xC7: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0xC8: return new SprStatus08_Return_1BEntity(slot, sprite_id);
    case 0x1D: return new HoppingFlame_1DEntity(slot, sprite_id);
    case 0x1F: return new MagiKoopa_1FEntity(slot, sprite_id);
    case 0x20: return new Magic_20Entity(slot, sprite_id);
    case 0x21: return new PowerUps_StarEntry_21Entity(slot, sprite_id);
    case 0x22: return new NetKoopas_22Entity(slot, sprite_id);
    case 0x23: return new NetKoopas_22Entity(slot, sprite_id);
    case 0x24: return new NetKoopas_24Entity(slot, sprite_id);
    case 0x25: return new NetKoopas_24Entity(slot, sprite_id);
    case 0x27: return new Thwimp_27Entity(slot, sprite_id);
    case 0x28: return new NonBossBoos_BigBooEntry_28Entity(slot, sprite_id);
    case 0x29: return new KoopaKids_29Entity(slot, sprite_id);
    case 0x2A: return new ClassicPiranhaPlant_2AEntity(slot, sprite_id);
    case 0x2B: return new SumoLightning_2BEntity(slot, sprite_id);
    case 0x2C: return new YoshiEgg_2CEntity(slot, sprite_id);
    case 0x2D: return new Key_Init_2DEntity(slot, sprite_id);
    case 0x2E: return new Sparky_2EEntity(slot, sprite_id);
    case 0x2F: return new PortableSpringboard_2FEntity(slot, sprite_id);
    case 0x30: return new BonyBeetle_30Entity(slot, sprite_id);
    case 0x31: return new BonyBeetle_30Entity(slot, sprite_id);
    case 0x32: return new BonyBeetle_30Entity(slot, sprite_id);
    case 0x33: return new Podoboo_33Entity(slot, sprite_id);
    case 0x34: return new LudwigFireball_34Entity(slot, sprite_id);
    case 0x36: return new SprStatus08_Return_36Entity(slot, sprite_id);
    case 0x37: return new NonBossBoos_BooEntry_37Entity(slot, sprite_id);
    case 0x38: return new Eeries_38Entity(slot, sprite_id);
    case 0x39: return new Eeries_38Entity(slot, sprite_id);
    case 0x3A: return new Sparky_3AEntity(slot, sprite_id);
    case 0x3B: return new Sparky_3AEntity(slot, sprite_id);
    case 0x3C: return new Sparky_3CEntity(slot, sprite_id);
    case 0x3D: return new RipVanFish_3DEntity(slot, sprite_id);
    case 0x3F: return new ParachuteGoomba_3FEntity(slot, sprite_id);
    case 0x40: return new ParachuteGoomba_3FEntity(slot, sprite_id);
    case 0x41: return new Dolphins_41Entity(slot, sprite_id);
    case 0x42: return new Dolphins_41Entity(slot, sprite_id);
    case 0x43: return new Dolphins_41Entity(slot, sprite_id);
    case 0x44: return new TorpedoTed_44Entity(slot, sprite_id);
    case 0x45: return new DirectionalCoins_45Entity(slot, sprite_id);
    case 0x46: return new DigginChuck_46Entity(slot, sprite_id);
    case 0x47: return new SwimmingAndJumpingCheepCheep_47Entity(slot, sprite_id);
    case 0x48: return new DigginChuckRock_48Entity(slot, sprite_id);
    case 0x49: return new ShiftingPipe_49Entity(slot, sprite_id);
    case 0x4B: return new PipeLakitu_4BEntity(slot, sprite_id);
    case 0x4C: return new ExplodingBlock_4CEntity(slot, sprite_id);
    case 0x4D: return new LedgeMontyMole_4DEntity(slot, sprite_id);
    case 0x4E: return new LedgeMontyMole_4DEntity(slot, sprite_id);
    case 0x4F: return new JumpingPiranhaPlant_4FEntity(slot, sprite_id);
    case 0x50: return new JumpingPiranhaPlant_4FEntity(slot, sprite_id);
    case 0x51: return new Generic_Init_MakeSpriteFacePlayerV_51Entity(slot, sprite_id);
    case 0xAB: return new Generic_Init_MakeSpriteFacePlayerV_51Entity(slot, sprite_id);
    case 0xBF: return new Generic_Init_MakeSpriteFacePlayerV_51Entity(slot, sprite_id);
    case 0xC2: return new Generic_Init_MakeSpriteFacePlayerV_51Entity(slot, sprite_id);
    case 0xC3: return new Generic_Init_MakeSpriteFacePlayerV_51Entity(slot, sprite_id);
    case 0xC5: return new Generic_Init_MakeSpriteFacePlayerV_51Entity(slot, sprite_id);
    case 0x52: return new MovingLedgeHole_52Entity(slot, sprite_id);
    case 0x53: return new SprStatus08_Return_53Entity(slot, sprite_id);
    case 0x54: return new ClimbingNetDoor_54Entity(slot, sprite_id);
    case 0x55: return new VerticalRockPlatform_55Entity(slot, sprite_id);
    case 0x57: return new VerticalRockPlatform_55Entity(slot, sprite_id);
    case 0x56: return new VerticalRockPlatform_56Entity(slot, sprite_id);
    case 0x58: return new VerticalRockPlatform_56Entity(slot, sprite_id);
    case 0x59: return new TurnBlockBridge_HorizontalAndVerticalTurnBlockBridgeEntry_59Entity(slot, sprite_id);
    case 0x5A: return new TurnBlockBridge_HorizontalTurnBlockBridgeEntry_5AEntity(slot, sprite_id);
    case 0x5B: return new BuoyantPlatformsAndMine_01B563_5BEntity(slot, sprite_id);
    case 0x5D: return new BuoyantPlatformsAndMine_01B563_5BEntity(slot, sprite_id);
    case 0x5C: return new BuoyantPlatformsAndMine_01B563_5CEntity(slot, sprite_id);
    case 0x5E: return new BuoyantPlatformsAndMine_FloatingOrangePlatformEntry_5EEntity(slot, sprite_id);
    case 0x5F: return new BrownChainedPlatform_5FEntity(slot, sprite_id);
    case 0x60: return new FlatPalaceSwitch_60Entity(slot, sprite_id);
    case 0x61: return new SkullRaft_61Entity(slot, sprite_id);
    case 0x62: return new LineGuided_LineFuzzyPlats_62Entity(slot, sprite_id);
    case 0x63: return new LineGuided_LineFuzzyPlats_63Entity(slot, sprite_id);
    case 0x64: return new LineGuided_ChainsawEntry_64Entity(slot, sprite_id);
    case 0x65: return new LineGuided_ChainsawEntry_65Entity(slot, sprite_id);
    case 0x66: return new LineGuided_ChainsawEntry_65Entity(slot, sprite_id);
    case 0x67: return new LineGuided_LineGuideGrinderEntry_67Entity(slot, sprite_id);
    case 0x68: return new LineGuided_LineFuzzyPlats_68Entity(slot, sprite_id);
    case 0x69: return new ParachutingEnemy_Return_69Entity(slot, sprite_id);
    case 0x6A: return new CoinGameCloud_6AEntity(slot, sprite_id);
    case 0x6B: return new WallSpringboard_6BEntity(slot, sprite_id);
    case 0x6C: return new WallSpringboard_6CEntity(slot, sprite_id);
    case 0x6D: return new DinoRhino_6DEntity(slot, sprite_id);
    case 0x6E: return new DinoRhino_6EEntity(slot, sprite_id);
    case 0x6F: return new DinoRhino_6EEntity(slot, sprite_id);
    case 0x70: return new Pokey_70Entity(slot, sprite_id);
    case 0x71: return new SuperKoopas_71Entity(slot, sprite_id);
    case 0x72: return new SuperKoopas_71Entity(slot, sprite_id);
    case 0x73: return new SuperKoopas_73Entity(slot, sprite_id);
    case 0x79: return new VineHead_79Entity(slot, sprite_id);
    case 0x7A: return new Generic_Init_Return_7AEntity(slot, sprite_id);
    case 0x7B: return new GoalTape_7BEntity(slot, sprite_id);
    case 0x7D: return new Key_7DEntity(slot, sprite_id);
    case 0x7E: return new Key_7DEntity(slot, sprite_id);
    case 0x7F: return new Key_7DEntity(slot, sprite_id);
    case 0x81: return new PowerUps_ChangingItemEntry_81Entity(slot, sprite_id);
    case 0x82: return new BonusGame_82Entity(slot, sprite_id);
    case 0x83: return new LeftFlyingBlock_83Entity(slot, sprite_id);
    case 0x84: return new LeftFlyingBlock_83Entity(slot, sprite_id);
    case 0x85: return new Sprite85_85Entity(slot, sprite_id);
    case 0x86: return new Wiggler_86Entity(slot, sprite_id);
    case 0x87: return new LakituCloud_87Entity(slot, sprite_id);
    case 0x88: return new WingedCage_88Entity(slot, sprite_id);
    case 0x89: return new Layer3Smasher_89Entity(slot, sprite_id);
    case 0x8A: return new Bird_8AEntity(slot, sprite_id);
    case 0x8B: return new FireplaceSmoke_8BEntity(slot, sprite_id);
    case 0x8C: return new SideExitAndFireplace_8CEntity(slot, sprite_id);
    case 0x8D: return new GhostHouseDoor_8DEntity(slot, sprite_id);
    case 0x8E: return new WarpHole_8EEntity(slot, sprite_id);
    case 0x8F: return new ScalePlatform_8FEntity(slot, sprite_id);
    case 0x90: return new GreenGasBubble_90Entity(slot, sprite_id);
    case 0x91: return new DigginChuck_91Entity(slot, sprite_id);
    case 0x96: return new DigginChuck_91Entity(slot, sprite_id);
    case 0x92: return new DigginChuck_92Entity(slot, sprite_id);
    case 0x93: return new DigginChuck_92Entity(slot, sprite_id);
    case 0x94: return new DigginChuck_94Entity(slot, sprite_id);
    case 0x95: return new DigginChuck_95Entity(slot, sprite_id);
    case 0x97: return new DigginChuck_97Entity(slot, sprite_id);
    case 0x98: return new DigginChuck_98Entity(slot, sprite_id);
    case 0x99: return new VolcanoLotus_99Entity(slot, sprite_id);
    case 0x9A: return new SumoBro_9AEntity(slot, sprite_id);
    case 0x9B: return new HammerBro_9BEntity(slot, sprite_id);
    case 0x9C: return new HammerBroPlatform_9CEntity(slot, sprite_id);
    case 0x9D: return new BubbleWithSprite_9DEntity(slot, sprite_id);
    case 0x9E: return new BallNChain_9EEntity(slot, sprite_id);
    case 0x9F: return new BallNChain_9FEntity(slot, sprite_id);
    case 0xA0: return new ActivateBowserBattle_Init_A0Entity(slot, sprite_id);
    case 0xA3: return new BallNChain_A3Entity(slot, sprite_id);
    case 0xA4: return new BuoyantPlatformsAndMine_SpikeBallEntry_A4Entity(slot, sprite_id);
    case 0xA5: return new Sparky_A5Entity(slot, sprite_id);
    case 0xA6: return new Sparky_A5Entity(slot, sprite_id);
    case 0xA7: return new IggyBall_A7Entity(slot, sprite_id);
    case 0xA9: return new Reznor_Init_A9Entity(slot, sprite_id);
    case 0xAA: return new Fishbone_Init_AAEntity(slot, sprite_id);
    case 0xAC: return new DownFirstWoodenSpike_Init_ACEntity(slot, sprite_id);
    case 0xAD: return new UpDownFirstWoodenSpike_Init_ADEntity(slot, sprite_id);
    case 0xAF: return new NonBossBoos_BooEntry_AFEntity(slot, sprite_id);
    case 0xB0: return new ReflectingEnemy_Init_B0Entity(slot, sprite_id);
    case 0xB6: return new ReflectingEnemy_Init_B0Entity(slot, sprite_id);
    case 0xB1: return new CreateEatBlock_Init_B1Entity(slot, sprite_id);
    case 0xB3: return new BowserStatueFire_Init_B3Entity(slot, sprite_id);
    case 0xB4: return new NonLineGuideGrinder_B4Entity(slot, sprite_id);
    case 0xB5: return new Podoboo_B5Entity(slot, sprite_id);
    case 0xBA: return new TimedPlatform_Init_BAEntity(slot, sprite_id);
    case 0xBC: return new BowserStatue_Init_BCEntity(slot, sprite_id);
    case 0xBD: return new SlidingNakedBlueKoopa_Init_BDEntity(slot, sprite_id);
    case 0xC0: return new SinkingLavaPlatform_Init_C0Entity(slot, sprite_id);
    case 0xC1: return new Lakitu_Init_SetLakituType_C1Entity(slot, sprite_id);
    case 0xC6: return new SinkingLavaPlatform_Init_Return_C6Entity(slot, sprite_id);
    default:
        return nullptr;
    }
}
