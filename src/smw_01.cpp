#include "consts.h"
#include "funcs.h"
#include "smw_rtl.h"
#include "player.h"
#include "entity.h"
#include "entity_manager.h"
#include "event_system.h"
#include "sprite.h"
#include "ext_sprite.h"
#include "cluster_sprite.h"
#include "variables.h"
#include "collision.h"
#include "lunar_magic.h"
#include "counters.h"
#include "game_flags.h"
#include "misc_state.h"
#include "sprite_state.h"
#include "timers.h"
#include "smoke_sprite.h"
#include "graphics.h"
#include "io.h"
#include "audio_manager.h"
#include "mirror.h"
#include "palettes.h"
#include "camera.h"
#include "yoshi.h"
#include "minor_ext_sprite.h"
#include "assets/smw_assets.h"
#include "level.h"
#include "overworld.h"
#include "extra_state.h"
#include "oam_buffer.h"
#include "pc_sprite_renderer.h"


void (*kUnk_1817d[201])(uint8) = {
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &Spr06F_DinoTorch_Init_01855D,
    &Spr00E_Keyhole_Init,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &Spr012_Unused_Init,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &SprXXX_FixedMovementCheepCheep_Init_Return,
    &Spr016_VerticalCheepCheep_Init,
    &Spr017_GeneratorCheepCheep_Init,
    &Spr017_GeneratorCheepCheep_Init,
    &Spr019_DisplayMessage_Init,
    &SprXXX_RegularPiranhaPlant_Init_ShiftSpriteDown,
    &SprStatus08_Return,
    &Spr01C_BulletBill_Init,
    &SprXXX_Generic_Init_StandardSpritesInit,
    &Spr01E_Lakitu_Init,
    &Spr01F_MagiKoopa_Init,
    &SprXXX_Generic_Init_Return,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &SprXXX_NetKoopas_Init_VerticalNetKoopaEntry,
    &SprXXX_NetKoopas_Init_VerticalNetKoopaEntry,
    &SprXXX_NetKoopas_Init_HorizontalNetKoopaEntry,
    &SprXXX_NetKoopas_Init_HorizontalNetKoopaEntry,
    &Spr026_Thwomp_Init,
    &Spr026_Thwomp_Init_Return,
    &SprXXX_Eeries_Init_SetInitialFrameCounter,
    &Spr029_KoopaKids_Init,
    &SprXXX_RegularPiranhaPlant_Init,
    &SprStatus08_Return,
    &Spr02C_YoshiEgg_Init,
    &Spr080_Key_Init,
    &SprXXX_WallFollowers_Init_SpikeTopEntry,
    &SprStatus08_Return,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &Spr033_Podoboo_Init,
    &SprStatus08_Return,
    &Spr035_Yoshi_Init,
    &SprStatus08_Return,
    &SprXXX_Eeries_Init_SetInitialFrameCounter,
    &SprXXX_Eeries_Init,
    &SprXXX_Eeries_Init,
    &SprXXX_WallFollowers_Init_01841B,
    &SprXXX_WallFollowers_Init_01841B,
    &SprXXX_WallFollowers_Init_WallFollowUrchinEntry,
    &SprXXX_WallFollowers_Init_RipVanFishEntry,
    &Spr03E_PSwitch_Init,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &Spr081_ChangingItem_Init_Return,
    &Spr081_ChangingItem_Init_Return,
    &Spr081_ChangingItem_Init_Return,
    &Spr081_ChangingItem_Init_Return,
    &SprStatus08_Return,
    &Spr095_ClappinChuck_Init_DigginChuckEntry,
    &Spr035_Yoshi_Init_Return,
    &Spr035_Yoshi_Init_Return,
    &Spr049_ShiftingPipe_Init,
    &Spr035_Yoshi_Init_Return,
    &SprXXX_RegularPiranhaPlant_Init_ShiftSpriteDown,
    &Spr04C_ExplodingBlock_Init_MainV,
    &Spr01E_Lakitu_Init_SetLakituType,
    &Spr01E_Lakitu_Init_SetLakituType,
    &SprXXX_RegularPiranhaPlant_Init_ShiftSpriteDown,
    &SprXXX_RegularPiranhaPlant_Init_ShiftSpriteDown,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &Spr052_MovingLedgeHole_Init,
    &SprStatus08_Return,
    &Spr054_ClimbingNetDoor_Init,
    &Spr057_VerticalCheckerboardPlatform_Init,
    &SprXXX_BuoyantPlatformsAndMine_Init_Return,
    &Spr057_VerticalCheckerboardPlatform_Init,
    &SprXXX_BuoyantPlatformsAndMine_Init_Return,
    &SprXXX_BuoyantPlatformsAndMine_Init_HorizontalTurnBlockBridgeEntry,
    &SprXXX_BuoyantPlatformsAndMine_Init_HorizontalTurnBlockBridgeEntry,
    &SprXXX_BuoyantPlatformsAndMine_Init_InitFloatingPlat,
    &SprXXX_BuoyantPlatformsAndMine_Init_BuoyantCheckboardPlatformEntry,
    &SprXXX_BuoyantPlatformsAndMine_Init_InitFloatingPlat,
    &SprXXX_BuoyantPlatformsAndMine_Init_FloatingOrangePlatformEntry,
    &Spr05F_BrownChainedPlatform_Init,
    &Spr060_FlatPalaceSwitch_Init,
    &Spr061_SkullRaft_Init,
    &SprXXX_LineGuided_Init_BrownLineGuidePlatformEntry,
    &SprXXX_LineGuided_Init_CheckerboardLineGuidePlatformEntry,
    &SprXXX_LineGuided_Init_LineGuideRopeEntry,
    &SprXXX_LineGuided_Init_ChainsawEntry,
    &SprXXX_LineGuided_Init_ChainsawEntry,
    &SprXXX_LineGuided_Init_ChainsawEntry,
    &SprXXX_LineGuided_Init_ChainsawEntry,
    &SprXXX_ParachutingEnemy_Return,
    &SprStatus08_Return,
    &Spr081_ChangingItem_Init_Return,
    &Spr06C_RightWallSpringboard_Init,
    &SprStatus08_Return,
    &Spr06E_DinoRhino_Init,
    &Spr06E_DinoRhino_Init,
    &Spr070_Pokey_Init,
    &Spr071_RedCapeSuperKoopa_Init,
    &Spr071_RedCapeSuperKoopa_Init,
    &Spr073_GroundSuperKoopa_Init,
    &Spr076_Star_Init,
    &Spr076_Star_Init,
    &Spr076_Star_Init,
    &Spr076_Star_Init,
    &Spr076_Star_Init,
    &SprXXX_Generic_Init_Return,
    &SprXXX_Generic_Init_Return,
    &Spr07B_GoalTape_Init,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &Spr080_Key_Init,
    &Spr081_ChangingItem_Init,
    &Spr082_BonusGame_Init,
    &Spr085_Unused,
    &Spr085_Unused,
    &SprStatus08_Return,
    &Spr086_Wiggler_Init,
    &SprStatus08_Return,
    &Spr088_WingedCage_Init,
    &Spr081_ChangingItem_Init_Return,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &Spr019_DisplayMessage_Init,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &Spr08F_ScalePlatform_Init,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &Spr091_CharginChuck_Init,
    &Spr095_ClappinChuck_Init_BouncinChuckEntry,
    &Spr095_ClappinChuck_Init_BouncinChuckEntry,
    &Spr095_ClappinChuck_Init_WhistlinChuckEntry,
    &Spr095_ClappinChuck_Init,
    &Spr091_CharginChuck_Init,
    &Spr095_ClappinChuck_Init_PuntinChuckEntry,
    &Spr095_ClappinChuck_Init_PitchinChuckEntry,
    &Spr035_Yoshi_Init_Return,
    &Spr09A_SumoBro_Init,
    &Spr09B_HammerBro_Init,
    &SprStatus08_Return,
    &Spr09D_BubbleWithSprite_Init,
    &Spr09E_BallNChain_Init,
    &Spr09F_BanzaiBill_Init,
    &Spr0A0_ActivateBowserBattle_Init,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &Spr09E_BallNChain_Init_GreyChainedPlatformEntry,
    &SprXXX_BuoyantPlatformsAndMine_Init_SpikeBallEntry,
    &SprXXX_WallFollowers_Init_SparkyEntry,
    &SprXXX_WallFollowers_Init_SparkyEntry,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &Spr0A9_Reznor_Init,
    &Spr0AA_Fishbone_Init,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &Spr0AC_DownFirstWoodenSpike_Init,
    &Spr0AD_UpDownFirstWoodenSpike_Init,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &SprXXX_ReflectingEnemy_Init,
    &Spr0B1_CreateEatBlock_Init,
    &SprStatus08_Return,
    &Spr0B3_BowserStatueFire_Init,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &SprStatus08_Return,
    &SprXXX_ReflectingEnemy_Init,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &SprStatus08_Return,
    &Spr0BA_TimedPlatform_Init,
    &SprStatus08_Return,
    &Spr0BC_BowserStatue_Init,
    &Spr0BD_SlidingNakedBlueKoopa_Init,
    &SprStatus08_Return,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &Spr0C0_SinkingLavaPlatform_Init,
    &Spr01E_Lakitu_Init_SetLakituType,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &SprStatus08_Return,
    &SprXXX_Generic_Init_MakeSpriteFacePlayerV,
    &Spr0C0_SinkingLavaPlatform_Init_Return,
    &SprStatus08_Return,
    &SprStatus08_Return,
};
void (*kSprStatus08SpriteNormalPtrs[201])(uint8 k) = {
    &SprXXX_Generic_NakedKoopaEntry,
    &SprXXX_Generic_NakedKoopaEntry,
    &SprXXX_Generic_NakedKoopaEntry,
    &SprXXX_Generic_NakedKoopaEntry,
    &SprXXX_Generic_SpinyEntry,
    &SprXXX_Generic_SpinyEntry,
    &SprXXX_Generic_SpinyEntry,
    &SprXXX_Generic_SpinyEntry,
    &SprXXX_Generic_GreenParaKoopaEntry,
    &SprXXX_Generic_GreenParaKoopaEntry,
    &SprXXX_Generic_VerticalRedParaKoopaEntry,
    &SprXXX_Generic_HorizontalRedParaKoopaEntry,
    &SprXXX_Generic_SpinyEntry,
    &SprXXX_Generic_BobOmbEntry,
    &Spr00E_Keyhole,
    &SprXXX_Generic_SpinyEntry,
    &Spr010_ParaGoomba,
    &SprXXX_Generic_SpinyEntry,
    &Spr012_Unused_Init_Return,
    &SprXXX_Generic_SpinyEntry,
    &Spr014_SpinyEgg,
    &Spr016_VerticalCheepCheep,
    &Spr016_VerticalCheepCheep,
    &Spr017_GeneratorCheepCheep,
    &Spr018_SurfaceJumpingCheepCheep,
    &Spr03E_PSwitch,
    &Spr01A_ClassicPiranhaPlant,
    &HandleExtraSprites,
    &Spr01C_BulletBill,
    &Spr01D_HoppingFlame,
    &Spr01E_Lakitu,
    &Spr01F_MagiKoopa,
    &Spr020_Magic,
    &SprXXX_PowerUps_StarEntry,
    &SprXXX_NetKoopas,
    &SprXXX_NetKoopas,
    &SprXXX_NetKoopas,
    &SprXXX_NetKoopas,
    &Spr026_Thwomp,
    &Spr027_Thwimp,
    &SprXXX_NonBossBoos_BigBooEntry,
    &Spr029_KoopaKids,
    &Spr01A_ClassicPiranhaPlant,
    &Spr02B_SumoLightning,
    &Spr02C_YoshiEgg,
    &SprStatus08_Return,
    &Spr0A5_Sparky,
    &Spr02F_PortableSpringboard,
    &Spr031_BonyBeetle,
    &Spr031_BonyBeetle,
    &Spr031_BonyBeetle,
    &Spr033_Podoboo,
    &Spr034_LudwigFireball,
    &Spr035_Yoshi,
    NULL,
    &SprXXX_NonBossBoos_BooEntry,
    &SprXXX_Eeries,
    &SprXXX_Eeries,
    &Spr0A5_Sparky,
    &Spr0A5_Sparky,
    &Spr0A5_Sparky,
    &Spr03D_RipVanFish,
    &Spr03E_PSwitch,
    &Spr03F_ParachuteGoomba,
    &Spr03F_ParachuteGoomba,
    &SprXXX_Dolphins,
    &SprXXX_Dolphins,
    &SprXXX_Dolphins,
    &Spr044_TorpedoTed,
    &Spr045_DirectionalCoins,
    &Spr046_DigginChuck,
    &Spr047_SwimmingAndJumpingCheepCheep,
    &Spr048_DigginChuckRock,
    &Spr049_ShiftingPipe,
    &Spr04A_GoalSphere,
    &Spr04B_PipeLakitu,
    &Spr04C_ExplodingBlock,
    &Spr04E_LedgeMontyMole,
    &Spr04E_LedgeMontyMole,
    &Spr04F_JumpingPiranhaPlant,
    &Spr04F_JumpingPiranhaPlant,
    &HandleExtraSprites,
    &Spr052_MovingLedgeHole,
    &SprStatus08_Return,
    &Spr054_ClimbingNetDoor,
    &Spr058_VerticalRockPlatform,
    &Spr058_VerticalRockPlatform,
    &Spr058_VerticalRockPlatform,
    &Spr058_VerticalRockPlatform,
    &SprXXX_TurnBlockBridge_HorizontalAndVerticalTurnBlockBridgeEntry,
    &SprXXX_TurnBlockBridge_HorizontalTurnBlockBridgeEntry,
    &SprXXX_BuoyantPlatformsAndMine_01B563,
    &SprXXX_BuoyantPlatformsAndMine_01B563,
    &SprXXX_BuoyantPlatformsAndMine_01B563,
    &SprXXX_BuoyantPlatformsAndMine_FloatingOrangePlatformEntry,
    &Spr05F_BrownChainedPlatform,
    &Spr060_FlatPalaceSwitch,
    &Spr061_SkullRaft,
    &SprXXX_LineGuided_LineFuzzyPlats,
    &SprXXX_LineGuided_LineFuzzyPlats,
    &SprXXX_LineGuided_ChainsawEntry,
    &SprXXX_LineGuided_ChainsawEntry,
    &SprXXX_LineGuided_ChainsawEntry,
    &SprXXX_LineGuided_LineGuideGrinderEntry,
    &SprXXX_LineGuided_LineFuzzyPlats,
    &SprXXX_ParachutingEnemy_Return,
    &Spr06A_CoinGameCloud,
    &SprXXX_WallSpringboard,
    &SprXXX_WallSpringboard,
    &Spr06E_DinoRhino,
    &Spr06E_DinoRhino,
    &Spr06E_DinoRhino,
    &Spr070_Pokey,
    &SprXXX_SuperKoopas,
    &SprXXX_SuperKoopas,
    &SprXXX_SuperKoopas,
    &SprXXX_PowerUps_StarEntry,
    &SprXXX_PowerUps_FireFlowerEntry,
    &SprXXX_PowerUps_StarEntry,
    &Spr077_Feather,
    &SprXXX_PowerUps_StarEntry,
    &Spr079_VineHead,
    &HandleExtraSprites,
    &Spr07B_GoalTape,
    &HandleExtraSprites,
    &Spr080_Key,
    &Spr080_Key,
    &Spr080_Key,
    &Spr080_Key,
    &SprXXX_PowerUps_ChangingItemEntry,
    &Spr082_BonusGame,
    &Spr083_LeftFlyingBlock,
    &Spr083_LeftFlyingBlock,
    &Spr085_Unused,
    &Spr086_Wiggler,
    &Spr087_LakituCloud,
    &Spr088_WingedCage,
    &Spr089_Layer3Smasher,
    &Spr08A_Bird,
    &Spr08B_FireplaceSmoke,
    &Spr08C_SideExitAndFireplace,
    &Spr08D_GhostHouseDoor,
    &Spr08E_WarpHole,
    &Spr08F_ScalePlatform,
    &Spr090_GreenGasBubble,
    &Spr046_DigginChuck,
    &Spr046_DigginChuck,
    &Spr046_DigginChuck,
    &Spr046_DigginChuck,
    &Spr046_DigginChuck,
    &Spr046_DigginChuck,
    &Spr046_DigginChuck,
    &Spr046_DigginChuck,
    &Spr099_VolcanoLotus,
    &Spr09A_SumoBro,
    &Spr09B_HammerBro,
    &Spr09C_HammerBroPlatform,
    &Spr09D_BubbleWithSprite,
    &Spr09E_BallNChain,
    &Spr09E_BallNChain,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &Spr09E_BallNChain,
    &SprXXX_BuoyantPlatformsAndMine_SpikeBallEntry,
    &Spr0A5_Sparky,
    &Spr0A5_Sparky,
    &Spr0A7_IggyBall,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &SprXXX_NonBossBoos_BooEntry,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &Spr0B4_NonLineGuideGrinder,
    &Spr033_Podoboo,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,
    &HandleExtraSprites,

};


static const uint8 kSprXXX_LineGuided_DATA_018000[8] = { 0x80, 0x40, 0x20, 0x10, 0x8, 0x4, 0x2, 0x1,  };
static const uint8 kSpr02C_YoshiEgg_Init_EggPalette[4] = { 0x9, 0x7, 0x5, 0x7,  };
static const uint8 kSprXXX_ReflectingEnemy_Init_InitYSpeed[2] = { 0x10, 0xf0,  };
static const uint8 kSpr04C_ExplodingBlock_Init_ExplodingBlkSpr[4] = { 0x15, 0xf, 0x0, 0x4,  };
static const uint8 kSpr08F_ScalePlatform_Init_ScalePlatWidth[2] = { 0x80, 0x40,  };
static const uint8 kSprXXX_WallFollowers_Init_DATA_0183EF[3] = { 0x8, 0x0, 0x8,  };
static const uint8 kSpr03E_PSwitch_Init_PSwitchPal[2] = { 0x6, 0x2,  };
static const uint8 kSpr095_ClappinChuck_Init_DATA_018526[2] = { 0x0, 0x4,  };
static const uint8 kSprXXX_Generic_Spr0to13SpeedX[4] = { 0x8, 0xf8, 0xc, 0xf4,  };
static const uint8 kSprXXX_Generic_Spr0to13Prop[20] = { 0x0, 0x2, 0x3, 0xd, 0x40, 0x42, 0x43, 0x45, 0x50, 0x50, 0x50, 0x5c, 0xdd, 0x5, 0x0, 0x20, 0x20, 0x0, 0x0, 0x0,  };
static const uint8 kSprXXX_Generic_DATA_018CBA[2] = { 0xff, 0x1,  };
static const uint8 kSprXXX_Generic_DATA_018CBC[2] = { 0xf0, 0x10,  };
static const uint8 kSpr010_ParaGoomba_WingXDisp[16] = { 0xf7, 0xb, 0xf6, 0xd, 0xfd, 0xc, 0xfc, 0xd, 0xb, 0xf5, 0xa, 0xf3, 0xb, 0xfc, 0xc, 0xfb,  };
static const uint8 kSpr010_ParaGoomba_WingYDisp[8] = { 0xf7, 0xf7, 0xf8, 0xf8, 0x1, 0x1, 0x2, 0x2,  };
static const uint8 kSpr010_ParaGoomba_WingProp[2] = { 0x46, 0x6,  };
static const uint8 kSpr010_ParaGoomba_WingTiles[4] = { 0xc6, 0xc6, 0x5d, 0x5d,  };
static const uint8 kSpr010_ParaGoomba_WingTileSize[4] = { 0x2, 0x2, 0x0, 0x0,  };
static const uint8 kSprXXX_RegularPiranhaPlant_YSpeed[4] = { 0x0, 0xf0, 0x0, 0x10,  };
static const uint8 kSprXXX_RegularPiranhaPlant_PhaseTimers[4] = { 0x20, 0x30, 0x20, 0x30,  };
static const uint8 kSpr01C_BulletBill_Prop[8] = { 0x42, 0x2, 0x3, 0x83, 0x3, 0x43, 0x3, 0x43,  };
static const uint8 kSpr01C_BulletBill_AnimationFrame[8] = { 0x0, 0x0, 0x1, 0x1, 0x2, 0x3, 0x3, 0x2,  };
static const uint8 kSpr01C_BulletBill_XSpeed[8] = { 0x20, 0xe0, 0x0, 0x0, 0x18, 0x18, 0xe8, 0xe8,  };
static const uint8 kSpr01C_BulletBill_YSpeed[8] = { 0x0, 0x0, 0xe0, 0x20, 0xe8, 0x18, 0x18, 0xe8,  };
static const uint8 kHandleNormalSpriteGravity_MaxYSpeed[2] = { 0x40, 0x10,  };
static const uint8 kHandleNormalSpriteGravity_YAcceleration[2] = { 0x3, 0x1,  };
static const uint8 kHandleNormalSpriteLevelColl_SpriteObjClippingX[61] = { 0xe, 0x2, 0x8, 0x8, 0xe, 0x2, 0x7, 0x7, 0x7, 0x7, 0x7, 0x7, 0xe, 0x2, 0x8, 0x8, 0x10, 0x0, 0x8, 0x8, 0xd, 0x2, 0x8, 0x8, 0x7, 0x0, 0x4, 0x4, 0x1f, 0x1, 0x10, 0x10, 0xf, 0x0, 0x8, 0x8, 0x10, 0x0, 0x8, 0x8, 0xd, 0x2, 0x8, 0x8, 0xe, 0x2, 0x8, 0x8, 0xd, 0x2, 0x8, 0x8, 0x10, 0x0, 0x8, 0x8, 0x1f, 0x0, 0x10, 0x10, 0x8,  };
static const uint8 kHandleNormalSpriteLevelColl_SpriteObjClippingY[61] = { 0x8, 0x8, 0x10, 0x2, 0x12, 0x12, 0x20, 0x2, 0x7, 0x7, 0x7, 0x7, 0x10, 0x10, 0x20, 0xb, 0x12, 0x12, 0x20, 0x2, 0x18, 0x18, 0x20, 0x10, 0x4, 0x4, 0x8, 0x0, 0x10, 0x10, 0x1f, 0x1, 0x8, 0x8, 0xf, 0x0, 0x8, 0x8, 0x10, 0x0, 0x48, 0x48, 0x50, 0x42, 0x4, 0x4, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x8, 0x8, 0x10, 0x0, 0x8, 0x8, 0x10, 0x0, 0x4,  };
static const uint8 kHandleNormalSpriteLevelColl_DATA_019134[4] = { 0x1, 0x2, 0x4, 0x8,  };
static const uint8 kHandleNormalSpriteLevelColl_DATA_019284[2] = { 0xfc, 0x4,  };
static const uint8 kHandleNormalSpriteLevelColl_DATA_019286[2] = { 0xff, 0x0,  };
static const uint8 kHandleNormalSpriteLevelColl_DATA_0192C5[2] = { 0x1, 0xff,  };
static const uint8 kHandleNormalSpriteLevelColl_DATA_0192C7[2] = { 0x0, 0xff,  };
static const uint8 kSprStatus09_Stunned_SpriteKoopasSpawn[8] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x2, 0x3,  };
static const uint8 kSprStatus09_Stunned_DATA_0197AD[2] = { 0xc0, 0x40,  };
static const uint8 kMakeStunnedSpriteBounceOrSlowDownOnGround_DATA_0197AF[38] = { 0x0, 0x0, 0x0, 0xf8, 0xf8, 0xf8, 0xf8, 0xf8, 0xf8, 0xf7, 0xf6, 0xf5, 0xf4, 0xf3, 0xf2, 0xe8, 0xe8, 0xe8, 0xe8, 0x0, 0x0, 0x0, 0x0, 0xfe, 0xfc, 0xf8, 0xec, 0xec, 0xec, 0xe8, 0xe4, 0xe0, 0xdc, 0xd8, 0xd4, 0xd0, 0xcc, 0xc8,  };
static const uint8 kSprStatus0A_Kicked_XSpeed[2] = { 0xe0, 0x20,  };
static const uint8 kKickedShellGFXRt_ShellAniTiles[4] = { 0x6, 0x7, 0x8, 0x7,  };
static const uint8 kKickedShellGFXRt_Prop[4] = { 0x0, 0x0, 0x0, 0x40,  };
static const uint8 kSprStatus04_SpinJumpKill_SmokeTiles[4] = { 0x64, 0x62, 0x60, 0x62,  };
static const uint16 kGenericSpriteOAMData_Tiles[126] = { 0xa082, 0xa282, 0xa484, 0x8a8c, 0xc88e, 0xcaca, 0xccce, 0x4e86, 0xe2e0, 0xcee2, 0xe0e4, 0xa3e0, 0xb3a3, 0xe9b3, 0xf9e8, 0xe8f8, 0xf8e9, 0xe2f9, 0xaae6, 0xa8a8, 0xa2aa, 0xb2a2, 0xc3b2, 0xd3c2, 0xc2d2, 0xd2c3, 0xe2d3, 0xcae6, 0xcacc, 0xceac, 0xceae, 0x8383, 0xc4c4, 0x8383, 0xc5c5, 0xa68a, 0xa6a4, 0x80a8, 0x8082, 0x8484, 0x8484, 0x9494, 0x9494, 0xb0a0, 0xd0a0, 0x8082, 0x82, 0x0, 0x8486, 0xec88, 0xa88c, 0x8eaa, 0xaeac, 0xec8e, 0xceee, 0xa8ee, 0x40ee, 0xa040, 0xa0c0, 0xa4c0, 0xa4c4, 0xa0c4, 0xa0c0, 0x40c0, 0x2707, 0x294c, 0x2b4e, 0xa082, 0xa484, 0x6967, 0xce88, 0xae8e, 0xa2a2, 0xb2b2, 0x4000, 0x4244, 0x422c, 0x2828, 0x2828, 0x4c4c, 0x4c4c, 0x8383, 0x6f6f, 0xbcac, 0xa6ac, 0xaa8c, 0x8486, 0xecdc, 0xeede, 0x606, 0x1616, 0x707, 0x1717, 0x1616, 0x606, 0x1717, 0x707, 0x8684, 0x0, 0xe00, 0x242a, 0x602, 0x200a, 0x2822, 0x2e26, 0x4240, 0x40c, 0x6a2b, 0x88ed, 0xa88c, 0xaa8e, 0x8cae, 0xa888, 0xacae, 0x8e8c, 0xeece, 0xc6c4, 0x8482, 0x8c86, 0xcece, 0x8988, 0xcece, 0x8889, 0xcef3, 0xcef3, 0xa9a7,  };
static const uint8 kGenericSpriteOAMData_TilesOffset[84] = { 0x9, 0x9, 0x10, 0x9, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x37, 0x0, 0x25, 0x25, 0x5a, 0x0, 0x4b, 0x4e, 0x8a, 0x8a, 0x8a, 0x8a, 0x56, 0x3a, 0x46, 0x47, 0x69, 0x6b, 0x73, 0x0, 0x0, 0x80, 0x80, 0x80, 0x80, 0x8e, 0x90, 0x0, 0x0, 0x3a, 0xf6, 0x94, 0x95, 0x63, 0x9a, 0xa6, 0xaa, 0xae, 0xb2, 0xc2, 0xc4, 0xd5, 0xd9, 0xd7, 0xd7, 0xe6, 0xe6, 0xe6, 0xe2, 0x99, 0x17, 0x29, 0xe6, 0xe6, 0xe6, 0x0, 0xe8, 0x0, 0x8a, 0xe8, 0x0, 0xed, 0xea, 0x7f, 0xea, 0xea, 0x3a, 0x3a, 0xfa, 0x71, 0x7f,  };
static const uint8 kGenericSpriteOAMData_XDisp[4] = { 0x0, 0x8, 0x0, 0x8,  };
static const uint8 kGenericSpriteOAMData_YDisp[4] = { 0x0, 0x0, 0x8, 0x8,  };
static const uint8 kGenericSpriteOAMData_Prop[24] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x40, 0x0, 0x40, 0x0, 0x40, 0x80, 0xc0, 0x40, 0x40, 0x0, 0x0, 0x40, 0x0, 0xc0, 0x80, 0x40, 0x40, 0x40, 0x40,  };
static const uint8 kDrawWingTiles_XDispLo[4] = { 0xff, 0xf7, 0x9, 0x9,  };
static const uint8 kDrawWingTiles_XDispHi[4] = { 0xff, 0xff, 0x0, 0x0,  };
static const uint8 kDrawWingTiles_YDisp[4] = { 0xfc, 0xf4, 0xfc, 0xf4,  };
static const uint8 kDrawWingTiles_Tiles[4] = { 0x5d, 0xc6, 0x5d, 0xc6,  };
static const uint8 kDrawWingTiles_Prop[4] = { 0x46, 0x46, 0x6, 0x6,  };
static const uint8 kDrawWingTiles_TileSize[4] = { 0x0, 0x2, 0x0, 0x2,  };
static const uint8 kSprStatus0B_Carried_CarriedSpriteXOffsetLo[6] = { 0xb, 0xf5, 0x4, 0xfc, 0x4, 0x0,  };
static const uint8 kSprStatus0B_Carried_CarriedSpriteXOffsetHi[6] = { 0x0, 0xff, 0x0, 0xff, 0x0, 0x0,  };
static const uint8 kSprStatus0B_Carried_PlacedSpriteInitialXPosLo[2] = { 0xf3, 0xd,  };
static const uint8 kSprStatus0B_Carried_PlacedSpriteInitialXPosHi[2] = { 0xff, 0x0,  };
static const uint8 kSprStatus0B_Carried_ShellXSpeed[4] = { 0xd2, 0x2e, 0xcc, 0x34,  };
static const uint8 kSprStatus0B_Carried_PlacedSpriteInitiaXSpeed[2] = { 0xfc, 0x4,  };
static const uint8 kProcessStunnedNormalSprite_StunnedBabyYoshi_DATA_01A35A[7] = { 0x0, 0x3, 0x2, 0x2, 0x1, 0x1, 0x1,  };
static const uint8 kGetDrawInfo_DATA_01A361[2] = { 0x10, 0x20,  };
static const uint8 kGetDrawInfo_DATA_01A363[2] = { 0x1, 0x2,  };
static const uint8 kCheckNormalSpriteToNormalSpriteColl_DATA_01A40B[2] = { 0x2, 0xa,  };
static const uint8 kStompSoundTable_Bank01[7] = { 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,  };
static const uint8 kCheckNormalSpriteToNormalSpriteColl_DATA_01A6D7[2] = { 0x30, 0xd0,  };
static const uint8 kCheckNormalSpriteToNormalSpriteColl_DATA_01A778[2] = { 0x10, 0xf0,  };
static const uint8 kCheckNormalSpriteToNormalSpriteColl_DATA_01A77A[2] = { 0x0, 0xff,  };
const uint8 kGenericSpriteToSpawnTable[19] = { 0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x4, 0x4, 0x5, 0x5, 0x7, 0x0, 0x0, 0xf, 0xf, 0xf, 0xd,  };
static const uint8 kCheckPlayerToNormalSpriteColl_DATA_01A839[2] = { 0xf0, 0x10,  };
static const uint16 kCheckPlayerToNormalSpriteColl_DATA_01AB2D[2] = { 0x1, 0xffff,  };
static const uint8 kSubOffscreen_Bank01_SpriteOffScreen1_Lo[2] = { 0x40, 0xb0,  };
static const uint8 kSubOffscreen_Bank01_SpriteOffScreen1_Hi[2] = { 0x1, 0xff,  };
static const uint8 kSubOffscreen_Bank01_SpriteOffScreen2_Lo[8] = { 0x30, 0xc0, 0xa0, 0xc0, 0xa0, 0xf0, 0x60, 0x90,  };
static const uint8 kSubOffscreen_Bank01_SpriteOffScreen2_Hi[8] = { 0x1, 0xff, 0x1, 0xff, 0x1, 0xff, 0x1, 0xff,  };
static const uint8 kSpr083_LeftFlyingBlock_Acceleration[2] = { 0xff, 0x1,  };
static const uint8 kSpr083_LeftFlyingBlock_MaxYSpeed[2] = { 0xf4, 0xc,  };
static const uint8 kSpr083_LeftFlyingBlock_MaxXSpeed[2] = { 0xf0, 0x10,  };
static const uint8 kSpr083_LeftFlyingBlock_DATA_01AE7F[9] = { 0x0, 0x3, 0x5, 0x7, 0x8, 0x8, 0x7, 0x5, 0x3,  };
static const uint8 kSpr083_LeftFlyingBlock_DATA_01AE88[8] = { 0x6, 0x2, 0x4, 0x5, 0x6, 0x1, 0x1, 0x5,  };
static const uint8 kSpr026_Thwomp_XDisp[5] = { 0xfc, 0x4, 0xfc, 0x4, 0x0,  };
static const uint8 kSpr026_Thwomp_YDisp[5] = { 0x0, 0x0, 0x10, 0x10, 0x8,  };
static const uint8 kSpr026_Thwomp_Tiles[5] = { 0x8e, 0x8e, 0xae, 0xae, 0xc8,  };
static const uint8 kSpr026_Thwomp_Prop[5] = { 0x3, 0x43, 0x3, 0x43, 0x3,  };
static const uint8 kSpr017_GeneratorCheepCheep_Init_InitXSpeed[2] = { 0x10, 0xf0,  };
static const uint8 kSprXXX_FixedMovementCheepCheep_SwimmingXSpeed[2] = { 0x8, 0xf8,  };
static const uint8 kSprXXX_FixedMovementCheepCheep_SwimmingYSpeed[4] = { 0x0, 0x0, 0x8, 0xf8,  };
static const uint8 kSprXXX_FixedMovementCheepCheep_KickedXSpeed[2] = { 0xf0, 0x10,  };
static const uint8 kSprXXX_FixedMovementCheepCheep_FloppingYSpeed[4] = { 0xe0, 0xe8, 0xd0, 0xd8,  };
static const uint8 kSprXXX_FixedMovementCheepCheep_FloppingXSpeed[8] = { 0x8, 0xf8, 0x10, 0xf0, 0x4, 0xfc, 0x14, 0xec,  };
static const uint8 kSprXXX_FixedMovementCheepCheep_DATA_01B031[2] = { 0x3, 0xc,  };
static const uint8 kSpr018_SurfaceJumpingCheepCheep_YSpeed[3] = { 0xd0, 0xd0, 0xb0,  };
static const uint8 kSprXXX_BuoyantPlatformsAndMine_Init_InitialXSpeed[4] = { 0x8, 0xf8, 0x10, 0xf0,  };
static const uint8 kSpr055_HorizontalCheckerboardPlatform_DATA_01B268[2] = { 0xff, 0x1,  };
static const uint8 kSpr055_HorizontalCheckerboardPlatform_DATA_01B26A[2] = { 0xf0, 0x10,  };
static const uint8 kNormalSpritePlatformGFXRt_DATA_01B2C3[14] = { 0x0, 0x1, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x0, 0x0, 0x0, 0x0,  };
static const uint8 kNormalSpritePlatformGFXRt_DiagPlatTiles[9] = { 0xcb, 0xe4, 0xcc, 0xe5, 0xcc, 0xe5, 0xcc, 0xe4, 0xcb,  };
static const uint8 kSolidSpriteBlock_DATA_01B4F9[6] = { 0xe, 0xf1, 0x10, 0xe0, 0x1f, 0xf1,  };
static const uint8 kSolidSpriteBlock_DATA_01B4FF[6] = { 0x0, 0xff, 0x0, 0xff, 0x0, 0xff,  };
static const uint8 kSprXXX_BuoyantPlatformsAndMine_SpikeBallXDisp[4] = { 0xf8, 0x8, 0xf8, 0x8,  };
static const uint8 kSprXXX_BuoyantPlatformsAndMine_SpikeBallYDisp[4] = { 0xf8, 0xf8, 0x8, 0x8,  };
static const uint8 kSprXXX_BuoyantPlatformsAndMine_SpikeBallProp[4] = { 0x31, 0x71, 0xa1, 0xf1,  };
static const uint8 kSprXXX_TurnBlockBridge_BlkBridgeLength[2] = { 0x20, 0x0,  };
static const uint8 kSprXXX_TurnBlockBridge_TurnBlkBridgeSpeed[2] = { 0x1, 0xff,  };
static const uint8 kSprXXX_TurnBlockBridge_BlkBridgeTiming[2] = { 0x40, 0x40,  };
static const uint8 kSprXXX_NetKoopas_Init_InitXSpeed[2] = { 0x8, 0xf8,  };
static const uint8 kSprXXX_NetKoopas_DATA_01B969[10] = { 0x2, 0x2, 0x3, 0x4, 0x3, 0x2, 0x2, 0x2, 0x1, 0x2,  };
static const uint8 kSprXXX_NetKoopas_DATA_01B973[10] = { 0x1, 0x1, 0x0, 0x0, 0x0, 0x1, 0x1, 0x1, 0x1, 0x1,  };
static const uint8 kSprXXX_NetKoopas_DATA_01B97D[2] = { 0x3, 0xc,  };
static const uint8 kSpr054_ClimbingNetDoor_XDisp[16] = { 0x0, 0x1, 0x2, 0x4, 0x6, 0x9, 0xc, 0xd, 0x14, 0xd, 0xc, 0x9, 0x6, 0x4, 0x2, 0x1,  };
static const uint8 kSpr054_ClimbingNetDoor_AnimationFrame[16] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x1, 0x2, 0x1, 0x1, 0x1, 0x0, 0x0, 0x0, 0x0,  };
static const uint8 kSpr054_ClimbingNetDoor_Tiles[21] = { 0x0, 0x10, 0x0, 0x0, 0x10, 0x0, 0x1, 0x11, 0x1, 0x5, 0x15, 0x5, 0x5, 0x15, 0x5, 0x0, 0x0, 0x0, 0x3, 0x13, 0x3,  };
static const uint8 kSpr020_Magic_Palettes[4] = { 0x5, 0x7, 0x9, 0xb,  };
static const uint8 kSpr020_Magic_Disp[16] = { 0x0, 0x1, 0x2, 0x5, 0x8, 0xb, 0xe, 0xf, 0x10, 0xf, 0xe, 0xb, 0x8, 0x5, 0x2, 0x1,  };
static const uint8 kSpr01F_MagiKoopa_DATA_01BE69[3] = { 0x4, 0x2, 0x0,  };
static const uint8 kSpr01F_MagiKoopa_WandXDisp[2] = { 0x10, 0xf8,  };
static const uint8 kSpr07B_GoalTape_YSpeed[2] = { 0x10, 0xf0,  };
static const uint8 kSprXXX_FlyingItems_YAcceleration[2] = { 0xff, 0x1,  };
static const uint8 kSprXXX_FlyingItems_MaxYSpeed[2] = { 0xf0, 0x10,  };
static const uint8 kSprXXX_PowerUps_ChangingItemSprite[4] = { 0x74, 0x75, 0x77, 0x76,  };
static const uint8 kSprXXX_PowerUps_EatenBerryGfxProp[4] = { 0x2, 0x2, 0x4, 0x6,  };
static const uint8 kSprXXX_PowerUps_ItemBoxSprite[20] = { 0x0, 0x1, 0x1, 0x1, 0x0, 0x1, 0x4, 0x2, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x4, 0x2, 0x0, 0x0, 0x0, 0x0,  };
static const uint8 kSprXXX_PowerUps_GivePowerPtrIndex[20] = { 0x0, 0x1, 0x1, 0x1, 0x4, 0x4, 0x4, 0x1, 0x2, 0x2, 0x2, 0x2, 0x3, 0x3, 0x1, 0x3, 0x5, 0x5, 0x5, 0x5,  };
static const uint8 kPowerUpAndItemGFXRt_PowerUpTiles[13] = { 0x24, 0x26, 0x48, 0xe, 0x24, 0x0, 0x0, 0x0, 0x0, 0xe4, 0xe8, 0x24, 0xec,  };
static const uint8 kPowerUpAndItemGFXRt_StarPalValues[4] = { 0x0, 0x4, 0x8, 0x4,  };
static const uint8 kPowerUpAndItemGFXRt_DrawCoinSprite_Tiles[3] = { 0xea, 0xfa, 0xea,  };
static const uint8 kSpr077_Feather_XAccelerarion[2] = { 0x2, 0xfe,  };
static const uint8 kSpr077_Feather_MaxXSpeed[2] = { 0x20, 0xe0,  };
static const uint8 kSpr077_Feather_YSpeed[3] = { 0xa, 0xf6, 0x8,  };
static const uint8 kSpr05F_BrownChainedPlatform_PlatformXDisp[4] = { 0xe0, 0xf0, 0x0, 0x10,  };
static const uint8 kSpr05F_BrownChainedPlatform_PlatformTiles[4] = { 0x60, 0x61, 0x61, 0x62,  };
static const uint8 kSpr05F_BrownChainedPlatform_DATA_01C9D6[2] = { 0x1, 0xff,  };
static const uint8 kSpr05F_BrownChainedPlatform_DATA_01C9D8[2] = { 0x40, 0xc0,  };
static const uint8 kSpr029_KoopaKids_Init_DATA_01CD92[3] = { 0x1, 0x1, 0x0,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CD99[3] = { 0x0, 0x9, 0x12,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CD9C[9] = { 0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CDA5[2] = { 0x0, 0x80,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_LudwigMaxXSpeed[2] = { 0x30, 0xd0,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CEB0[4] = { 0x1b, 0x1c, 0x1d, 0x1b,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CEB4[2] = { 0x14, 0xec,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D057[2] = { 0xff, 0xf1,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D0BE[2] = { 0x20, 0xe0,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D0DE[56] = { 0x80, 0x83, 0x85, 0x88, 0x8a, 0x8b, 0x8d, 0x8f, 0x90, 0x91, 0x91, 0x92, 0x92, 0x93, 0x93, 0x94, 0x94, 0x95, 0x95, 0x96, 0x96, 0x97, 0x97, 0x98, 0x98, 0x98, 0x99, 0x99, 0x9a, 0x9a, 0x9b, 0x9b, 0x9c, 0x9c, 0x9c, 0x9c, 0x9d, 0x9d, 0x9d, 0x9d, 0x9e, 0x9e, 0x9e, 0x9e, 0x9e, 0x9f, 0x9f, 0x9f, 0x9f, 0x9f, 0x9f, 0x9f, 0x9f, 0x9f, 0x9f, 0x9f,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D122[12] = { 0xf0, 0x0, 0x10, 0x0, 0xf0, 0x0, 0x10, 0x0, 0xe8, 0x0, 0x18, 0x0,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D12E[16] = { 0x0, 0xf0, 0x0, 0x10, 0x0, 0xf0, 0x0, 0x10, 0x0, 0xe8, 0x0, 0x18, 0x26, 0x26, 0xd8, 0xd8,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D13E[4] = { 0x90, 0x30, 0x30, 0x90,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D142[4] = { 0x0, 0x1, 0x2, 0x1,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D239[2] = { 0xfc, 0x4,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D23B[2] = { 0xff, 0x0,  };
static const uint8 kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D23D[2] = { 0xff, 0x1,  };
static const uint8 kSpr034_LudwigFireball_OAMIndexes[5] = { 0xa8, 0xb0, 0xb8, 0xc0, 0xc8,  };
static const uint8 kSpr034_LudwigFireball_XDisp[4] = { 0x0, 0xf0, 0x0, 0x10,  };
static const uint8 kSpr034_LudwigFireball_Tiles[4] = { 0x4a, 0x4c, 0x6a, 0x6c,  };
static const uint8 kSpr034_LudwigFireball_Prop[4] = { 0x45, 0x45, 0x5, 0x5,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D4E7[2] = { 0x1, 0xff,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D4E9[2] = { 0xf, 0x0,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D4EB[16] = { 0x0, 0x2, 0x4, 0x6, 0x8, 0xa, 0xc, 0xe, 0xe, 0xc, 0xa, 0x8, 0x6, 0x4, 0x2, 0x0,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D55E[16] = { 0xd, 0xd, 0xd, 0xd, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xd, 0xd, 0xd, 0xd,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D56E[16] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D57E[16] = { 0xf8, 0xf8, 0xfa, 0xfa, 0xfc, 0xfc, 0xfe, 0xfe, 0x2, 0x2, 0x4, 0x4, 0x6, 0x6, 0x8, 0x8,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D58E[16] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D59E[16] = { 0xe, 0xe, 0xf, 0xf, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0xf, 0xf, 0xe, 0xe,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D5AE[2] = { 0xf, 0xd,  };
static const uint8 kSprXXX_ParachutingEnemy_DATA_01D5B0[3] = { 0x1, 0x5, 0x0,  };
static const uint8 kSprXXX_LineGuided_DATA_01D717[2] = { 0xf8, 0x0,  };
static const uint8 kSprXXX_LineGuided_DATA_01D7E1[4] = { 0xfc, 0x4, 0xfc, 0x4,  };
static const uint8 kSprXXX_LineGuided_DATA_01D7E5[4] = { 0xff, 0x0, 0xff, 0x0,  };
static const uint8 kSprXXX_LineGuided_DATA_01D7E9[4] = { 0xfc, 0xfc, 0x4, 0x4,  };
static const uint8 kSprXXX_LineGuided_DATA_01D7ED[4] = { 0xff, 0xff, 0x0, 0x0,  };
static const uint8 kSpr0B4_NonLineGuideGrinder_XSpeed[2] = { 0x18, 0xe8,  };
static const uint8 kSpr0B4_NonLineGuideGrinder_XDisp[4] = { 0xf8, 0x8, 0xf8, 0x8,  };
static const uint8 kSpr0B4_NonLineGuideGrinder_YDisp[4] = { 0x0, 0x0, 0x10, 0x10,  };
static const uint8 kSpr0B4_NonLineGuideGrinder_Prop[4] = { 0x3, 0x43, 0x83, 0xc3,  };
static const uint8 kSprXXX_LineGuided_DATA_01DC09[2] = { 0x5, 0x45,  };
static const uint8 kSprXXX_LineGuided_DATA_01DC3B[4] = { 0xf0, 0x0, 0xf0, 0x0,  };
static const uint8 kSprXXX_LineGuided_DATA_01DC3F[4] = { 0xf0, 0xf0, 0x0, 0x0,  };
static const uint8 kSprXXX_LineGuided_DATA_01DC43[4] = { 0x33, 0x73, 0xb3, 0xf3,  };
static const uint8 kSprXXX_LineGuided_RopeMotorTiles[4] = { 0xc0, 0xc2, 0xe0, 0xc2,  };
static const uint8 kSprXXX_LineGuided_LineGuideRopeTiles[9] = { 0xc0, 0xce, 0xce, 0xce, 0xce, 0xce, 0xce, 0xce, 0xce,  };
static const uint8 kSprXXX_LineGuided_DATA_01DCD1[32] = { 0x15, 0x15, 0x15, 0x15, 0xc, 0x10, 0x10, 0x10, 0x10, 0xc, 0xc, 0x10, 0x10, 0x10, 0x10, 0xc, 0x15, 0x15, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x15, 0x15,  };
static const uint8 kSprXXX_LineGuided_DATA_01DCF1[32] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x2, 0x0, 0x0, 0x0, 0x0, 0x2, 0x1, 0x0, 0x0, 0x0, 0x0, 0x1, 0x2, 0x1, 0x2, 0x0, 0x0, 0x0, 0x0, 0x2, 0x2, 0x0, 0x0, 0x0, 0x0,  };
static const uint8 kSprXXX_LineGuided_DATA_01DD11[64] = { 0x0, 0x10, 0x0, 0xf0, 0xf4, 0xfc, 0xf0, 0x10, 0x4, 0xc, 0xc, 0x0, 0x10, 0xf0, 0xfc, 0xf4, 0xf0, 0x10, 0xf0, 0x10, 0xf0, 0x10, 0xf8, 0xf8, 0x8, 0x8, 0x10, 0x10, 0x0, 0x0, 0xf0, 0x10, 0x10, 0x0, 0xf0, 0xf0, 0xc, 0x4, 0x10, 0xf0, 0x0, 0xf4, 0xf4, 0xfc, 0xf0, 0x10, 0x0, 0xc, 0x10, 0xf0, 0x10, 0x0, 0x10, 0xf0, 0x8, 0x8, 0xf8, 0xf8, 0xf0, 0xf0, 0x0, 0x0, 0x10, 0xf0,  };
static const uint8 kSprXXX_LineGuided_DATA_01DD51[64] = { 0x10, 0x0, 0x10, 0x0, 0xc, 0x10, 0x4, 0x0, 0x10, 0xc, 0xc, 0x10, 0x4, 0x0, 0x10, 0xc, 0x10, 0x10, 0x8, 0x8, 0x8, 0x8, 0x10, 0x10, 0x10, 0x10, 0x0, 0x0, 0x10, 0x10, 0x10, 0x10, 0x0, 0xf0, 0x0, 0xf0, 0xf4, 0xf0, 0x0, 0xfc, 0xf0, 0xf4, 0xf4, 0xf0, 0x0, 0xfc, 0xf0, 0xf4, 0xf0, 0xf0, 0xf8, 0xf8, 0xf8, 0xf8, 0xf0, 0xf0, 0xf0, 0xf0, 0x0, 0x0, 0xf0, 0xf0, 0xf0, 0xf0 };
static const uint8 kSpr082_BonusGame_Init_DATA_01DD90[9] = { 0x50, 0x78, 0xa0, 0xa0, 0xa0, 0x78, 0x50, 0x50, 0x78, };
static const uint8 kSpr082_BonusGame_Init_DATA_01DD99[9] = { 0xf0, 0xf0, 0xf0, 0x18, 0x40, 0x40, 0x40, 0x18, 0x18, };
static const uint8 kSpr082_BonusGame_Init_DATA_01DDA2[9] = { 0x3, 0x0, 0x0, 0x1, 0x1, 0x2, 0x2, 0x3, 0xff,  };
static const uint8 kSpr082_BonusGame_DATA_01DE11[4] = { 0x10, 0x0, 0xf0, 0x0,  };
static const uint8 kSpr082_BonusGame_DATA_01DE15[4] = { 0x0, 0x10, 0x0, 0xf0,  };
static const uint8 kSpr082_BonusGame_DATA_01DE19[4] = { 0xa0, 0xa0, 0x50, 0x50,  };
static const uint8 kSpr082_BonusGame_DATA_01DE1D[4] = { 0xf0, 0x40, 0x40, 0xf0,  };
static const uint8 kSpr082_BonusGame_DATA_01DE21[9] = { 0x1, 0x1, 0x1, 0x4, 0x4, 0x4, 0x7, 0x7, 0x7,  };
static const uint8 kSpr082_BonusGame_DATA_01DEE3[36] = { 0x58, 0x59, 0x83, 0x83, 0x48, 0x49, 0x58, 0x59, 0x83, 0x83, 0x48, 0x49, 0x34, 0x35, 0x83, 0x83, 0x24, 0x25, 0x34, 0x35, 0x83, 0x83, 0x24, 0x25, 0x36, 0x37, 0x83, 0x83, 0x26, 0x27, 0x36, 0x37, 0x83, 0x83, 0x26, 0x27,  };
static const uint8 kSpr082_BonusGame_DATA_01DF07[9] = { 0x4, 0x4, 0x4, 0x8, 0x8, 0x8, 0xa, 0xa, 0xa,  };
static const uint8 kSpr082_BonusGame_DATA_01DF10[9] = { 0x0, 0x3, 0x5, 0x7, 0x8, 0x8, 0x7, 0x5, 0x3,  };
static const uint8 kSpr082_BonusGame_DATA_01DFC1[24] = { 0x0, 0x1, 0x2, 0x2, 0x3, 0x4, 0x4, 0x5, 0x6, 0x6, 0x7, 0x0, 0x0, 0x8, 0x4, 0x2, 0x8, 0x6, 0x3, 0x8, 0x7, 0x1, 0x8, 0x5,  };
static const uint8 kSpr033_Podoboo_DATA_01E07B[22] = { 0xf0, 0xdc, 0xd0, 0xc8, 0xc0, 0xb8, 0xb2, 0xac, 0xa6, 0xa0, 0x9a, 0x96, 0x92, 0x8c, 0x88, 0x84, 0x80, 0x4, 0x8, 0xc, 0x10, 0x14,  };
static const uint8 kSpr033_Podoboo_DATA_01E091[2] = { 0x70, 0x20,  };
static const uint8 kSpr033_Podoboo_BowserFlameTiles[4] = { 0x2a, 0x2c, 0x2a, 0x2c,  };
static const uint8 kSpr033_Podoboo_BowserFlameProp[4] = { 0x5, 0x5, 0x45, 0x45,  };
static const uint8 kSprXXX_SmallMontyMole_DATA_01E35F[2] = { 0x1, 0x2,  };
static const uint8 kSprXXX_SmallMontyMole_DATA_01E361[2] = { 0x0, 0x5,  };
static const uint8 kSprXXX_SmallMontyMole_NoFollowXSpeed[2] = { 0x10, 0xf0,  };
static const uint8 kSprXXX_SmallMontyMole_FollowMaxXSpeed[2] = { 0x18, 0xe8,  };
static const uint8 kSpr030_ThrowingDryBones_XSpeed[2] = { 0x8, 0xf8,  };
static const uint8 kSpr030_ThrowingDryBones_DATA_01E43C[2] = { 0x8, 0xf8,  };
static const uint8 kSpr02F_PortableSpringboard_AnimationFrames[9] = { 0x0, 0x1, 0x2, 0x2, 0x2, 0x1, 0x1, 0x0, 0x0,  };
static const uint8 kSpr02F_PortableSpringboard_PlayerYDisp[9] = { 0x1e, 0x1b, 0x18, 0x18, 0x18, 0x1a, 0x1c, 0x1d, 0x1e,  };
static const uint8 kSpr02F_PortableSpringboard_YDispOffset[3] = { 0x0, 0x2, 0x0,  };
static const uint8 kSpr087_LakituCloud_XDisp[16] = { 0xfc, 0x4, 0xfe, 0x2, 0xfb, 0x5, 0xfd, 0x3, 0xfa, 0x6, 0xfc, 0x4, 0xfb, 0x5, 0xfd, 0x3,  };
static const uint8 kSpr087_LakituCloud_YDisp[20] = { 0x0, 0xff, 0x3, 0x4, 0xff, 0xfe, 0x4, 0x3, 0xfe, 0xff, 0x3, 0x3, 0xff, 0x0, 0x3, 0x3, 0xf8, 0xfc, 0x0, 0x4,  };
static const uint8 kSpr087_LakituCloud_CloudYPosOffset[17] = { 0xe, 0xf, 0x10, 0x11, 0x12, 0x11, 0x10, 0xf, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1d, 0x1c, 0x1b, 0x1a,  };
static const uint8 kSpr087_LakituCloud_EvaporatingCloudTiles[4] = { 0x66, 0x64, 0x62, 0x60,  };
static const uint8 kSpr087_LakituCloud_MaxLakituXSpeed[2] = { 0x20, 0xe0,  };
static const uint8 kSpr087_LakituCloud_MaxLakituYSpeed[2] = { 0x10, 0xf0,  };
static const uint8 kMakeLakituThrowSpiny_InitialXSpeed[2] = { 0x10, 0xf0,  };
static const uint8 kGenericNormalSpriteAccelerationTable[2] = { 0x1, 0xff,  };
static const uint8 kSpr035_Yoshi_PanicXSpeed[2] = { 0xe8, 0x18,  };
static const uint8 kSpr035_Yoshi_DismountXSpeed[2] = { 0x10, 0xf0,  };
static const uint8 kSpr035_Yoshi_GrowingAniSequence[8] = { 0xc, 0xb, 0xc, 0xb, 0xa, 0xb, 0xa, 0xb,  };
static const uint8 kSpr035_Yoshi_YoshiEggInitialXSpeed[2] = { 0xf0, 0x10,  };
static const uint8 kSpr035_Yoshi_YoshiEggInitialXOffsetLo[2] = { 0xfa, 0x6,  };
static const uint8 kSpr035_Yoshi_YoshiEggInitialXOffsetHi[2] = { 0xff, 0x0,  };
static const uint8 kSpr035_Yoshi_DATA_01EDE2[2] = { 0x4, 0x10,  };
static const uint8 kSpr035_Yoshi_DATA_01EDE4[10] = { 0x6, 0x5, 0x5, 0x5, 0xa, 0x5, 0x5, 0xa, 0xa, 0xb,  };
static const uint8 kSpr035_Yoshi_YoshiWalkFrames[3] = { 0x2, 0x1, 0x0,  };
static const uint8 kSpr035_Yoshi_YoshiPositionX[2] = { 0x2, 0xfe,  };
static const uint8 kSpr035_Yoshi_DATA_01EDF3[2] = { 0x0, 0xff,  };
// oob
static const uint8 kSpr035_Yoshi_DATA_01EDF5[5] = { 0x3, 0x2, 0x1, 0x0, 0x0 };
static const uint8 kSpr035_Yoshi_YoshiHeadTiles[13] = { 0x0, 0x1, 0x2, 0x3, 0x2, 0x10, 0x4, 0x5, 0x0, 0x0, 0xff, 0xff, 0x0,  };
static const uint8 kSpr035_Yoshi_YoshiBodyTiles[13] = { 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0x6, 0xc, 0xa, 0xd, 0xe, 0xf, 0xc,  };
static const uint8 kSpr035_Yoshi_YoshiHeadXDisp[26] = { 0xa, 0x9, 0xa, 0x6, 0xa, 0xa, 0xa, 0x10, 0xa, 0xa, 0x0, 0x0, 0xa, 0xf6, 0xf7, 0xf6, 0xfa, 0xf6, 0xf6, 0xf6, 0xf0, 0xf6, 0xf6, 0x0, 0x0, 0xf6,  };
static const uint8 kSpr035_Yoshi_DATA_01EE2D[26] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x0, 0x0, 0xff,  };
static const uint8 kSpr035_Yoshi_YoshiPositionY[13] = { 0x0, 0x1, 0x1, 0x0, 0x4, 0x0, 0x0, 0x4, 0x3, 0x3, 0x0, 0x0, 0x4,  };
static const uint8 kSpr035_Yoshi_YoshiHeadYDisp[13] = { 0x0, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x8, 0x0, 0x0, 0x0, 0x0, 0x5,  };
static const uint8 kSpr035_Yoshi_YoshiShellAbility[14] = { 0x0, 0x0, 0x1, 0x2, 0x0, 0x0, 0x1, 0x2, 0x1, 0x1, 0x1, 0x3, 0x2, 0x2,  };
static const uint8 kSpr035_Yoshi_YoshiAbilityIndex[6] = { 0x3, 0x2, 0x2, 0x3, 0x1, 0x0,  };
static const uint8 kSpr035_Yoshi_YoshiFireballInitialXSpeed[3] = { 0x28, 0x24, 0x24,  };
static const uint8 kSpr035_Yoshi_YoshiFireballInitialYSpeed[3] = { 0x0, 0xf8, 0x8,  };
static const uint8 kSpr035_Yoshi_SpatOutSpriteXSpeed[4] = { 0x30, 0xd0, 0x10, 0xf0,  };
static const uint8 kSpr035_Yoshi_DATA_01F305[2] = { 0x10, 0xf0,  };
static const uint8 kSpr035_Yoshi_DATA_01F307[2] = { 0x0, 0xff,  };
static const uint8 kSpr035_Yoshi_DATA_01F3D9[2] = { 0x0, 0x4,  };
static const uint8 kSpr035_Yoshi_DATA_01F60A[16] = { 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf0, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x18,  };
static const uint8 kSpr035_Yoshi_DATA_01F61A[8] = { 0x8, 0x8, 0x8, 0x8, 0x8, 0x8, 0x8, 0x13,  };
static const uint8 kSpr02C_YoshiEgg_DATA_01F75C[4] = { 0x0, 0x1, 0x1, 0x1,  };
static const uint8 kSpr02C_YoshiEgg_YoshiEggTiles[4] = { 0x62, 0x2, 0x2, 0x0,  };
static const uint8 kSpr02C_YoshiEgg_EggShellInitialYPosLo[4] = { 0x0, 0x0, 0x8, 0x8,  };
static const uint8 kSpr02C_YoshiEgg_EggShellInitialXPosLo[4] = { 0x0, 0x8, 0x0, 0x8,  };
static const uint8 kSpr02C_YoshiEgg_EggShellInitialYSpeed[4] = { 0xe8, 0xe8, 0xf4, 0xf4,  };
static const uint8 kSpr02C_YoshiEgg_EggShellInitialXSpeed[4] = { 0xfa, 0x6, 0xfd, 0x3,  };
static const uint8 kSprXXX_Eeries_Init_XSpeed[2] = { 0x10, 0xf0,  };
static const uint8 kSprXXX_Eeries_YSpeed[2] = { 0x18, 0xe8,  };
static const uint8 kSprXXX_NonBossBoos_MaxSpeed[2] = { 0x8, 0xf8,  };
static const uint8 kSprXXX_NonBossBoos_DATA_01F8D1[4] = { 0x1, 0x2, 0x2, 0x1,  };
static const uint8 kSprXXX_NonBossBoos_BooBlockTiles[3] = { 0x8c, 0xc8, 0xca,  };
static const uint8 kSprXXX_NonBossBoos_BooBlockProp[3] = { 0xe, 0x2, 0x2,  };
static const uint8 kSpr0A7_IggyBall_XFlip[2] = { 0x40, 0x0,  };
static const uint8 kSpr0A7_IggyBall_Tiles[4] = { 0x4a, 0x4c, 0x4a, 0x4c,  };
static const uint8 kSpr0A7_IggyBall_Prop[4] = { 0x35, 0x35, 0xf5, 0xf5,  };
static const uint8 kSpr0A7_IggyBall_XSpeed[2] = { 0x10, 0xf0,  };
static const uint8 kSpr029_KoopaKid_IggyLarry_HurtXSpeed[16] = { 0x0, 0xfc, 0xf8, 0xf8, 0xf8, 0xf8, 0xf8, 0xf8, 0xf8, 0xf8, 0xf8, 0xf4, 0xf0, 0xf0, 0xec, 0xec,  };
static const uint8 kSpr029_KoopaKid_IggyLarry_WalkingAnimationFrames[16] = { 0x0, 0x1, 0x2, 0x0, 0x1, 0x2, 0x0, 0x1, 0x2, 0x0, 0x1, 0x2, 0x0, 0x1, 0x2, 0x1,  };
static const uint8 kSpr029_KoopaKid_IggyLarry_ThrowingAnimationFrames[16] = { 0x4, 0xb, 0xb, 0xb, 0xb, 0xa, 0xa, 0x9, 0x9, 0x8, 0x8, 0x7, 0x4, 0x5, 0x5, 0x5,  };
static const uint8 kSpr029_KoopaKid_IggyLarry_BallXDisp[2] = { 0x8, 0xf8,  };
static const uint8 kSpr029_KoopaKid_IggyLarry_XDisp[96] = { 0xf7, 0xff, 0x0, 0xf8, 0xf7, 0xff, 0x0, 0xf8, 0xf8, 0x0, 0x0, 0xf8, 0xfb, 0x3, 0x0, 0xf8, 0xf8, 0x0, 0x0, 0xf8, 0xfa, 0x2, 0x0, 0xf8, 0x0, 0x0, 0xf8, 0x0, 0x0, 0xf8, 0x0, 0xf8, 0x0, 0x0, 0x0, 0x0, 0xfb, 0xf8, 0x0, 0xf8, 0xf4, 0xf8, 0x0, 0xf8, 0x0, 0xf8, 0x0, 0xf8, 0x9, 0x9, 0x0, 0x10, 0x9, 0x9, 0x0, 0x10, 0x8, 0x8, 0x0, 0x10, 0x5, 0x5, 0x0, 0x10, 0x8, 0x8, 0x0, 0x10, 0x6, 0x6, 0x0, 0x10, 0x0, 0x8, 0x8, 0x8, 0x0, 0x10, 0x0, 0x10, 0x0, 0x8, 0x0, 0x8, 0x5, 0x10, 0x0, 0x10, 0xc, 0x10, 0x0, 0x10, 0x0, 0x10, 0x0, 0x10,  };
static const uint8 kSpr029_KoopaKid_IggyLarry_YDisp[48] = { 0xfa, 0xf2, 0x0, 0x9, 0xf9, 0xf1, 0x0, 0x8, 0xf8, 0xf0, 0x0, 0x8, 0xfe, 0xf6, 0x0, 0x8, 0xfc, 0xf4, 0x0, 0x8, 0xff, 0xf7, 0x0, 0x8, 0x0, 0xf0, 0xf8, 0xf0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xfc, 0x0, 0x0, 0x0, 0xf9, 0x0, 0x0, 0x0, 0x0, 0x8, 0x0, 0x8,  };
static const uint8 kSpr029_KoopaKid_IggyLarry_Tiles[48] = { 0x0, 0xc, 0x2, 0xa, 0x0, 0xc, 0x22, 0xa, 0x0, 0xc, 0x20, 0xa, 0x0, 0xc, 0x20, 0xa, 0x0, 0xc, 0x20, 0xa, 0x0, 0xc, 0x20, 0xa, 0x24, 0x1c, 0x4, 0x1c, 0xe, 0xd, 0xe, 0xd, 0xe, 0x1d, 0xe, 0x1d, 0x4a, 0xd, 0xe, 0xd, 0x4a, 0xd, 0xe, 0xd, 0x20, 0xa, 0x20, 0xa,  };
static const uint8 kSpr029_KoopaKid_IggyLarry_IggyTiles[3] = { 0x6, 0x2, 0x8,  };
static const uint16 kSpr029_KoopaKid_IggyLarry_TileSize[3] = { 0x2, 0x2, 0x3b37 };
static const uint8 kSpr029_KoopaKid_IggyLarry_InShellTiles[4] = { 0x2c, 0x2e, 0x2c, 0x2e,  };
static const uint8 kSpr029_KoopaKid_IggyLarry_InShellProp[4] = { 0x0, 0x0, 0x40, 0x0,  };

uint8 CheckNormalSpriteLevelColl_Wall(uint8 k) {  // 018008
  return Sprite(k).table1588() & 3;
}

uint8 CheckNormalSpriteLevelColl_Floor(uint8 k) {  // 01800e
  return Sprite(k).table1588() & 4;
}

uint8 CheckNormalSpriteLevelColl_Ceiling(uint8 k) {  // 018014
  return Sprite(k).table1588() & 8;
}

void SpawnNormalSpriteTurnAroundSmoke(uint8 k) {  // 01804e
  if (Sprite(k).table1588()) {
    if (!(game_flags.ice_level() | counters.global_frames() & 3)) {
      SpawnNormalSpriteTurnAroundSmoke_Entry2(k, 4, 10);
    }
  }
}

void SpawnNormalSpriteTurnAroundSmoke_Entry2(uint8 k, uint8 r0, uint8 r1) {  // 018063
  if (!CheckIfNormalSpriteOffScreen(k)) {
    uint8 j = 3;
    while (SmokeSprite(j).spriteid()) {
      if ((--j & 0x80) != 0)
        return;
    }
    SmokeSprite(j).spriteid() = 3;
    SmokeSprite(j).xpos_lo() = r0 + Sprite(k).xpos_lo();
    SmokeSprite(j).ypos_lo() = r1 + Sprite(k).ypos_lo();
    SmokeSprite(j).timer() = 19;
  }
}

void ProcessNormalSprites() {  // 01808c
  player.carrying_something_flag1() = player.carrying_something_flag2();
  player.carrying_something_flag2() = 0;
  misc.player_on_solid_sprite() = 0;
  game_flags.player_in_lakitus_cloud() = 0;
  yoshi.stray_yoshi_flag() = sprites.yoshi_slot_index();
  sprites.yoshi_slot_index() = 0;
  PcSpriteRenderer::ClearCapturedTiles();
  for (int i = SpritePool::LastIndex(); i >= 0; --i) {
    sprites.current_slotid() = static_cast<uint8>(i);
    ProcessNormalSprites_GetNormalSpriteOAMIndexAndDecrementTimers(static_cast<uint8>(i));
    if (i >= 12 && Sprite(static_cast<uint8>(i)).current_status() != 0) {
      PcSpriteRenderer::BeginSlotCapture(static_cast<uint8>(i));
      ProcessNormalSprites_HandleSprite(static_cast<uint8>(i));
      PcSpriteRenderer::EndSlotCapture(static_cast<uint8>(i));
    } else {
      ProcessNormalSprites_HandleSprite(static_cast<uint8>(i));
    }
  }
  if (game_flags.run_cluster_sprites())
    ProcessClusterSprites();
  if (!sprites.yoshi_slot_index()) {
    player.riding_yoshi_flag() = 0;
    player.relative_yposition_during_screen_shake() = 0;
  }
}

uint8 CheckIfNormalSpriteOffScreen(uint8 k) {  // 0180cb
  return Sprite(k).yoffscreen_flag() | Sprite(k).xoffscreen_flag();
}

static const uint8 kProcessNormalSpritesSpriteOAMIndexes[180] = { 0x30, 0x44, 0x58, 0x6c, 0x80, 0x94, 0xa8, 0xbc, 0xd0, 0xe4, 0x28, 0x2c, 0x80, 0x94, 0xa8, 0xbc, 0xd0, 0xe4, 0x30, 0x58, 0x0, 0x0, 0x28, 0x2c, 0x30, 0x54, 0x64, 0x74, 0x84, 0x94, 0xa4, 0xb4, 0x0, 0x0, 0x28, 0x2c, 0x30, 0x54, 0x78, 0x8c, 0xa0, 0xb4, 0xc8, 0xdc, 0xf0, 0xf8, 0x28, 0x2c, 0x30, 0x74, 0x88, 0x9c, 0xb0, 0xc4, 0xd8, 0xec, 0xf8, 0xfc, 0x28, 0x2c, 0x30, 0x84, 0xd8, 0xe0, 0xe8, 0xf0, 0xf8, 0x0, 0x0, 0x0, 0x28, 0x2c, 0x0, 0x60, 0x74, 0x88, 0x9c, 0xb0, 0xc4, 0x0, 0x0, 0x0, 0x28, 0x2c, 0x30, 0x44, 0x58, 0x6c, 0x80, 0x94, 0xa8, 0x0, 0x0, 0x0, 0x28, 0x2c, 0xa0, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x28, 0x2c, 0x30, 0x48, 0x60, 0x78, 0x8c, 0xa0, 0xb4, 0xc8, 0xdc, 0x0, 0x28, 0x2c, 0x58, 0xac, 0xc0, 0xd4, 0xe8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x28, 0x2c, 0x58, 0x6c, 0x80, 0x94, 0xa8, 0xbc, 0xd0, 0xe4, 0x0, 0x0, 0x28, 0x2c, 0x30, 0x74, 0xb8, 0xc4, 0xd0, 0xdc, 0xe8, 0xf4, 0x0, 0x0, 0x28, 0x2c, 0x30, 0x48, 0x60, 0x78, 0x90, 0xa8, 0xc0, 0xd8, 0x0, 0x0, 0x28, 0x2c, 0x30, 0x44, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x70, 0x0, 0x28, 0x2c,  };
static const uint8 kProcessNormalSprites_DATA_07F0B4[20] = { 0x0, 0xc, 0x18, 0x24, 0x30, 0x3c, 0x0, 0x48, 0x54, 0x60, 0x6c, 0x78, 0x84, 0x90, 0x9c, 0x0, 0xa8, 0xc, 0x0, 0xb4,  };

void ProcessNormalSprites_GetNormalSpriteOAMIndexAndDecrementTimers(uint8 k) {  // 0180d2
  if (k < 12) {
    Sprite(k).oamindex() =
        kProcessNormalSpritesSpriteOAMIndexes[(uint8)(kProcessNormalSprites_DATA_07F0B4[sprites.sprite_memory_setting()] + k)];
  } else {
    // Extended slots draw into an isolated virtual OAM scratch buffer (PcSpriteRenderer),
    // so give them a non-zero base offset with 52 tiles of headroom and zero overlap.
    Sprite(k).oamindex() = 0x30;
  }
  if (Sprite(k).current_status() && !game_flags.sprites_locked()) {
    if (Sprite(k).decrementing_table1540())
      --Sprite(k).decrementing_table1540();
    if (Sprite(k).decrementing_table154c())
      --Sprite(k).decrementing_table154c();
    if (Sprite(k).decrementing_table1558())
      --Sprite(k).decrementing_table1558();
    if (Sprite(k).decrementing_table1564())
      --Sprite(k).decrementing_table1564();
    if (sprites.decrementing_table1fe2()[k])
      --sprites.decrementing_table1fe2()[k];
    if (Sprite(k).decrementing_table15ac())
      --Sprite(k).decrementing_table15ac();
    if (Sprite(k).decrementing_table163e())
      --Sprite(k).decrementing_table163e();
  }
}

void ProcessNormalSprites_HandleSprite(uint8 k) {  // 018127
  uint8 v1; v1 = Sprite(k).current_status();
  if (v1) {
    if (v1 == 8)
      SprStatus08(k);
    else
      switch (v1) {
      case 0x00: SprStatus00_EmptySlot(k); break;
      case 0x01: SprStatus01_Init(k); break;
      case 0x02: SprStatus02_Dead(k); break;
      case 0x03: SprStatus03_Smushed(k); break;
      case 0x04: SprStatus04_SpinJumpKill(k); break;
      case 0x05: SprStatus02_Dead_Status05Entry(k); break;
      case 0x06: SprStatus06_GoalCoins(k); break;
      case 0x07: SprStatus00_EmptySlot_Return(k); break;
      case 0x08: SprStatus08_Return(k); break;
      case 0x09: SprStatus09_Stunned(k); break;
      case 0x0A: SprStatus0A_Kicked(k); break;
      case 0x0B: SprStatus0B_Carried(k); break;
      case 0x0C: SprStatus0C_GoalPowerUp(k); break;
      default: break;
      }
  } else {
    SprStatus00_EmptySlot(k);
  }
}

void SprStatus00_EmptySlot(uint8 k) {  // 018151
  Sprite(k).load_status_table_index() = -1;
  // Reset entity slot to legacy when sprite slot becomes empty
  ResetEntitySlot(k);
}

void SprStatus00_EmptySlot_Return(uint8 k) {  // 018156
  ;
}

void SprStatus0C_GoalPowerUp(uint8 k) {  // 018157
  SprStatus08(k);
  SubOffscreen_Bank01_Entry1(k);
  HandleNormalSpriteGravity(k);
  Sprite(k).yspeed() -= 2;
  if (CheckNormalSpriteLevelColl_Floor(k))
    SetNormalSpriteYSpeedBasedOnSlope(k);
}

void SprStatus01_Init(uint8 k) {  // 018172
  Sprite(k).current_status() = 8;
  // Always reassign slot so a reused slot never keeps a stale Entity subclass
  AssignEntityForSlot(k, Sprite(k).spriteid());
  active_entities[k]->Init();
}

void Spr0C0_SinkingLavaPlatform_Init(uint8 k) {  // 01830f
  Sprite(k).ypos_lo() += 2;
}

void Spr0C0_SinkingLavaPlatform_Init_Return(uint8 k) {  // 018313
  ;
}

void Spr0BC_BowserStatue_Init(uint8 k) {  // 018314
  ++Sprite(k).table157c();
  uint8 v1; v1 = Spr04C_ExplodingBlock_Init(k);
  Sprite(k).table00c2() = v1;
  if (v1 == 2)
    Sprite(k).table15f6() = 1;
}

void Spr0BA_TimedPlatform_Init(uint8 k) {  // 018326
  Sprite(k).table1570() = (Sprite(k).xpos_lo() & 0x10) == 0 ? -1 : 63;
}

void Spr02C_YoshiEgg_Init(uint8 k) {  // 018339
  Sprite(k).table15f6() = kSpr02C_YoshiEgg_Init_EggPalette[(Sprite(k).xpos_lo() >> 4) & 3];
  ++Sprite(k).table187b();
}

void SprXXX_ReflectingEnemy_Init(uint8 k) {  // 01834e
  Sprite(k).xspeed() = kSprXXX_ReflectingEnemy_Init_InitYSpeed[SprXXX_Generic_Init_MakeSpriteFacePlayer(k)];
  Sprite(k).yspeed() = -16;
}

void Spr0AC_DownFirstWoodenSpike_Init(uint8 k) {  // 01835b
  AddSprYPos(k, -64);
}

void Spr0AD_UpDownFirstWoodenSpike_Init(uint8 k) {  // 01836b
  Spr01E_Lakitu_Init_SetLakituType(k);
}

void Spr09A_SumoBro_Init(uint8 k) {  // 018373
  Sprite(k).table00c2() = 3;
  Sprite(k).decrementing_table1540() = 112;
}

void Spr0BD_SlidingNakedBlueKoopa_Init(uint8 k) {  // 01837d
  Sprite(k).decrementing_table1540() = 4;
}

void Spr049_ShiftingPipe_Init(uint8 k) {  // 018381
  Sprite(k).table1534() = 64;
}

void Spr09F_BanzaiBill_Init(uint8 k) {  // 018387
  if (CheckPlayerPositionRelativeToSprite_Bank01_X(k))
    AudioManager::PlaySfx3(9);
  else
    SubOffscreen_Bank01_EraseSprite(k);
}

void Spr09E_BallNChain_Init(uint8 k) {  // 018396
  Sprite(k).table187b() = 56;
}

void Spr09E_BallNChain_Init_GreyChainedPlatformEntry(uint8 k) {  // 01839a
  Sprite(k).table187b() = 48;
}

uint8 Spr04C_ExplodingBlock_Init(uint8 k) {  // 0183a4
  uint8 result = (Sprite(k).xpos_lo() >> 4) & 3;
  Sprite(k).table00c2() = kSpr04C_ExplodingBlock_Init_ExplodingBlkSpr[result];
  return result;
}

void Spr04C_ExplodingBlock_Init_MainV(uint8 k) {
  Spr04C_ExplodingBlock_Init(k);
}

void Spr08F_ScalePlatform_Init(uint8 k) {  // 0183b5
  SetHiLo(&Sprite(k).table151c(), &Sprite(k).table1534(), GetSprYPos(k));
  uint8 v1; v1 = (uint8)(Sprite(k).xpos_lo() & 0x10) >> 4;
  SetHiLo(&Sprite(k).table1602(), &Sprite(k).table00c2(), GetSprXPos(k) + kSpr08F_ScalePlatform_Init_ScalePlatWidth[v1]);
}

void Spr019_DisplayMessage_Init(uint8 k) {  // 0183da
  Sprite(k).decrementing_table1564() = 40;
}

void Spr035_Yoshi_Init(uint8 k) {  // 0183e0
  --Sprite(k).table160e();
  ++Sprite(k).table157c();
  if (yoshi.carry_over_levels_flag())
    Sprite(k).current_status() = 0;
}

void Spr035_Yoshi_Init_Return(uint8 k) {  // 0183ee
  ;
}

void SprXXX_WallFollowers_Init_SpikeTopEntry(uint8 k) {  // 0183f2
  uint8 v1; v1 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
  SprXXX_WallFollowers_Init_01841D(k, 16 * (v1 ^ 1));
  Sprite(k).table164a() = 0;
  SprXXX_WallFollowers_Init_SparkyEntry2(k);
}

void SprXXX_WallFollowers_Init_WallFollowUrchinEntry(uint8 k) {  // 018404
  AddSprYPos(k, 1);
  SprXXX_WallFollowers_Init_SparkyEntry(k);
}

void SprXXX_WallFollowers_Init_SparkyEntry(uint8 k) {  // 01840b
  SprXXX_WallFollowers_Init_01841B(k);
  SprXXX_WallFollowers_Init_SparkyEntry2(k);
}

void SprXXX_WallFollowers_Init_SparkyEntry2(uint8 k) {  // 01840e
  uint8 v1; v1 = Sprite(k).table151c() ^ 0x10;
  Sprite(k).table151c() = v1;
  Sprite(k).table00c2() = v1 >> 2;
}

void SprXXX_WallFollowers_Init_01841B(uint8 k) {  // 01841b
  SprXXX_WallFollowers_Init_01841D(k, Sprite(k).xpos_lo());
}

void SprXXX_WallFollowers_Init_01841D(uint8 k, uint8 a) {  // 01841d
  uint8 v2; v2 = 0;
  uint8 v3; v3 = a & 0x10;
  Sprite(k).table151c() = v3;
  if (!v3)
    v2 = 1;
  Sprite(k).xspeed() = kSprXXX_WallFollowers_Init_DATA_0183EF[v2];
  Sprite(k).yspeed() = kSprXXX_WallFollowers_Init_DATA_0183EF[v2 + 1];
  SprXXX_WallFollowers_Init_RipVanFishEntry(k);
}

void SprXXX_WallFollowers_Init_RipVanFishEntry(uint8 k) {  // 018431
  ++Sprite(k).table164a();
}

void Spr080_Key_Init(uint8 k) {  // 018435
  Sprite(k).current_status() = 9;
}

void Spr081_ChangingItem_Init(uint8 k) {  // 01843b
  ++Sprite(k).table00c2();
}

void Spr081_ChangingItem_Init_Return(uint8 k) {  // 01843d
  ;
}

void Spr06C_RightWallSpringboard_Init(uint8 k) {  // 01843e
  AddSprXPos(k, -8);
}

void Spr03E_PSwitch_Init(uint8 k) {  // 01844e
  bool v1; v1 = (Sprite(k).xpos_lo() & 0x10) != 0;
  Sprite(k).table151c() = v1;
  Sprite(k).table15f6() = kSpr03E_PSwitch_Init_PSwitchPal[v1];
  Sprite(k).current_status() = 9;
}

void Spr01E_Lakitu_Init(uint8 k) {  // 01846b
  for (int i = SpritePool::LastIndex(); i >= 0; --i) {
    if (i != sprites.current_slotid() && Sprite(i).current_status() == 8 && (Sprite(i).spriteid() == 0x87 || Sprite(i).spriteid() == 30)) {
      SubOffscreen_Bank01_EraseSprite(k);
      return;
    }
  }
  timers.respawn_sprite() = 0;
  timers.disappearing_sprite() = 0;
  extra_state.gen_spr_spriteid_ref() = 0;
  sprites.ypos_of_respawning_sprite() = GetSprYPos(k);
  uint8 j = FindFreeNormalSpriteSlot_HighPriority();
  if ((j & 0x80) == 0) {
    sprites.lakitu_cloud_slot_index() = j;
    Sprite(j).spriteid() = -121;
    Sprite(j).current_status() = 8;
    SetSprXPos(j, GetSprXPos(k));
    SetSprYPos(j, GetSprYPos(k));
    InitializeNormalSpriteRAMTables(j);
    timers.despawn_lakitu_cloud() = 0;
  }
  Spr01E_Lakitu_Init_SetLakituType(k);
}

void Spr01E_Lakitu_Init_SetLakituType(uint8 k) {  // 0184ce
  Sprite(k).table151c() = Sprite(k).xpos_lo() & 0x10;
}

void Spr0B1_CreateEatBlock_Init(uint8 k) {  // 0184d6
  game_flags.active_create_eat_block() = -1;
  Spr01E_Lakitu_Init_SetLakituType(k);
}

void Spr01C_BulletBill_Init(uint8 k) {  // 0184dd
  Sprite(k).table00c2() = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
  Sprite(k).decrementing_table1540() = 16;
}

void Spr095_ClappinChuck_Init(uint8 k) {  // 0184e9
  Spr095_ClappinChuck_Init_ChuckEntry_Comon(k, 8);
}

void Spr095_ClappinChuck_Init_PitchinChuckEntry(uint8 k) {  // 0184ed
  Sprite(k).table187b() = (uint8)(Sprite(k).xpos_lo() & 0x30) >> 4;
  Spr095_ClappinChuck_Init_ChuckEntry_Comon(k, 0xA);
}

void Spr095_ClappinChuck_Init_PuntinChuckEntry(uint8 k) {  // 0184fc
  Spr095_ClappinChuck_Init_ChuckEntry_Comon(k, 9);
}

void Spr095_ClappinChuck_Init_WhistlinChuckEntry(uint8 k) {  // 018500
  Spr095_ClappinChuck_Init_ChuckEntry_Comon(k, 0xB);
}

void Spr095_ClappinChuck_Init_BouncinChuckEntry(uint8 k) {  // 018504
  Spr095_ClappinChuck_Init_ChuckEntry_Comon(k, 5);
}

void Spr095_ClappinChuck_Init_DigginChuckEntry(uint8 k) {  // 018508
  Sprite(k).decrementing_table1540() = 48;
  Sprite(k).table157c() = (uint8)(Sprite(k).xpos_lo() & 0x10) >> 4;
  Spr095_ClappinChuck_Init_ChuckEntry_Comon(k, 4);
}

void Spr095_ClappinChuck_Init_ChuckEntry_Comon(uint8 k, uint8 a) {  // 01851a
  Sprite(k).table00c2() = a;
  Sprite(k).table151c() = kSpr095_ClappinChuck_Init_DATA_018526[SprXXX_Generic_Init_MakeSpriteFacePlayer(k)];
}

void Spr071_RedCapeSuperKoopa_Init(uint8 k) {  // 018528
  Sprite(k).yspeed() = 40;
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
}

void Spr073_GroundSuperKoopa_Init(uint8 k) {  // 01852e
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
  if ((Sprite(k).xpos_lo() & 0x10) != 0) {
    Sprite(k).property_bits1656() = 16;
    Sprite(k).property_bits1662() = 0x80;
    Sprite(k).property_bits1686() = 16;
  } else {
    ++Sprite(k).table1534();
  }
}

void Spr070_Pokey_Init(uint8 k) {  // 01854b
  Sprite(k).table00c2() = player.riding_yoshi_flag() ? 31 : 7;
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
}

void Spr06E_DinoRhino_Init(uint8 k) {  // 018558
  Sprite(k).table151c() = 4;
  Spr06F_DinoTorch_Init_01855D(k);
}

void Spr06F_DinoTorch_Init_01855D(uint8 k) {  // 01855d
  Sprite(k).decrementing_table1540() = -1;
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
}

void Spr09D_BubbleWithSprite_Init(uint8 k) {  // 018564
  Sprite(k).table00c2() = Spr04C_ExplodingBlock_Init(k);
  --Sprite(k).table1534();
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
}

void SprXXX_Generic_Init(uint8 k) {  // 01856e
  Sprite(k).table160e() = Sprite(k).ypos_lo() & 0x10;
  SprXXX_Generic_Init_StandardSpritesInit(k);
}

void SprXXX_Generic_Init_StandardSpritesInit(uint8 k) {  // 018575
  Sprite(k).table1570() = GetRand();
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
}

uint8 SprXXX_Generic_Init_MakeSpriteFacePlayer(uint8 k) {  // 01857c
  uint8 result = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
  Sprite(k).table157c() = result;
  return result;
}

void SprXXX_Generic_Init_MakeSpriteFacePlayerV(uint8 k) {
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
}

void SprXXX_Generic_Init_Return(uint8 k) {  // 018583
  ;
}

void Spr0B3_BowserStatueFire_Init(uint8 k) {  // 018584
  AudioManager::PlaySfx3(23);
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
}

void Spr076_Star_Init(uint8 k) {  // 01858b
  ++Sprite(k).table00c2();
}

void Spr0AA_Fishbone_Init(uint8 k) {  // 01858e
  Sprite(k).decrementing_table1540() = GetRand() & 0x1F;
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
}

void SprXXX_RegularPiranhaPlant_Init(uint8 k) {  // 01859a
  Sprite(k).table15f6() |= 0x80;
  AddSprYPos(k, -16);
  SprXXX_RegularPiranhaPlant_Init_ShiftSpriteDown(k);
}

void SprXXX_RegularPiranhaPlant_Init_ShiftSpriteDown(uint8 k) {  // 0185b0
  Sprite(k).xpos_lo() += 8;
  AddSprYPos(k, -1);
}

void SprStatus08_Return(uint8 k) {  // 0185c2
  ;
}

void SprStatus08(uint8 k) {  // 0185c3
  sprites.position_disp() = 0;
  // Handle dynamic sprite ID mutation (e.g. ParaGoomba -> Goomba, Koopa -> Naked Koopa)
  uint8 id = Sprite(k).spriteid();
  if (active_entities[k] != legacy_entities[k].get() && active_entities[k]->sprite_id != id) {
    AssignEntityForSlot(k, id);
  }
  // Dispatch through entity system (with optional per-instance Lua override hook)
  if (EntityManager::RunSlotUpdateHook(k))
    return;
  active_entities[k]->Update();
}

void Spr06E_DinoRhino(uint8 k) {  // 01875e
  Spr06F_DinoTorch(k);
}

void Spr04A_GoalSphere(uint8 k) {  // 018763
  GenericGFXRtDraw1Tile16x16(k);
  if (!game_flags.sprites_locked()) {
    SpawnSparkles_GoalSphereEntry(k, game_flags.sprites_locked() | counters.global_frames() & 0x1F);
    if (CheckPlayerToNormalSpriteCollision(k) & 1) {
      Sprite(k).current_status() = 0;
      timers.end_level() = -1;
      misc.music_register_backup() = -1;
      AudioManager::PlayMusic(11);
    }
  }
}

void Spr091_CharginChuck_Init(uint8 k) {  // 018869
}

void Spr052_MovingLedgeHole_Init(uint8 k) {  // 018890
  --Sprite(k).ypos_lo();
}

void SprXXX_Generic_JumpOverKickedObject(uint8 k) {  // 018898
  if (((counters.global_frames() ^ k) & 3) == 0) {
    int v1 = SpritePool::LastIndex();
    while (1) {
      if (Sprite(v1).current_status() == 10) {
        CollInfo ci;
        SetHiLo(&ci.r8, &ci.r0, GetSprXPos(v1) - 26);
        ci.r2 = 68;
        SetHiLo(&ci.r9, &ci.r1, GetSprYPos(v1));
        ci.r3 = 16;
        Hitbox::GetSpriteClippingA(k, &ci);
        if (Hitbox::CheckContactLegacy(&ci)) {
          if (CheckNormalSpriteLevelColl_Floor(k))
            break;
        }
      }
      if (--v1 < 0)
        return;
    }
    if (Sprite(v1).table157c() != Sprite(k).table157c()) {
      Sprite(k).yspeed() = -64;
      Sprite(k).decrementing_table163e() = 0;
    }
  }
}

void SprXXX_Generic_NakedKoopaEntry(uint8 k) {  // 018904
  if (game_flags.sprites_locked())
    SprXXX_Generic_018908(k);
  else
    SprXXX_Generic_018952(k);
}

void SprXXX_Generic_018908(uint8 k) {  // 018908
  if (Sprite(k).decrementing_table163e() < 0x80 || game_flags.sprites_locked())
    sub_1891F(k);
  else
    SprXXX_Generic_018913(k);
}

void SprXXX_Generic_018913(uint8 k) {  // 018913
  SetNormalSpriteAnimationFrame(k);
  Sprite(k).table1602() += 5;
  sub_1891F(k);
}

void sub_1891F(uint8 k) {  // 01891f
  SprXXX_Generic_018931(k);
  HandleNormalSpriteGravity(k);
  Sprite(k).xspeed() = 0;
  if (CheckNormalSpriteLevelColl_Floor(k))
    Sprite(k).yspeed() = 0;
  CheckNormalSpriteToNormalSpriteCollision(k);
  SprXXX_Generic_Spr0to13Gfx(k);
}

void SprXXX_Generic_018931(uint8 k) {  // 018931
  if (Sprite(k).spriteid() == 2) {
    CheckPlayerToNormalSpriteCollision(k);
  } else {
    Sprite(k).property_bits167a() |= 0x80;
    if (CheckPlayerToNormalSpriteCollision(k) & 1)
      KickHelplessSprite(k);
    Sprite(k).property_bits167a() &= ~0x80;
  }
}

void SprXXX_Generic_018952(uint8 k) {  // 018952
  uint8 v2;

  uint8 v1; v1 = Sprite(k).decrementing_table163e();
  if (v1) {
    if (v1 == 0x80) {
      SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
      v1 = Sprite(k).spriteid();
      if (v1 != 2) {
        v1 = -32; // bug?
        Sprite(k).yspeed() = -32;
      }
      Sprite(k).decrementing_table163e() = 0;
    }
    if (v1 != 1 || (v2 = Sprite(k).table160e(), Sprite(v2).current_status() != 9) || (uint8)(Sprite(k).xpos_lo() - Sprite(v2).xpos_lo() + 18) >= 0x24) {
      SprXXX_Generic_018908(k);
      return;
    }
    CheckNormalSpriteToNormalSpriteColl_PlayKickSfx();
    CheckNormalSpriteToNormalSpriteColl_01A755(k);
    uint8 v3; v3 = Sprite(k).table160e();
    Sprite(v3).xspeed() = kCheckNormalSpriteToNormalSpriteColl_DATA_01A6D7[Sprite(k).table157c()];
    Sprite(v3).current_status() = 10;
    Sprite(v3).table00c2() = Sprite(v3).decrementing_table1540();
    Sprite(v3).decrementing_table1564() = 8;
    if ((Sprite(v3).property_bits167a() & 0x10) != 0)
      Sprite(v3).yspeed() = -32;
  }
  if (!Sprite(k).table1528()) {
    if (Sprite(k).table1534()) {
      uint8 v8; v8 = Sprite(k).table160e();
      if (Sprite(v8).current_status() != 10) {
        Sprite(k).table1534() = 0;
LABEL_43:
        Sprite(k).table1570() = 0;
        SprXXX_Generic_018B43(k);
        return;
      }
      Sprite(v8).table1528() = 10;
      if (CheckNormalSpriteLevelColl_Wall(k)) {
        Sprite(v8).xspeed() = 0;
        Sprite(k).xspeed() = 0;
      }
      if (!CheckNormalSpriteLevelColl_Floor(k))
        goto LABEL_43;
      uint8 r0; r0 = game_flags.ice_level() ? 1 : 2;
      uint8 v10; v10 = Sprite(v8).xspeed();
      if (v10 >= 2) {
        if ((int8)(v10 - 2) < 0)
          v10 += 2 * r0;
        uint8 v11; v11 = v10 - r0;
        Sprite(v8).xspeed() = v11;
        Sprite(k).xspeed() = v11;
        SpawnNormalSpriteTurnAroundSmoke(k);
        goto LABEL_43;
      }
      Sprite(k).xspeed() = 0;
      Sprite(v8).xspeed() = 0;
      Sprite(k).table1534() = 0;
      Sprite(v8).current_status() = 9;
      CheckPlayerToNormalSpriteColl_01AA0B(v8);
      if (Sprite(v8).decrementing_table1540())
        Sprite(v8).decrementing_table1540() = -1;
    }
    uint8 t0 = Sprite(k).table00c2();
    if (t0) {
      --Sprite(k).table00c2();
      Sprite(k).table1602() = (t0 < 8) ? 0 : 4;
      CheckPlayerToNormalSpriteCollision(k);
      CheckNormalSpriteToNormalSpriteCollision(k);
      SprXXX_Generic_Spr0to13Gfx(k);
    } else if (Sprite(k).decrementing_table1558() == 1) {
      uint8 v13; v13 = Sprite(k).table1594();
      if (Sprite(v13).current_status() >= 8 && (Sprite(v13).yspeed() & 0x80) == 0 && Sprite(v13).spriteid() != 33) {
        CollInfo ci;
        Hitbox::GetSpriteClippingA(k, &ci);
        Hitbox::GetSpriteClippingB(v13, &ci);
        if (Hitbox::CheckContactLegacy(&ci)) {
          SubOffscreen_Bank01_EraseSprite(k);
          uint8 v14; v14 = Sprite(k).table1594();
          Sprite(v14).decrementing_table1558() = 16;
          Sprite(v14).table160e() = Sprite(k).spriteid();
        }
      }
    } else {
      SprXXX_Generic_Spr0to13Main(k);
    }
    return;
  }
  if (CheckNormalSpriteLevelColl_Wall(k))
    Sprite(k).xspeed() = 0;
  if (!CheckNormalSpriteLevelColl_Floor(k))
    goto LABEL_23;
  uint8 v4; v4 = 2;
  if (game_flags.ice_level())
    v4 = 1;
  uint8 r0; r0 = v4;
  uint8 v5; v5 = Sprite(k).xspeed();
  if (v5 >= 2) {
    if ((int8)(v5 - 2) < 0)
      v5 += r0 + r0;
    Sprite(k).xspeed() = v5 - r0;
    SpawnNormalSpriteTurnAroundSmoke(k);
LABEL_23:
    Sprite(k).table1570() = 0;
    SprXXX_Generic_018B43(k);
    get_OamEnt(oam_state.buf(), Sprite(k).oamindex())[64].charnum = (Sprite(k).spriteid() != 2) ? 0x86 : 0xE6;
    return;
  }
  if (CheckNormalSpriteLevelColl_Floor(k)) {
    Sprite(k).decrementing_table163e() = (Sprite(k).spriteid() == 2) ? -96 : -1;
  }
  Sprite(k).table1528() = 0;
  SprXXX_Generic_018913(k);
}

void SprXXX_Generic_ExplodeBomb(uint8 k) {  // 018ada
  BobOmbExplosion(k);
}

void SprXXX_Generic_BobOmbEntry(uint8 k) {  // 018ae5
  if (Sprite(k).table1534()) {
    SprXXX_Generic_ExplodeBomb(k);
  } else if (Sprite(k).decrementing_table1540()) {
    SprXXX_Generic_SpinyEntry(k);
  } else {
    Sprite(k).current_status() = 9;
    Sprite(k).decrementing_table1540() = 64;
    GenericGFXRtDraw1Tile16x16(k);
  }
}

void SprXXX_Generic_SpinyEntry(uint8 k) {  // 018afc
  if (game_flags.sprites_locked()) {
    CheckPlayerToNormalSpriteCollision(k);
    CheckNormalSpriteToNormalSpriteCollision(k);
    SprXXX_Generic_Spr0to13Gfx(k);
  } else {
    SprXXX_Generic_Spr0to13Main(k);
  }
}

void SprXXX_Generic_Spr0to13Main(uint8 k) {  // 018b0a
  if (CheckNormalSpriteLevelColl_Floor(k)) {
    uint8 v1; v1 = Sprite(k).table157c();
    if (kSprXXX_Generic_Spr0to13Prop[Sprite(k).spriteid()] & 1)
      v1 += 2;
    uint8 v2; v2 = kSprXXX_Generic_Spr0to13SpeedX[v1];
    if ((v2 ^ Sprite(k).slope_surface_its_on()) & 0x80)
      v2 += Sprite(k).slope_surface_its_on();
    Sprite(k).xspeed() = v2;
  }
  if ((Sprite(k).table1588() & (uint8)(Sprite(k).table157c() + 1) & 3) != 0)
    Sprite(k).xspeed() = 0;
  if (CheckNormalSpriteLevelColl_Ceiling(k))
    Sprite(k).yspeed() = 0;
  SprXXX_Generic_018B43(k);
}

void SprXXX_Generic_018B43(uint8 k) {  // 018b43
  SubOffscreen_Bank01_Entry1(k);
  HandleNormalSpriteGravity(k);
  SetNormalSpriteAnimationFrame(k);
  if (CheckNormalSpriteLevelColl_Floor(k)) {
    SetNormalSpriteYSpeedBasedOnSlope(k);
    Sprite(k).table151c() = 0;
    uint8 v3; v3 = kSprXXX_Generic_Spr0to13Prop[Sprite(k).spriteid()];
    if ((v3 & 4) != 0 && (Sprite(k).table1570() & 0x7F) == 0) {
      uint8 v2; v2 = Sprite(k).table157c();
      SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
      if (v2 != Sprite(k).table157c())
        Sprite(k).decrementing_table15ac() = 8;
    }
    if ((v3 & 8) != 0)
      SprXXX_Generic_JumpOverKickedObject(k);
  } else {
    uint8 v1; v1 = Sprite(k).spriteid();
    if ((kSprXXX_Generic_Spr0to13Prop[v1] & 0x80) == 0)
      Sprite(k).table1570() = 0;
    else
      SetNormalSpriteAnimationFrame(k);
    if ((kSprXXX_Generic_Spr0to13Prop[v1] & 2) != 0 &&
        !(Sprite(k).table1534() | (uint8)(Sprite(k).table1528() | Sprite(k).decrementing_table1558() | Sprite(k).table151c()))) {
      ChangeNormalSpriteDirection(k);
      Sprite(k).table151c() = 1;
    }
  }
  if (Sprite(k).table1528())
    SprXXX_Generic_018931(k);
  else
    CheckPlayerToNormalSpriteCollision(k);
  CheckNormalSpriteToNormalSpriteCollision(k);
  ChangeNormalSpriteDirection_CheckIfTouchingWall(k);
  SprXXX_Generic_Spr0to13Gfx(k);
}

void SprXXX_Generic_Spr0to13Gfx(uint8 k) {  // 018bc3
  uint8 v5; v5 = Sprite(k).table157c();
  uint8 v1; v1 = Sprite(k).decrementing_table15ac();
  if (v1) {
    Sprite(k).table1602() = 2;
    Sprite(k).table157c() ^= v1 >= 5;
  }
  if ((kSprXXX_Generic_Spr0to13Prop[Sprite(k).spriteid()] & 0x40) != 0) {
    uint16 old_y; old_y = GetSprYPos(k);
    SetSprYPos(k, old_y - (!(Sprite(k).table1602() & 1) + 15));
    GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
    SetSprYPos(k, old_y);
    if (Sprite(k).spriteid() >= 8)
      DrawWingTiles_ParaKoopaEntry(k);
  } else {
    GenericGFXRtDraw1Tile16x16(k);
  }
  Sprite(k).table157c() = v5;
}

void Spr014_SpinyEgg(uint8 k) {  // 018c18
  if (!game_flags.sprites_locked() && Sprite(k).current_status() == 8) {
    SetNormalSpriteAnimationFrame(k);
    HandleNormalSpriteGravity(k);
    --Sprite(k).yspeed();
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      Sprite(k).spriteid() = 19;
      InitializeNormalSpriteRAMTables(k);
      SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
      MakeStunnedSpriteBounceOrSlowDownOnGround(k);
    }
    ChangeNormalSpriteDirection_CheckIfTouchingWall(k);
    CheckPlayerAndNormalSpriteCollisions(k);
  }
  SubOffscreen_Bank01_Entry1(k);
  GenericGFXRtDraw4Tiles8x8Square(k, 2);
}

void SprXXX_Generic_GreenParaKoopaEntry(uint8 k) {  // 018c4d
  if (game_flags.sprites_locked()) {
    SprXXX_Generic_018CB7(k);
  } else {
    uint8 v1; v1 = Sprite(k).table157c();
    uint8 v2; v2 = kSprXXX_Generic_Spr0to13SpeedX[v1];
    if ((v2 ^ Sprite(k).slope_surface_its_on()) & 0x80)
      v2 += Sprite(k).slope_surface_its_on();
    Sprite(k).xspeed() = v2;
    if ((Sprite(k).table1588() & (uint8)(v1 + 1) & 3) != 0)
      Sprite(k).xspeed() = 0;
    if (Sprite(k).spriteid() == 8) {
      UpdateNormalSpritePosition_X(k);
      Sprite(k).yspeed() = (Sprite(k).table1570() & 0x20) ? 4 : -4;
      UpdateNormalSpritePosition_Y(k);
    } else {
      HandleNormalSpriteGravity(k);
      --Sprite(k).yspeed();
    }
    CheckPlayerAndNormalSpriteCollisions(k);
    if (CheckNormalSpriteLevelColl_Ceiling(k))
      Sprite(k).yspeed() = 0;
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      SetNormalSpriteYSpeedBasedOnSlope(k);
      Sprite(k).yspeed() = Sprite(k).table160e() ? -48 : -80;
    }
    ChangeNormalSpriteDirection_CheckIfTouchingWall(k);
    SetNormalSpriteAnimationFrame(k);
    SubOffscreen_Bank01_Entry1(k);
    SprXXX_Generic_018CB7(k);
  }
}

void SprXXX_Generic_018CB7(uint8 k) {  // 018cb7
  SprXXX_Generic_Spr0to13Gfx(k);
}

void SprXXX_Generic_HorizontalRedParaKoopaEntry(uint8 k) {  // 018cbe
  SubOffscreen_Bank01_Entry2(k);
  SprXXX_Generic_018CC6(k);
}

void SprXXX_Generic_VerticalRedParaKoopaEntry(uint8 k) {  // 018cc3
  SubOffscreen_Bank01_Entry1(k);
  SprXXX_Generic_018CC6(k);
}

void SprXXX_Generic_018CC6(uint8 k) {  // 018cc6
  if (!game_flags.sprites_locked()) {
    uint8 v4; v4 = Sprite(k).table157c();
    SetFacingDirectionBasedOnSpeed(k);
    if (v4 != Sprite(k).table157c())
      Sprite(k).decrementing_table15ac() = 8;
    SetNormalSpriteAnimationFrame(k);
    if (Sprite(k).spriteid() == 10) {
      UpdateNormalSpritePosition_Y(k);
    } else {
      Sprite(k).yspeed() = ((Sprite(k).table1570() & 0x20) != 0) ? 4 : -4;
      UpdateNormalSpritePosition_Y(k);
      UpdateNormalSpritePosition_X(k);
    }
    if (!Sprite(k).decrementing_table1540() && (++Sprite(k).table00c2() & 3) == 0) {
      uint8 v2; v2 = Sprite(k).table151c() & 1;
      uint8 v3; v3 = kSprXXX_Generic_DATA_018CBA[v2] + Sprite(k).xspeed();
      Sprite(k).yspeed() = v3;
      Sprite(k).xspeed() = v3;
      if (v3 == kSprXXX_Generic_DATA_018CBC[v2]) {
        ++Sprite(k).table151c();
        Sprite(k).decrementing_table1540() = 48;
      }
    }
    CheckPlayerAndNormalSpriteCollisions(k);
  }
  SprXXX_Generic_018CB7(k);
}

void Spr010_ParaGoomba(uint8 k) {  // 018d2e
  SubOffscreen_Bank01_Entry1(k);
  if (game_flags.sprites_locked()) {
    Spr010_ParaGoomba_018DAC(k);
  } else {
    SetXSpeedBasedOnNormalSpriteFacingDirection(k);
    HandleNormalSpriteGravity(k);
    --Sprite(k).yspeed();
    Sprite(k).table1602() = (Sprite(k).table00c2() & 8) != 0;
    Spr010_ParaGoomba_018DAC(k);
    ++Sprite(k).table00c2();
    if (!Sprite(k).table151c() && (Sprite(k).yspeed() & 0x80) != 0)
      Sprite(k).table1570() += 2;
    ++Sprite(k).table1570();
    if (CheckNormalSpriteLevelColl_Ceiling(k))
      Sprite(k).yspeed() = 0;
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      if ((Sprite(k).table00c2() & 0x3F) == 0)
        SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
      SetNormalSpriteYSpeedBasedOnSlope(k);
      if (!Sprite(k).table151c())
        Sprite(k).table1570() = 0;
      if (!Sprite(k).decrementing_table1540()) {
        ++Sprite(k).table151c();
        uint8 v1; v1 = -16;
        if (Sprite(k).table151c() == 4) {
          Sprite(k).table151c() = 0;
          Sprite(k).decrementing_table1540() = GetRand() & 0x2F | 0x50;
          v1 = -48;
        }
        Sprite(k).yspeed() = v1;
      }
    }
    ChangeNormalSpriteDirection_CheckIfTouchingWall(k);
    CheckPlayerAndNormalSpriteCollisions(k);
  }
}

void Spr010_ParaGoomba_018DAC(uint8 k) {  // 018dac
  Spr010_ParaGoomba_GoombaWingDraw(k);
  Sprite(k).oamindex() += 4;
  GenericGFXRtDraw1Tile16x16(k);
}

void SetXSpeedBasedOnNormalSpriteFacingDirection(uint8 k) {  // 018dbb
  uint8 v1; v1 = -8;
  if (!Sprite(k).table157c())
    v1 = 8;
  Sprite(k).xspeed() = v1;
}

void Spr010_ParaGoomba_GoombaWingDraw(uint8 k) {  // 018de9
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r5; r5 = Sprite(k).table1602() + ((Sprite(k).table1570() >> 2) & 2);
  uint8 r2; r2 = 2 * r5;
  uint8 r4; r4 = Sprite(k).table157c();
  uint8 v1; v1 = Sprite(k).oamindex();
  for (int8 i = 1; i >= 0; i--) {
    uint8 r3; r3 = i;
    uint8 v3; v3 = r2 + i;
    uint8 v8; v8 = r2 + i;
    if (!r4)
      v3 += 8;
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v1);
    oam[64].xpos = kSpr010_ParaGoomba_WingXDisp[v3] + drt.x;
    oam[64].ypos = kSpr010_ParaGoomba_WingYDisp[v8] + drt.y;
    int v5; v5 = r5;
    oam[64].charnum = kSpr010_ParaGoomba_WingTiles[r5];
    sprites.oamtile_size_buffer()[(v1 >> 2) + 64] = kSpr010_ParaGoomba_WingTileSize[v5];
    uint8 v6; v6 = r3;
    uint8 v7; v7 = kSpr010_ParaGoomba_WingProp[r3];
    if (!(r4 & 1))
      v7 ^= 0x40;
    get_OamEnt(oam_state.buf(), v1)[64].flags = sprites.tile_priority() | v7;
    v1 += 8;
  }
  FinishOAMWrite(k, 0xFF, 2);
}

void SetNormalSpriteAnimationFrame(uint8 k) {  // 018e5f
  Sprite(k).table1602() = (++Sprite(k).table1570() & 8) != 0;
}

void Spr01A_ClassicPiranhaPlant(uint8 k) {  // 018e76
  if (!Sprite(k).table1594()) {
    uint8 v3; v3 = sprites.tile_priority();
    if (!Sprite(k).table15d0())
      sprites.tile_priority() = 16;
    GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    oam[66].flags = oam[66].flags & 0xF0 | 0xB;
    sprites.tile_priority() = v3;
  }
  SubOffscreen_Bank01_Entry1(k);
  if (!game_flags.sprites_locked()) {
    SetNormalSpriteAnimationFrame(k);
    if (!Sprite(k).table1594())
      CheckPlayerAndNormalSpriteCollisions(k);
    if (Sprite(k).decrementing_table1540()) {
      uint8 v2; v2 = kSprXXX_RegularPiranhaPlant_YSpeed[Sprite(k).table00c2() & 3];
      if (Sprite(k).spriteid() == 42)
        v2 = -v2;
      Sprite(k).yspeed() = v2;
      UpdateNormalSpritePosition_Y(k);
    } else {
      uint8 r0; r0 = Sprite(k).table00c2() & 3;
      if (r0 || (CheckPlayerPositionRelativeToSprite_Bank01_X(k), Sprite(k).table1594() = 1, (uint8)(player.current_xpos() - GetSprXPos(k) + 0x1b) >= 0x37)) {
        Sprite(k).table1594() = 0;
        Sprite(k).decrementing_table1540() = kSprXXX_RegularPiranhaPlant_PhaseTimers[r0];
        ++Sprite(k).table00c2();
      }
    }
  }
}

uint8 CheckAvailableExtendedSpriteSlot(uint8 k) {  // 018eef
  uint8 j = 7;
  while (ExtSprite(j).spriteid()) {
    if ((--j & 0x80) != 0) {
      if ((--sprites.ext_spr_slot_to_overwrite() & 0x80) != 0)
        sprites.ext_spr_slot_to_overwrite() = 7;
      return sprites.ext_spr_slot_to_overwrite();
    }
  }
  return j;
}

void Spr01D_HoppingFlame(uint8 k) {  // 018f0d
  if (!game_flags.sprites_locked()) {
    ++Sprite(k).table1602();
    SetNormalSpriteAnimationFrame(k);
    HandleNormalSpriteGravity(k);
    --Sprite(k).yspeed();
    SetXSpeedBasedOnNormalSpriteFacingDirection(k);
    Sprite(k).xspeed() *= 2;
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      Sprite(k).xspeed() = 0;
      SetNormalSpriteYSpeedBasedOnSlope(k);
      uint8 v1; v1 = Sprite(k).decrementing_table1540();
      if (v1) {
        if (v1 == 1)
          Spr01D_HoppingFlame_018F50(k);
      } else {
        Sprite(k).decrementing_table1540() = GetRand() & 0x1F | 0x20;
      }
    }
    ChangeNormalSpriteDirection_CheckIfTouchingWall(k);
    CheckPlayerToNormalSpriteCollision(k);
  }
  SubOffscreen_Bank01_Entry1(k);
  GenericGFXRtDraw1Tile16x16(k);
}

void Spr01D_HoppingFlame_018F50(uint8 k) {  // 018f50
  Sprite(k).yspeed() = GetRand() & 0xF | 0xD0;
  if ((misc.random_byte1() & 3) == 0)
    SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
  if (!CheckIfNormalSpriteOffScreen(k)) {
    uint8 j = CheckAvailableExtendedSpriteSlot(k);
    SetHiLo(&ExtSprite(j).xpos_hi(), &ExtSprite(j).xpos_lo(), GetSprXPos(k) + 4);
    SetHiLo(&ExtSprite(j).ypos_hi(), &ExtSprite(j).ypos_lo(), GetSprYPos(k) + 8);
    ExtSprite(j).spriteid() = 3;
    ExtSprite(j).decrementing_table176f() = -1;
  }
}

void Spr01E_Lakitu(uint8 k) {  // 018f97
  Sprite(k).table1602() = Sprite(k).decrementing_table1558() ? 2 : 0;
  GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
  if (Sprite(k).decrementing_table1558()) {
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    oam[65].ypos -= 3;
  }
  if (Sprite(k).table151c())
    Spr01E_Lakitu_LakituFishingLineDraw(k);
  CheckPlayerAndNormalSpriteCollisions(k);
}

void CheckPlayerAndNormalSpriteCollisions(uint8 k) {  // 018fc1
  CheckNormalSpriteToNormalSpriteCollision(k);
  CheckPlayerToNormalSpriteCollision(k);
}

void Spr01C_BulletBill(uint8 k) {  // 018fe7
  Sprite(k).table157c() = 1;
  if (!game_flags.sprites_locked()) {
    uint8 v1; v1 = Sprite(k).table00c2();
    Sprite(k).table15f6() = kSpr01C_BulletBill_Prop[v1];
    Sprite(k).table1602() = kSpr01C_BulletBill_AnimationFrame[v1];
    Sprite(k).xspeed() = kSpr01C_BulletBill_XSpeed[v1];
    Sprite(k).yspeed() = kSpr01C_BulletBill_YSpeed[v1];
    UpdateNormalSpritePosition_X(k);
    UpdateNormalSpritePosition_Y(k);
    HandleNormalSpriteLevelCollision(k);
    CheckPlayerAndNormalSpriteCollisions(k);
  }
  SubOffscreen_Bank01_Entry1(k);
  if ((uint8)(Sprite(k).ypos_lo() - mirror.current_layer1_ypos()) >= 0xF0)
    Sprite(k).current_status() = 0;
  if (Sprite(k).decrementing_table1540())
    SprStatus09_Stunned_BulletBillEntry(k);
  else
    GenericGFXRtDraw1Tile16x16(k);
}

void HandleNormalSpriteGravity(uint8 k) {  // 019032
  UpdateNormalSpritePosition_Y(k);
  uint8 v1; v1 = 0;
  if (Sprite(k).table164a()) {
    v1 = 1;
    if ((int8)Sprite(k).yspeed() <= -25)
      Sprite(k).yspeed() = -24;
  }
  uint8 v2; v2 = Sprite(k).yspeed();
  bool v3; v3 = (int8)(kHandleNormalSpriteGravity_YAcceleration[v1] + v2) < 0;
  uint8 v4; v4 = kHandleNormalSpriteGravity_YAcceleration[v1] + v2;
  Sprite(k).yspeed() = v4;
  if (!v3 && v4 >= kHandleNormalSpriteGravity_MaxYSpeed[v1])
    Sprite(k).yspeed() = kHandleNormalSpriteGravity_MaxYSpeed[v1];
  uint8 old_xspeed = Sprite(k).xspeed();
  if (Sprite(k).table164a()) {
    uint8 v7; v7 = (int8)old_xspeed >> 1;
    Sprite(k).xspeed() = ((int8)v7 >> 1) + v7;
  }
  UpdateNormalSpritePosition_X(k);
  Sprite(k).xspeed() = old_xspeed;
  if (Sprite(k).no_level_collision_flag())
    Sprite(k).table1588() = 0;
  else
    HandleNormalSpriteLevelCollision(k);
}

void ChangeNormalSpriteDirection_CheckIfTouchingWall(uint8 k) {  // 019089
  if ((Sprite(k).table1588() & (uint8)(Sprite(k).table157c() + 1) & 3) != 0)
    ChangeNormalSpriteDirection(k);
}

void ChangeNormalSpriteDirection(uint8 k) {  // 019098
  if (!Sprite(k).decrementing_table15ac()) {
    Sprite(k).decrementing_table15ac() = 8;
    ChangeNormalSpriteDirection_FlipXSpeedAndDirection(k);
  }
}

void ChangeNormalSpriteDirection_FlipXSpeedAndDirection(uint8 k) {  // 0190a2
  Sprite(k).xspeed() = -Sprite(k).xspeed();
  Sprite(k).table157c() ^= 1;
}

void HandleNormalSpriteLevelCollision(uint8 k) {  // 019140
  sprites.distance_to_snap_down_to_nearest_tile() = 0;
  Sprite(k).table1588() = 0;
  Sprite(k).slope_surface_its_on() = 0;
  misc.scratch7e185e() = 0;
  sprites.second_tracked_sprite_index() = Sprite(k).table164a();
  Sprite(k).table164a() = 0;
  HandleNormalSpriteLevelColl_019211(k);
  if ((misc.level_layout_flags() & 0x80) != 0) {
    ++misc.scratch7e185e();
    AddSprXYPos(k, misc.second_level_layer_xpos(), misc.second_level_layer_ypos());
    HandleNormalSpriteLevelColl_019211(k);
    AddSprXYPos(k, -misc.second_level_layer_xpos(), -misc.second_level_layer_ypos());
    int8 v6; v6 = Sprite(k).table1588();
    if (v6 < 0 && (v6 & 3) == 0)
      AddSprXPos(k, -(int8)misc.layer2_xdisp());
  }
  if ((Sprite(k).property_bits190f() & 0x80) != 0 && (Sprite(k).table1588() & 3) != 0) {
    uint8 v8; v8 = Sprite(k).table1588() & 3;
    if (!Sprite(k).table15d0()) {
      AddSprXPos(k, PAIR16(kHandleNormalSpriteLevelColl_DATA_019286[v8 - 1], kHandleNormalSpriteLevelColl_DATA_019284[v8 - 1]));
      if (!Sprite(k).xspeed())
        Sprite(k).table1588() &= 0xFC;
    }
  }
  // note: carry issue
  uint8 t; t = sprites.second_tracked_sprite_index() ^ Sprite(k).table164a();
  if (t && !(sprites.decrementing_table1fe2()[k] | Sprite(k).property_bits166e() & 0x40)) {
    if ((t & 0x80) || (misc.nmito_use_flag() & 0x80) != 0)
      SpawnLavaSplash(k);
    else
      SpawnWaterSplash(k);
  }
}

void HandleNormalSpriteLevelColl_019211(uint8 k) {  // 019211
  uint8 v3;
  PointU16 pt;

  if (sprites.sprite_buoyancy_settings()) {
    uint8 v1; v1 = game_flags.underwater_level();
    if (game_flags.underwater_level()) {
LABEL_13:
      Sprite(k).table164a() = v1;
      goto LABEL_14;
    }
    if (HandleNormalSpriteLevelColl_01944D(k, 0x3C, &pt)) {
      if (level.currently_processed_map16_tile_lo() < 0x6E)
        goto LABEL_14;
      int8 v2; v2 = CheckWaterSlope(level.currently_processed_map16_tile_lo()) & 1;
      v3 = level.currently_processed_map16_tile_lo();
      if (!v2)
        goto LABEL_14;
      if (v2)
        goto LABEL_8;
    }
    v3 = level.currently_processed_map16_tile_lo();
    if (level.currently_processed_map16_tile_lo() < 6) {
LABEL_8:;
      uint8 v4; v4 = v3;
      v1 = Sprite(k).table164a() | 1;
      if (v4 == 4) {
        int8 v6; v6 = Sprite(k).table164a() | 1;
        if (Sprite(k).spriteid() == 53 || (Sprite(k).property_bits167a() & 2) == 0) {
          Sprite(k).current_status() = 5;
          Sprite(k).decrementing_table1558() = 64;
        }
        v1 = v6 | 0x80;
      }
      goto LABEL_13;
    }
  }
LABEL_14:
  if ((Sprite(k).property_bits1686() & 0x80) == 0 &&
      (!misc.scratch7e185e() || (sprites.sprite_buoyancy_settings() & 0x40) == 0 && (Sprite(k).property_bits166e() & 0x80) == 0)) {
    HandleNormalSpriteLevelColl_0192C9(k);
    if ((Sprite(k).property_bits190f() & 0x80) == 0 || Sprite(k).decrementing_table15ac() | Sprite(k).xspeed()) {
      uint8 v5; v5 = Sprite(k).xspeed();
      if (v5)
        HandleNormalSpriteLevelColl_01928E(k, 4 * v5 + __CFSHL__(v5, 1));
    } else {
      HandleNormalSpriteLevelColl_01928E(k, counters.global_frames());
    }
  }
}

void HandleNormalSpriteLevelColl_01928E(uint8 k, uint8 a) {  // 01928e
  uint8 r15; r15 = a & 1;
  PointU16 pt;

  sprites.map16_tile_touched_horiz_hi() = HandleNormalSpriteLevelColl_019441(k, r15, &pt);
  if (sprites.map16_tile_touched_horiz_hi()) {
    if (level.currently_processed_map16_tile_lo() >= 0x11 && level.currently_processed_map16_tile_lo() < 0x6E) {
      HandleNormalSpriteLevelColl_019425(k, pt.x, pt.y, r15);
      level.copy_of_currently_processed_map16_tile_lo2() = level.currently_processed_map16_tile_lo();
      if (misc.scratch7e185e())
        Sprite(k).table1588() |= 0x40;
    }
  }
  sprites.map16_tile_touched_horiz_lo() = level.currently_processed_map16_tile_lo();
}

void HandleNormalSpriteLevelColl_0192C9(uint8 k) {  // 0192c9
  PointU16 pt;
  uint8 r15; r15 = ((Sprite(k).yspeed() & 0x80) != 0) ? 3 : 2;
  sprites.map16_tile_being_touched_vertically_hi() = HandleNormalSpriteLevelColl_019441(k, r15, &pt);
  sprites.map16_tile_touched_vert_lo() = level.currently_processed_map16_tile_lo();
  if (sprites.map16_tile_being_touched_vertically_hi()) {
    uint8 v2; v2 = level.currently_processed_map16_tile_lo();
    if (r15 == 2) {
      if (level.currently_processed_map16_tile_lo() >= 0x59 && level.currently_processed_map16_tile_lo() < 0x5C &&
          (misc.level_tileset_setting() == 14 || misc.level_tileset_setting() == 3) &&
          (Sprite(k).spriteid() == 53 || (v2 = Sprite(k).property_bits167a() & 2) == 0)) {
        Sprite(k).current_status() = 5;
        Sprite(k).decrementing_table1558() = 64;
      } else {
        HandleNormalSpriteLevelColl_01933B(k, v2, pt.x, pt.y, r15);
      }
    } else if (level.currently_processed_map16_tile_lo() >= 0x11 &&
               (level.currently_processed_map16_tile_lo() < 0x6E ||
                level.currently_processed_map16_tile_lo() >= level.lowest_number_solid_map16_tile_for_sprites() &&
                    level.currently_processed_map16_tile_lo() < level.highest_number_solid_map16_tile_for_sprites())) {
      HandleNormalSpriteLevelColl_019425(k, pt.x, pt.y, r15);
      level.copy_of_currently_processed_map16_tile_lo1() = level.currently_processed_map16_tile_lo();
      if (misc.scratch7e185e())
        Sprite(k).table1588() |= 0x20;
    }
  }
}

uint8 GetCurrentSlope(int i) {
  return (kSlopeDataTables_ShapeOfSlope + extra_state.R5_slopeptr_ref().addr - 0xE632)[i];
}

void HandleNormalSpriteLevelColl_01933B(uint8 k, uint8 a, uint8 r10, uint8 r12, uint8 r15) {  // 01933b
  if (a < 0x11) {
    if ((r12 & 0xF) >= 5)
      return;
  } else if (a >= 0x6E) {
    if (a >= 0xD8)
      goto LABEL_18;
    uint8 r8_slope_type;
    uint8 v2; v2 = CheckWhatSlopeSpriteIsOn(a, r10, r12, &r8_slope_type);
    uint8 v3; v3 = GetCurrentSlope(v2);
    if (v3 == 16)
      return;
    if (v3 >= 0x10) {
LABEL_18:
      if ((r12 & 0xF) < 5) {
        uint8 v6; v6 = Sprite(k).current_status();
        if (v6 != 2 && v6 != 5 && v6 != 11) {
          AddSprYPos(k, -1);
          HandleNormalSpriteLevelColl_0192C9(k);
        }
      }
      return;
    }
    uint8 v4; v4 = r12 & 0xf;
    if (v4 < 0xC && v4 < v3)
      return;
    sprites.distance_to_snap_down_to_nearest_tile() = v3;
    uint8 v5; v5 = kSlopeDataTables_SlopeType[r8_slope_type];
    Sprite(k).slope_surface_its_on() = v5;
    if (v5 == 4 || v5 == 0xFC) {
      if (((Sprite(k).xspeed() ^ v5) & 0x80) != 0 && Sprite(k).xspeed())
        ChangeNormalSpriteDirection(k);
      HandleNormalSpriteLevelColl_03C1CA(k);
    }
  }
  if ((Sprite(k).property_bits1686() & 4) != 0) {
LABEL_35:
    Sprite(k).table1588() |= kHandleNormalSpriteLevelColl_DATA_019134[r15];
    if (misc.scratch7e185e())
      Sprite(k).table1588() |= 0x80;
    return;
  }
  uint8 v8; v8 = Sprite(k).current_status();
  if (v8 != 2 && v8 != 5 && v8 != 11) {
    uint8 v9; v9 = level.currently_processed_map16_tile_lo();
    if ((v9 == 12 || v9 == 13) &&
        (counters.global_frames() & 3) == 0 && !CheckNormalSpriteLevelColl_Wall(k) &&
        (misc.level_tileset_setting() == 2 || misc.level_tileset_setting() == 8)) {
      AddSprXPos(k, PAIR16(kHandleNormalSpriteLevelColl_DATA_0192C7[v9 - 12], kHandleNormalSpriteLevelColl_DATA_0192C5[v9 - 12]));
    }
    if (!Sprite(k).table15d0())
      Sprite(k).ypos_lo() = sprites.distance_to_snap_down_to_nearest_tile() + (Sprite(k).ypos_lo() & 0xF0);
    goto LABEL_35;
  }
}

void HandleNormalSpriteLevelColl_019425(uint8 k, uint16 xpos_r10w, uint16 ypos_r12w, uint8 r15) {  // 019425
  level.xpos() = xpos_r10w;
  level.ypos() = ypos_r12w;
  Sprite(k).table1588() |= kHandleNormalSpriteLevelColl_DATA_019134[r15];
}

uint8 HandleNormalSpriteLevelColl_019441(uint8 k, uint8 j, PointU16 *pt_out) {  // 019441
  return HandleNormalSpriteLevelColl_01944D(k, j + 4 * (Sprite(k).property_bits1656() & 0xF), pt_out);
}

uint8 HandleNormalSpriteLevelColl_01944D(uint8 k, uint8 j, PointU16 *pt_out) {  // 01944d
  if ((misc.level_layout_flags() & (uint8)(misc.scratch7e185e() + 1)) != 0) {
    uint16 ypos; ypos = GetSprYPos(k) + kHandleNormalSpriteLevelColl_SpriteObjClippingY[j];
    pt_out->y = ypos;
    uint8 r0; r0 = ypos & 0xF0;
    if ((ypos >> 8) < misc.screens_in_lvl()) {
      uint8 r13; r13 = (ypos >> 8);
      pt_out->x = GetSprXPos(k) + kHandleNormalSpriteLevelColl_SpriteObjClippingX[j];
      if ((pt_out->x >> 8) < 2) {
        r0 |= (uint8)pt_out->x >> 4;
        uint16 pp; pp = GetLevelLayoutPtr_Vertical(r13 + (misc.scratch7e185e() ? 14 : 0));
        return HandleNormalSpriteLevelColl_019523(pp + PAIR16(pt_out->x >> 8, r0));
      }
    }
LABEL_9:
    sprites.distance_to_snap_down_to_nearest_tile() = 0;
    if (HAS_LM_FEATURE(kLmFeature_EnemyCollTweak)) {
      level.currently_processed_map16_tile_lo() = lm.word_7E145E() & 4 ? 0x25 : 0;
    } else {
      level.currently_processed_map16_tile_lo() = 0;
    }
    return 0;
  }
  uint16 r12w = GetSprYPos(k) + kHandleNormalSpriteLevelColl_SpriteObjClippingY[j];
  pt_out->y = r12w;
  if (r12w >= (g_lunar_magic ? lm.level_height() : 0x1B0))
    goto LABEL_9;
  pt_out->x = GetSprXPos(k) + kHandleNormalSpriteLevelColl_SpriteObjClippingX[j];
  int xx; xx = pt_out->x >> 8;
  if ((int8)xx < 0 || (uint8)xx >= misc.screens_in_lvl())
    goto LABEL_9;
  uint8 r0; r0 = (r12w & 0xF0) | ((uint8)pt_out->x >> 4);
  uint16 v10; v10 = GetLevelLayoutPtr_Horizontal(xx + (misc.scratch7e185e() ? 16 : 0));
  return HandleNormalSpriteLevelColl_019523(PAIR16(r12w >> 8, r0) + v10);
}

uint8 HandleNormalSpriteLevelColl_019523(uint16 r5) {  // 019523
  level.currently_processed_map16_tile_lo() = g_ram[r5];
  return LmHook_ModifyMap16IDForSpecialBlocks(g_ram[r5 + 0x10000]);
}

void SprStatus09_Stunned(uint8 k) {  // 01953c
  if (Sprite(k).spriteid() == 44) {
    if (Sprite(k).table00c2())
      SprStatus09_Stunned_BulletBillEntry(k);
    else
      SprStatus09_Stunned_01956A(k);
  } else {
    SprStatus09_Stunned_019554(k, Sprite(k).spriteid());
  }
}

void SprStatus09_Stunned_BulletBillEntry(uint8 k) {  // 019546
  uint8 v1; v1 = sprites.tile_priority();
  sprites.tile_priority() = 16;
  GenericGFXRtDraw1Tile16x16(k);
  sprites.tile_priority() = v1;
}

void SprStatus09_Stunned_019554(uint8 k, uint8 a) {  // 019554
  if (a == 47 || a == 0x85) {
    SprStatus09_Stunned_SetNormalStatus2(k);
  } else if (a == 125) {
    Sprite(k).yspeed() = 0;
    SprStatus09_Stunned_SetNormalStatus2(k);
  } else {
    SprStatus09_Stunned_01956A(k);
  }
}

void SprStatus09_Stunned_SetNormalStatus2(uint8 k) {  // 019562
  Sprite(k).current_status() = 8;
  ProcessStunnedNormalSprite(k);
}

void SprStatus09_Stunned_01956A(uint8 k) {  // 01956a
  if (!game_flags.sprites_locked()) {
    SprStatus09_Stunned_019624(k);
    HandleNormalSpriteGravity(k);
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      MakeStunnedSpriteBounceOrSlowDownOnGround(k);
      uint8 v1; v1 = Sprite(k).spriteid();
      if (v1 == 22 || v1 == 21) {
        SprStatus09_Stunned_SetNormalStatus2(k);
        return;
      }
      if (v1 == 44) {
        Sprite(k).yspeed() = -16;
        PrepareToHatchNormalSpriteYoshiEgg_Entry2(k);
      }
    }
    if (CheckNormalSpriteLevelColl_Ceiling(k)) {
      Sprite(k).yspeed() = 16;
      if (!CheckNormalSpriteLevelColl_Wall(k)) {
        level.xpos() = GetSprXPos(k) + 8;
        level.ypos() = GetSprYPos(k) & ~0xf;
        LOBYTE(misc.current_layer_being_processed()) = Sprite(k).table1588() >> 5 & 1;
        CheckIfBlockWasHit(level.copy_of_currently_processed_map16_tile_lo1(), 0);
        sprites.decrementing_table1fe2()[k] = 8;
      }
    }
    if (CheckNormalSpriteLevelColl_Wall(k)) {
      if (Sprite(k).spriteid() >= 0xD)
        MakeNormalSpriteReboundOffWall(k);
      Sprite(k).xspeed() = (int8)Sprite(k).xspeed() >> 2;
    }
    CheckPlayerAndNormalSpriteCollisions(k);
  }
  ProcessStunnedNormalSprite(k);
  SubOffscreen_Bank01_Entry1(k);
}

void SprStatus09_Stunned_019624(uint8 k) {  // 019624
  if (Sprite(k).spriteid() == 13) {
    uint8 v1; v1 = Sprite(k).decrementing_table1540();
    if (v1 == 1) {
      AudioManager::PlaySfx3(9);
      Sprite(k).table1534() = 1;
      Sprite(k).decrementing_table1540() = 64;
      Sprite(k).current_status() = 8;
      Sprite(k).property_bits1686() &= ~8;
    } else if (v1 < 0x40) {
      Sprite(k).table15f6() ^= (2 * v1) & 0xE;
    }
  } else {
    Sprite(k).table00c2() = Sprite(k).decrementing_table1558() | Sprite(k).decrementing_table1540();
    if (Sprite(k).decrementing_table1558() != 1 || Sprite(Sprite(k).table1594()).table15d0()) {
      uint8 v3; v3 = Sprite(k).decrementing_table1540();
      if (!v3)
        return;
      if (v3 == 3 || v3 == 1) {
        uint8 v4; v4 = Sprite(k).spriteid();
        switch (v4) {
        case 0x11:
        case 0x2E: goto LABEL_25;
        case 0x2D: return;
        case 0xA2:
        case 0xF:
LABEL_25:
          Sprite(k).current_status() = 8;
          Sprite(k).table15f6() &= ~0x80;
          return;
        }
        if (v4 != 44) {
          if (v4 == 83) {
            SprStatus02_Dead_SetNorSprStatus04(k);
          } else {
            uint8 j = FindFreeNormalSpriteSlot_HighPriority();
            if ((j & 0x80) == 0) {
              Sprite(j).current_status() = 8;
              Sprite(j).spriteid() = kSprStatus09_Stunned_SpriteKoopasSpawn[Sprite(k).spriteid()];
              InitializeNormalSpriteRAMTables(j);
              SetSprXPos(j, GetSprXPos(k));
              SetSprYPos(j, GetSprYPos(k));
              Sprite(j).table157c() = 0;
              Sprite(j).decrementing_table1564() = 16;
              Sprite(j).table164a() = Sprite(k).table164a();
              uint8 v7; v7 = Sprite(k).decrementing_table1540();
              Sprite(k).decrementing_table1540() = 0;
              if (v7 == 1) {
                uint8 v9; v9 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
                uint8 v10; v10 = kSprStatus09_Stunned_DATA_0197AD[v9];
                uint8 r0; r0 = v9;
                Sprite(j).xspeed() = v10;
                uint8 v11; v11 = r0 ^ 1;
                Sprite(j).table157c() = r0 ^ 1;
                uint8 r1; r1 = v11;
                Sprite(j).decrementing_table154c() = 16;
                Sprite(j).table1528() = 16;
                if (Sprite(k).spriteid() == 7) {
                  uint8 v12; v12 = 8;
                  while (Sprite(v12).current_status()) {
                    if ((--v12 & 0x80) != 0) {
                      v12 = FindFreeNormalSpriteSlot_HighPriority();
                      if ((v12 & 0x80) != 0)
                        return;
                      break;
                    }
                  }
                  Sprite(v12).current_status() = 8;
                  Sprite(v12).spriteid() = 33;
                  SetSprXPos(v12, GetSprXPos(k));
                  SetSprYPos(v12, GetSprYPos(k));
                  InitializeNormalSpriteRAMTables(v12);
                  Sprite(v12).yspeed() = -48;
                  Sprite(v12).table157c() = r1;
                  Sprite(v12).decrementing_table154c() = 32;
                }
              } else {
                Sprite(j).yspeed() = -48;
                uint8 v8; v8 = CheckPlayerPositionRelativeToSprite_Bank01_X(k) ^ 1;
                Sprite(j).table157c() = v8;
                Sprite(j).xspeed() = kSprXXX_Generic_Spr0to13SpeedX[v8];
              }
            }
          }
        }
      } else if ((counters.global_frames() & 1) == 0) {
        ++Sprite(k).decrementing_table1540();
      }
    } else {
      InitializeNormalSpriteRAMTables_YXPPCCCTAndPropertyTables(k);
      SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
      Sprite(k).table15f6() &= ~0x80;
      uint8 v2; v2 = 8;
      if (Sprite(k).table160e() == 3) {
        ++Sprite(k).table187b();
        Sprite(k).property_bits166e() |= 0x30;
        v2 = 10;
      }
      Sprite(k).current_status() = v2;
    }
  }
}

void MakeStunnedSpriteBounceOrSlowDownOnGround(uint8 k) {  // 0197d5
  int8 v1; v1 = Sprite(k).xspeed();
  if (v1 < 0)
    v1 = -v1;
  uint8 v2; v2 = (uint8)v1 >> 1;
  if (Sprite(k).xspeed() & 0x80)
    v2 = -v2;
  Sprite(k).xspeed() = v2;
  uint8 v4; v4 = Sprite(k).yspeed();
  SetNormalSpriteYSpeedBasedOnSlope(k);
  uint8 v3; v3 = (v4 >> 2) + ((Sprite(k).spriteid() == 15) ? 19 : 0);
  if ((Sprite(k).table1588() & 0x80) == 0)
    Sprite(k).yspeed() = kMakeStunnedSpriteBounceOrSlowDownOnGround_DATA_0197AF[v3];
}

void StunnedShellDraw(uint8 k) {  // 019806
  if (Sprite(k).oamindex())
    StunnedShellGFXRt_01980F(k, 6);
  else
    StunnedShellGFXRt_01980F(k, 8);
}

void StunnedShellGFXRt_01980F(uint8 k, uint8 a) {  // 01980f
  Sprite(k).table1602() = a;
  uint8 v2; v2 = Sprite(k).oamindex();
  uint8 v16; v16 = v2;
  if (v2)
    v2 += 8;
  Sprite(k).oamindex() = v2;
  GenericGFXRtDraw1Tile16x16(k);
  Sprite(k).oamindex() = v16;
  if ((overworld.level_tile_settings()[73] & 0x80) == 0 && Sprite(k).table1602() == 6) {
    uint8 v3; v3 = Sprite(k).oamindex();
    uint8 v4; v4 = Sprite(k).decrementing_table1558();
    if (v4)
      goto LABEL_8;
    v4 = Sprite(k).decrementing_table1540();
    if (!v4)
      return;
    if (v4 < 0x30) {
LABEL_8:;
      OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v3);
      int xpos; xpos = oam[66].xpos + (v4 & 1);
      if (xpos < 256)
        oam[66].xpos = xpos;
    }
    if (Sprite(k).spriteid() != 17 && !CheckIfNormalSpriteOffScreen(k)) {
      uint8 r0; r0 = __CFSHL__(Sprite(k).table15f6(), 1) ? 0 : 8;
      OamEnt *v9 = get_OamEnt(oam_state.buf(), v3);
      uint8 v10; v10 = v9[66].xpos + 2;
      v9[64].xpos = v10;
      v9[65].xpos = v10 + 4;
      uint8 v11; v11 = r0 + v9[66].ypos;
      v9[64].ypos = v11;
      v9[65].ypos = v11;
      uint8 v17; v17 = v3;
      uint8 v12; v12 = ((counters.local_frames() & 0xF8) == 0) ? 77 : 100;
      OamEnt *v13; v13 = get_OamEnt(oam_state.buf(), v17);
      v13[64].charnum = v12;
      v13[65].charnum = v12;
      uint8 v14; v14 = sprites.tile_priority();
      v13[64].flags = sprites.tile_priority();
      v13[65].flags = v14;
      uint8 v15; v15 = v17 >> 2;
      sprites.oamtile_size_buffer()[v15 + 64] = 0;
      sprites.oamtile_size_buffer()[v15 + 65] = 0;
    }
  }
}

void SprStatus0A_Kicked_0198A9(uint8 k) {  // 0198a9
  if (game_flags.sprites_locked()) {
    KickedShellDraw(k);
  } else {
    HandleNormalSpriteGravity(k);
    if ((Sprite(k).table151c() & 0x1F) == 0)
      SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
    uint8 v1; v1 = Sprite(k).xspeed();
    if (Sprite(k).table157c()) {
      if (!sign8(v1 + 32))
        Sprite(k).xspeed() -= 2;
    } else if (sign8(v1 - 32)) {
      Sprite(k).xspeed() += 2;
    }
    uint8 v2; v2 = CheckNormalSpriteLevelColl_Wall(k);
    if (v2) {
      uint8 v3; v3 = v2;
      MakeNormalSpriteReboundOffWall(k);
      Sprite(k).xspeed() = kSprStatus0A_Kicked_XSpeed[(v3 & 3) - 1];
    }
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      SetNormalSpriteYSpeedBasedOnSlope(k);
      Sprite(k).yspeed() = 16;
    }
    if (CheckNormalSpriteLevelColl_Ceiling(k))
      Sprite(k).yspeed() = 0;
    if ((counters.global_frames() & 1) == 0)
      Sprite(k).table15f6() = (Sprite(k).table15f6() + 2) & 0xCF;
    SprStatus0A_Kicked_01998C(k);
  }
}

void SprStatus0A_Kicked(uint8 k) {  // 019913
  if (Sprite(k).table187b()) {
    SprStatus0A_Kicked_0198A9(k);
    return;
  }
  if ((Sprite(k).property_bits167a() & 0x10) != 0) {
    CheckPlayerToNormalSpriteColl_01AA0B(k);
    ProcessStunnedNormalSprite(k);
    return;
  }
  if (!Sprite(k).table1528() && (uint8)(Sprite(k).xspeed() + 32) < 0x40)
    CheckPlayerToNormalSpriteColl_01AA0B(k);
  Sprite(k).table1528() = 0;
  if (Sprite(k).decrementing_table163e() | game_flags.sprites_locked()) {
    SprStatus0A_Kicked_01998F(k);
    return;
  }
  SetFacingDirectionBasedOnSpeed(k);
  uint8 v1; v1 = Sprite(k).slope_surface_its_on();
  HandleNormalSpriteGravity(k);
  if (v1) {
    uint8 r0; r0 = v1;
    if (!Sprite(k).table164a() && v1 != Sprite(k).slope_surface_its_on() && ((Sprite(k).xspeed() ^ v1) & 0x80) == 0) {
      Sprite(k).yspeed() = -8;
LABEL_17:
      if (sprites.map16_tile_touched_horiz_lo() == 0xB5 || sprites.map16_tile_touched_horiz_lo() == 0xB4) {
        Sprite(k).yspeed() = -72;
      }
      goto LABEL_20;
    }
  }
  if (CheckNormalSpriteLevelColl_Floor(k)) {
    SetNormalSpriteYSpeedBasedOnSlope(k);
    Sprite(k).yspeed() = 16;
    goto LABEL_17;
  }
LABEL_20:
  if (CheckNormalSpriteLevelColl_Wall(k))
    MakeNormalSpriteReboundOffWall(k);
  SprStatus0A_Kicked_01998C(k);
}

void SprStatus0A_Kicked_01998C(uint8 k) {  // 01998c
  CheckPlayerAndNormalSpriteCollisions(k);
  SprStatus0A_Kicked_01998F(k);
}

void SprStatus0A_Kicked_01998F(uint8 k) {  // 01998f
  SubOffscreen_Bank01_Entry1(k);
  if (Sprite(k).spriteid() == 83)
    ProcessStunnedNormalSprite_StunnedThrowBlock(k);
  else
    KickedShellDraw(k);
}

void MakeNormalSpriteReboundOffWall(uint8 k) {  // 01999e
  AudioManager::PlaySfx1(1);
  ChangeNormalSpriteDirection_FlipXSpeedAndDirection(k);
  if (!Sprite(k).xoffscreen_flag() && (uint8)(Sprite(k).xpos_lo() - mirror.current_layer1_xpos() + 20) >= 0x1C) {
    LOBYTE(misc.current_layer_being_processed()) = (Sprite(k).table1588() >> 6) & 1;
    CheckIfBlockWasHit(level.copy_of_currently_processed_map16_tile_lo2(), 0);
    sprites.decrementing_table1fe2()[k] = 5;
  }
  if (Sprite(k).spriteid() == 83)
    BreakThrowBlock(k);
}

void BreakThrowBlock(uint8 k) {  // 0199dc
  Sprite(k).current_status() = 0;
  BreakThrowBlock_MontyMoleEntry(k, 0xFF);
}

void BreakThrowBlock_MontyMoleEntry(uint8 k, uint8 j) {  // 0199e1
  if (!CheckIfNormalSpriteOffScreen(k)) {
    level.xpos() = GetSprXPos(k);
    level.ypos() = GetSprYPos(k);
    SpawnBrickPieces(j);
  }
}

void SetNormalSpriteYSpeedBasedOnSlope(uint8 k) {  // 019a04
  uint8 v1;
  if ((Sprite(k).table1588() & 0x80) != 0 || (v1 = 0, Sprite(k).slope_surface_its_on()))
    v1 = 24;
  Sprite(k).yspeed() = v1;
}

void SetFacingDirectionBasedOnSpeed(uint8 k) {  // 019a15
  if (Sprite(k).xspeed())
    Sprite(k).table157c() = (int8)Sprite(k).xspeed() < 0;
}

void KickedShellDraw(uint8 k) {  // 019a2a
  Sprite(k).decrementing_table1558() = Sprite(k).table00c2();
  uint8 v2; v2 = (counters.local_frames() >> 2) & 3;
  StunnedShellGFXRt_01980F(k, kKickedShellGFXRt_ShellAniTiles[v2]);
  Sprite(k).decrementing_table1558() = 0;
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  oam[66].flags ^= kKickedShellGFXRt_Prop[v2];
}

void SprStatus04_SpinJumpKill(uint8 k) {  // 019a52
  if (Sprite(k).decrementing_table1540()) {
    GenericGFXRtDraw1Tile16x16(k);
    uint8 v1; v1 = kSprStatus04_SpinJumpKill_SmokeTiles[(Sprite(k).decrementing_table1540() >> 3) & 3];
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    oam[64].charnum = v1;
    oam[64].flags = v1;
    oam[64].flags = v1 & 0x30;
  } else {
    SubOffscreen_Bank01_EraseSprite(k);
  }
}

void SprStatus02_Dead_Status05Entry(uint8 k) {  // 019a7b
  if (Sprite(k).decrementing_table1558()) {
    Sprite(k).yspeed() = 4;
    Sprite(k).property_bits190f() *= 2;
    Sprite(k).property_bits190f() >>= 1;
    int8 v1; v1 = Sprite(k).xspeed();
    if (v1) {
      if (v1 >= 0) {
        --Sprite(k).xspeed();
        if (CheckNormalSpriteLevelColl_Wall(k))
          Sprite(k).xspeed() = 0;
      } else {
        ++Sprite(k).xspeed();
      }
    }
    Sprite(k).table1632() = 1;
    SprStatus02_Dead(k);
  } else {
    SubOffscreen_Bank01_EraseSprite(k);
  }
}

void SprStatus02_Dead(uint8 k) {  // 019aa2
  uint8 v1; v1 = Sprite(k).spriteid();
  if (v1 == 0x86) {
    SprStatus08(k);
  } else {
    if (v1 == 30)
      timers.despawn_lakitu_cloud() = -1;
    if (v1 == 83) {
      BreakThrowBlock(k);
    } else {
      if (v1 == 76)
        ShatterExplodingBlock(k);
      if ((Sprite(k).property_bits1656() & 0x80) != 0)
        SprStatus02_Dead_SetNorSprStatus04(k);
      else
        SprStatus02_Dead_019AD6(k);
    }
  }
}

void SprStatus02_Dead_SetNorSprStatus04(uint8 k) {  // 019acb
  Sprite(k).current_status() = 4;
  Sprite(k).decrementing_table1540() = 31;
}

void SprStatus02_Dead_019AD6(uint8 k) {  // 019ad6
  if (!game_flags.sprites_locked())
    HandleNormalSpriteGravity(k);
  SubOffscreen_Bank01_Entry1(k);
  //  if (g_debug_flag)
  //    printf("What is Y?!\n");
  uint8 v1; v1 = 0;
  SprStatus02_Dead_HandleGenericSpriteDeath(k, v1);
}

void SprStatus03_Smushed(uint8 k) {  // 019ae4
  if (!game_flags.sprites_locked()) {
    if (!Sprite(k).decrementing_table1540()) {
      Sprite(k).current_status() = 0;
      return;
    }
    HandleNormalSpriteGravity(k);
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      SetNormalSpriteYSpeedBasedOnSlope(k);
      Sprite(k).xspeed() = 0;
    }
  }
  if (Sprite(k).spriteid() == 111) {
    GenericGFXRtDraw1Tile16x16(k);
    get_OamEnt(oam_state.buf(), Sprite(k).oamindex())[64].charnum = -84;
  } else {
    GenericSmushedSpriteDraw(k);
  }
}

void SprStatus02_Dead_HandleGenericSpriteDeath(uint8 k, uint8 j) {  // 019b13
  if ((Sprite(k).property_bits167a() & 1) != 0) {
    SprStatus08(k);
    return;
  }
  Sprite(k).table1602() = 0;
  if ((Sprite(k).property_bits190f() & 0x20) != 0) {
    if ((Sprite(k).property_bits1662() & 0x40) == 0) {
      if (Sprite(k).spriteid() != 30) {
        if (Sprite(k).spriteid() != 75) {
          Sprite(k).table15f6() |= 0x80;
          goto LABEL_10;
        }
        Sprite(k).table1632() = 1;
      }
      Sprite(k).table1602() = 1;
LABEL_10:;
      uint8 v2; v2 = sprites.tile_priority();
      uint8 v5; v5 = sprites.tile_priority();
      if (Sprite(k).table1632())
        v2 = 16;
      sprites.tile_priority() = v2;
      GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
      sprites.tile_priority() = v5;
      return;
    }
    Sprite(k).table1602() = 6;
  }
  uint8 v3; v3 = 0;
  if (j != 28)
    v3 = 0x80;
  uint8 r0; r0 = v3;
  uint8 v4; v4 = sprites.tile_priority();
  uint8 v6; v6 = sprites.tile_priority();
  if (Sprite(k).table1632())
    v4 = 16;
  sprites.tile_priority() = v4;
  GenericGFXRtDraw1Tile16x16_Sub(k, r0);
  sprites.tile_priority() = v6;
}

void GenericGFXRtDraw4Tiles8x8Square(uint8 k, uint8 a) {  // 019cf3
  GenericGFXRtDraw4Tiles8x8Square_Entry1(k, a, 0);
}

void GenericGFXRtDraw4Tiles8x8Square_Entry1(uint8 k, uint8 a, uint8 j) {  // 019cf5
  GetDrawInfoRes drt;
  uint8 r5; r5 = a;
  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  drt.y += j;
  uint8 r2; r2 = kGenericSpriteOAMData_TilesOffset[Sprite(k).spriteid()] + __CFSHL__(2 * Sprite(k).table1602(), 1) + 4 * Sprite(k).table1602();
  uint8 r3; r3 = sprites.tile_priority() | Sprite(k).table15f6();
  uint8 v3; v3 = Sprite(k).oamindex();
  uint8 r4; r4 = 3;
  do {
    uint8 v4; v4 = r4;
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v3);
    oam[64].xpos = kGenericSpriteOAMData_XDisp[r4] + drt.x;
    oam[64].ypos = kGenericSpriteOAMData_YDisp[v4] + drt.y;
    oam[64].charnum = *((uint8 *)kGenericSpriteOAMData_Tiles + (uint8)(r4 + r2));
    oam[64].flags = r3 | kGenericSpriteOAMData_Prop[(uint8)(r4 + 4 * r5)];
    v3 += 4;
  } while ((--r4 & 0x80) == 0);
  FinishOAMWrite(k, 0, 3);
}

void GenericGFXRtDraw2Tiles16x16sStacked_Sub(uint8 k) {  // 019d67
  GetDrawInfoRes drt;

  if ((Sprite(k).table15f6() & 0x80) == 0) {
    if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
      return;
    uint8 r2; r2 = Sprite(k).table157c();
    uint8 v2; v2 = drt.idx;
    uint8 v3; v3 = Sprite(k).spriteid();
    if (v3 < 0xF)
      v2 += (v3 >= 0xF) + 4;
    uint8 v4; v4 = v2;
    uint8 v5; v5 = kGenericSpriteOAMData_TilesOffset[Sprite(k).spriteid()] + 2 * Sprite(k).table1602();
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v2);
    oam[64].charnum = *((uint8 *)kGenericSpriteOAMData_Tiles + v5);
    oam[65].charnum = *((uint8 *)kGenericSpriteOAMData_Tiles + v5 + 1);
    uint8 v7; v7 = sprites.current_slotid();
    oam[64].ypos = drt.y;
    oam[65].ypos = drt.y + 16;
    GenericGFXRtDraw2Tiles16x16sStacked_019DA9(v7, v4, drt.x);
  } else {
    GenericGFXRtDraw2Tiles16x16sStacked_UpsideDown(k);
  }
}

void GenericGFXRtDraw2Tiles16x16sStacked_019DA9(uint8 k, uint8 j, uint8 r0) {  // 019da9
  uint8 v2; v2 = r0;
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), j);
  oam[64].xpos = r0;
  oam[65].xpos = v2;
  uint8 v4; v4 = sprites.tile_priority() | Sprite(k).table15f6();
  if (!(Sprite(k).table157c() & 1))
    v4 |= 0x40;
  oam[64].flags = v4;
  oam[65].flags = v4;
  uint8 v5; v5 = j >> 2;
  uint8 v6; v6 = Sprite(k).xoffscreen_flag() | 2;
  sprites.oamtile_size_buffer()[v5 + 64] = v6;
  sprites.oamtile_size_buffer()[v5 + 65] = v6;
  GenericGFXRtMoveTileOffscreenVertically(k, v5);
}

void GenericGFXRtDraw2Tiles16x16sStacked_UpsideDown(uint8 k) {  // 019dd9
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r2; r2 = Sprite(k).table157c();
  uint8 v2; v2 = kGenericSpriteOAMData_TilesOffset[Sprite(k).spriteid()] + 2 * Sprite(k).table1602();
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), (uint8)(drt.idx + 8));
  oam[65].charnum = *((uint8 *)kGenericSpriteOAMData_Tiles + v2);
  oam[64].charnum = *((uint8 *)kGenericSpriteOAMData_Tiles + v2 + 1);
  uint8 v4; v4 = sprites.current_slotid();
  oam[64].ypos = drt.y;
  oam[65].ypos = drt.y + 16;
  GenericGFXRtDraw2Tiles16x16sStacked_019DA9(v4, drt.idx + 8, drt.x);
}

void DrawWingTiles_ParaKoopaEntry(uint8 k) {  // 019e28
  if (CheckNormalSpriteLevelColl_Floor(k))
    DrawWingTiles_019E35(k, 0);
  else
    DrawWingTiles_019E35(k, Sprite(k).table1602() & 1);
}

void DrawWingTiles_019E35(uint8 k, uint8 j) {  // 019e35
  uint8 r2; r2 = j;
  DrawWingTiles_019E37(k, r2);
}

void DrawWingTiles_019E37(uint8 k, uint8 r2) {  // 019e37
  if (!Sprite(k).yoffscreen_flag()) {
    uint16 xpos; xpos = GetSprXPos(k);
    uint8 r1; r1 = Sprite(k).ypos_lo();
    uint8 v1; v1 = Sprite(k).oamindex();
    uint8 v2; v2 = r2 + 2 * Sprite(k).table157c();
    uint16 t; t = xpos + PAIR16(kDrawWingTiles_XDispHi[v2], kDrawWingTiles_XDispLo[v2]);
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v1);
    uint16 t2 = t - mirror.current_layer1_xpos();
    oam[64].xpos = t2;
    if (t2 < 256) {
      oam[64].ypos = kDrawWingTiles_YDisp[v2] + r1 - mirror.current_layer1_ypos();
      oam[64].charnum = kDrawWingTiles_Tiles[v2];
      oam[64].flags = kDrawWingTiles_Prop[v2] | sprites.tile_priority();
      sprites.oamtile_size_buffer()[(v1 >> 2) + 64] = kDrawWingTiles_TileSize[v2];
    }
  }
}

void DrawWingTiles(uint8 k) {  // 019e95
  uint16 old_x; old_x = GetSprXPos(k);
  uint16 old_y; old_y = GetSprYPos(k);
  AddSprXYPos(k, -2, 2);
  uint8 v3; v3 = Sprite(k).oamindex();
  uint8 v2; v2 = Sprite(k).table157c();
  Sprite(k).oamindex() = v3 + 4;
  Sprite(k).table157c() = 0;
  uint8 r2; r2 = (Sprite(k).table1570() & 8) != 0;
  DrawWingTiles_019E35(k, r2);
  AddSprXPos(k, 4);
  Sprite(k).oamindex() += 4;
  Sprite(k).table157c() = 1;
  DrawWingTiles_019E37(k, r2);
  Sprite(k).table157c() = v2;
  Sprite(k).oamindex() = v3;
  SetSprXPos(k, old_x);
  SetSprYPos(k, old_y);
}

void GenericGFXRtDraw1Tile16x16_Sub(uint8 k, uint8 a) {  // 019f09
  GenericGFXRtDraw1Tile16x16_019F0F(k, a);
}

void GenericGFXRtDraw1Tile16x16(uint8 k) {  // 019f0d
  GenericGFXRtDraw1Tile16x16_019F0F(k, 0);
}

void GenericGFXRtDraw1Tile16x16_019F0F(uint8 k, uint8 r4) {  // 019f0f
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r2; r2 = Sprite(k).table157c();
  uint8 v1; v1 = Sprite(k).oamindex();
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v1);
  uint8 fixt = Sprite(k).spriteid();
  fixt = (fixt >= 84) ? 0 : fixt;
  oam[64].charnum =
      *((uint8 *)kGenericSpriteOAMData_Tiles + (uint8)(kGenericSpriteOAMData_TilesOffset[fixt] + Sprite(k).table1602()));
  uint8 v3; v3 = sprites.current_slotid();
  oam[64].xpos = drt.x;
  oam[64].ypos = drt.y;
  uint8 a = Sprite(v3).table15f6();
  if (!(Sprite(k).table157c() & 1))
    a ^= 0x40;
  oam[64].flags = sprites.tile_priority() | r4 | a;
  v1 >>= 2;
  sprites.oamtile_size_buffer()[v1 + 64] = Sprite(v3).xoffscreen_flag() | 2;
  GenericGFXRtMoveTileOffscreenVertically(v3, v1);
}

void SprStatus0B_Carried(uint8 k) {  // 019f71
  SprStatus0B_Carried_019F9B(k);
  if (player.turning_around_flag() || yoshi.in_pipe() || timers.display_player_face_screen_pose())
    Sprite(k).oamindex() = 0;
  uint8 v1; v1 = sprites.tile_priority();
  if (yoshi.in_pipe())
    sprites.tile_priority() = 16;
  ProcessStunnedNormalSprite(k);
  sprites.tile_priority() = v1;
}

void SprStatus0B_Carried_019F9B(uint8 k) {  // 019f9b
  if (Sprite(k).spriteid() == 125) {
    if ((counters.global_frames() & 3) == 0) {
      if (!--timers.player_has_pballoon()) {
LABEL_9:
        timers.inflate_from_pballoon() = 0;
        SubOffscreen_Bank01_EraseSprite(k);
        return;
      }
      if (timers.player_has_pballoon() < 0x30) {
        uint8 v1; v1 = 1;
        if ((timers.player_has_pballoon() & 4) != 0)
          v1 = 9;
        timers.inflate_from_pballoon() = v1;
      }
    }
    if (player.current_state())
      goto LABEL_9;
    HandleHeldPBalloonAndInLakituCloudMovement(k);
    SprStatus0B_Carried_01A0B1(k);
    get_OamEnt(oam_state.buf(), Sprite(k).oamindex())[64].ypos = -16;
    return;
  }
  HandleNormalSpriteLevelCollision(k);
  if (player.current_state() && !yoshi.in_pipe()) {
    Sprite(k).current_status() = 9;
    return;
  }
  if (Sprite(k).current_status() != 8) {
    if (game_flags.sprites_locked()) {
      SprStatus0B_Carried_01A0B1(k);
      return;
    }
    SprStatus09_Stunned_019624(k);
    CheckNormalSpriteToNormalSpriteCollision(k);
    if (yoshi.in_pipe() || (io.controller_hold1() & 0x40) != 0) {
      SprStatus0B_Carried_01A0B1(k);
      return;
    }
    Sprite(k).table1626() = 0;
    uint8 v2; v2 = 0;
    if (Sprite(k).spriteid() == 15 && !player.in_air_flag())
      v2 = -20;
    Sprite(k).yspeed() = v2;
    Sprite(k).current_status() = 9;
    if ((io.controller_hold1() & 8) != 0) {
      SpawnContactEffectFromSide(k);
      Sprite(k).yspeed() = -112;
      uint8 v5; v5 = player.xspeed();
      Sprite(k).xspeed() = player.xspeed();
      int8 v6; v6 = 0;
      if (__CFSHL__(v5, 1))
        v6 = 0x80;
      Sprite(k).xspeed() = (Sprite(k).xspeed() >> 1) + v6;
      goto LABEL_39;
    }
    if (Sprite(k).spriteid() >= 0x15) {
      if ((io.controller_hold1() & 3) == 0) {
LABEL_29:;
        SetSprXPos(k, player.current_xpos() + PAIR16(kSprStatus0B_Carried_PlacedSpriteInitialXPosHi[player.facing_direction()], kSprStatus0B_Carried_PlacedSpriteInitialXPosLo[player.facing_direction()]));
        Sprite(k).xspeed() = player.xspeed() + kSprStatus0B_Carried_PlacedSpriteInitiaXSpeed[CheckPlayerPositionRelativeToSprite_Bank01_X(k)];
        Sprite(k).yspeed() = 0;
LABEL_39:
        Sprite(k).decrementing_table154c() = 16;
        timers.display_player_kicking_pose() = 12;
        return;
      }
    } else if ((io.controller_hold1() & 4) != 0) {
      goto LABEL_29;
    }
    SpawnContactEffectFromSide(k);
    Sprite(k).table00c2() = Sprite(k).decrementing_table1540();
    Sprite(k).current_status() = 10;
    uint8 v7; v7 = player.facing_direction() + (player.riding_yoshi_flag() ? 2 : 0);
    Sprite(k).xspeed() = kSprStatus0B_Carried_ShellXSpeed[v7];
    if (((player.xspeed() ^ Sprite(k).xspeed()) & 0x80) == 0) {
      uint8 v9; v9 = __CFSHL__(player.xspeed(), 1) ? 0x80 : 0;
      Sprite(k).xspeed() = kSprStatus0B_Carried_ShellXSpeed[v7] + (player.xspeed() >> 1) + v9;
    }
    goto LABEL_39;
  }
}

void SprStatus0B_Carried_01A0B1(uint8 k) {  // 01a0b1
  int8 v1; v1 = player.facing_direction() == 0;
  if (timers.display_player_face_screen_pose()) {
    v1 += 2;
    if (timers.display_player_face_screen_pose() >= 5)
      ++v1;
  }
  if (yoshi.in_pipe() == 2 || player.climbing_flag() | player.turning_around_flag())
    v1 = 5;
  uint16 px = (misc.player_on_solid_sprite() == 3) ? player.xpos() : player.current_xpos();
  uint16 py = (misc.player_on_solid_sprite() == 3) ? player.ypos() : player.current_ypos();
  SetSprXPos(k, px + PAIR16(kSprStatus0B_Carried_CarriedSpriteXOffsetHi[v1], kSprStatus0B_Carried_CarriedSpriteXOffsetLo[v1]));
  uint8 v4; v4 = 13;
  if (player.ducking_flag() || !player.current_power_up() || timers.display_player_pick_up_pose())
    v4 = 15;
  SetSprYPos(k, py + v4);
  player.carrying_something_flag2() = 1;
  player.carrying_something_flag1() = 1;
}

void ProcessStunnedNormalSprite_StunnedGoomba(uint8 k) {  // 01a12f
  int8 v1; v1 = counters.local_frames() >> 2;
  uint8 v2; v2 = Sprite(k).decrementing_table1540();
  if (v2 >= 0x30)
    v1 = counters.local_frames() >> 3;
  Sprite(k).table1602() = v1 & 1;
  if (v2 == 8 && CheckNormalSpriteLevelColl_Floor(k))
    Sprite(k).yspeed() = -40;
  GenericGFXRtDraw1Tile16x16_Sub(k, 0x80);
}

void ProcessStunnedNormalSprite_StunnedMechaKoopa(uint8 k) {  // 01a152
  int8 v1; v1 = mirror.current_layer1_xpos();
  if (Sprite(k).decrementing_table1540() < 0x30)
    LOBYTE(mirror.current_layer1_xpos()) = mirror.current_layer1_xpos() ^ Sprite(k).decrementing_table1540() & 1;
  Spr0A2_MechaKoopa_Draw(k);
  LOBYTE(mirror.current_layer1_xpos()) = v1;
  ProcessStunnedNormalSprite_StunnedMechaKoopa_01A169(k);
}

void ProcessStunnedNormalSprite_StunnedMechaKoopa_01A169(uint8 k) {  // 01a169
  if (Sprite(k).current_status() == 11)
    Sprite(k).table157c() = player.facing_direction() ^ 1;
}

void ProcessStunnedNormalSprite_StunnedFish(uint8 k) {  // 01a178
  SetNormalSpriteAnimationFrame(k);
  Sprite(k).table15f6() |= 0x80;
  GenericGFXRtDraw1Tile16x16(k);
}

void ProcessStunnedNormalSprite(uint8 k) {  // 01a187
  if ((Sprite(k).property_bits167a() & 8) == 0) {
LABEL_20:
    StunnedShellDraw(k);
    return;
  }
  uint8 v1; v1 = Sprite(k).spriteid();
  switch (v1) {
  case 0xA2: ProcessStunnedNormalSprite_StunnedMechaKoopa(k); return;
  case 0x15:
  case 0x16: ProcessStunnedNormalSprite_StunnedFish(k); return;
  case 0xF: ProcessStunnedNormalSprite_StunnedGoomba(k); return;
  case 0x53: ProcessStunnedNormalSprite_StunnedThrowBlock(k); return;
  case 0x2C: GenericGFXRtDraw1Tile16x16(k); return;
  case 0x80:
    ProcessStunnedNormalSprite_StunnedMechaKoopa_01A169(k);
    GenericGFXRtDraw1Tile16x16(k);
    int8 v2; v2 = -20;
    goto LABEL_30;
  case 0x7D: return;
  case 0x3E:;
    uint8 v3; v3 = Sprite(k).decrementing_table163e();
    if (v3) {
      if (v3 == 1) {
        SprStatus02_Dead_SetNorSprStatus04(k);
      } else {
        GenericSmushedSpriteDraw(k);
        OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
        oam[64].flags &= ~1;
      }
      return;
    }
    Sprite(k).table157c() = 1;
    GenericGFXRtDraw1Tile16x16(k);
    v2 = 66;
LABEL_30:
    get_OamEnt(oam_state.buf(), Sprite(k).oamindex())[64].charnum = v2;
    return;
  case 0x2F: Spr02F_PortableSpringboard_01E6F0(k); return;
  case 0xD:
    GenericGFXRtDraw1Tile16x16(k);
    v2 = -54;
    goto LABEL_30;
  }
  if (v1 != 45) {
    if (v1 == 0x85) {
      GenericGFXRtDraw1Tile16x16(k);
      get_OamEnt(oam_state.buf(), Sprite(k).oamindex())[64].charnum = 71;
      return;
    }
    goto LABEL_20;
  }
  if (game_flags.sprites_locked()) {
LABEL_40:
    ProcessStunnedNormalSprite_StunnedBabyYoshi_01A34F(k);
    return;
  }
  CollInfo ci;
  SetHiLo(&ci.r8, &ci.r0, GetSprXPos(k) + 8);
  SetHiLo(&ci.r9, &ci.r1, GetSprYPos(k) + 8);

  CheckBerryTileCollisionWithYoshiTongue(&ci);
  CheckIfBabyYoshiCanEatNormalSprite2(k);
  uint8 v7; v7 = Sprite(k).decrementing_table163e();
  if (!v7) {
    Sprite(k).table160e() = -1;
    if (Sprite(k).current_status() == 9 && CheckNormalSpriteLevelColl_Floor(k))
      Sprite(k).yspeed() = -16;
    Sprite(k).table1602() = (counters.local_frames() & 0x18) == 0 ? 3 : 0;
    goto LABEL_40;
  }
  Sprite(k).oamindex() = 0;
  if (v7 == 32) {
    uint8 v9; v9 = Sprite(k).table160e();
    Sprite(v9).current_status() = 0;
    AudioManager::PlaySfx1(6);
    if (Sprite(v9).table160e())
      goto LABEL_49;
    uint8 v10; v10 = Sprite(v9).spriteid();
    if (v10 == 0x81)
      v10 = kSprXXX_PowerUps_ChangingItemSprite[(counters.local_frames() >> 4) & 3];
    if (v10 < 0x74 || v10 >= 0x78)
LABEL_49:
      ProcessStunnedNormalSprite_StunnedBabyYoshi_01A2F4(k);
    else
      ProcessStunnedNormalSprite_StunnedBabyYoshi_01A2B5(k);
  } else {
    ProcessStunnedNormalSprite_StunnedBabyYoshi_01A30A(k);
  }
}

void ProcessStunnedNormalSprite_StunnedThrowBlock(uint8 k) {  // 01a1d4
  if (Sprite(k).decrementing_table1540() >= 0x40 || !(Sprite(k).decrementing_table1540() & 1))
    Sprite(k).table15f6() = (Sprite(k).table15f6() + 2) & 0xF;
  GenericGFXRtDraw1Tile16x16(k);
}

void ProcessStunnedNormalSprite_StunnedBabyYoshi_01A2B5(uint8 k) {  // 01a2b5
  yoshi.swallow_timer() = 0;
  yoshi.yoshi_has_wings() = 0;
  Sprite(k).spriteid() = 53;
  Sprite(k).current_status() = 8;
  AudioManager::PlaySfx3(31);
  AddSprYPos(k, -16);
  uint8 v2; v2 = Sprite(k).table15f6();
  InitializeNormalSpriteRAMTables(k);
  Sprite(k).table15f6() = v2 & 0xFE;
  Sprite(k).table1602() = 12;
  --Sprite(k).table160e();
  extra_state.growing_yoshi_timer_ref() = 64;
}

void ProcessStunnedNormalSprite_StunnedBabyYoshi_01A2F4(uint8 k) {  // 01a2f4
  if (++Sprite(k).table1570() == 5)
    ProcessStunnedNormalSprite_StunnedBabyYoshi_01A2B5(k);
  else
    ProcessStunnedNormalSprite_StunnedBabyYoshi_01A300(k);
}

void ProcessStunnedNormalSprite_StunnedBabyYoshi_01A300(uint8 k) {  // 01a300
  GiveCoins_OneCoin();
  GivePoints(k, 1);
  ProcessStunnedNormalSprite_StunnedBabyYoshi_01A30A(k);
}

void ProcessStunnedNormalSprite_StunnedBabyYoshi_01A30A(uint8 k) {  // 01a30a
  Sprite(k).table1602() = kProcessStunnedNormalSprite_StunnedBabyYoshi_DATA_01A35A[Sprite(k).decrementing_table163e() >> 3];
  if (Sprite(k).decrementing_table163e() >= 0x20) {
    uint8 v1; v1 = (Sprite(k).decrementing_table163e() - 16) >> 2;
    if (Sprite(k).table157c())
      v1 = -v1;
    SetSprXYPos(Sprite(k).table160e(), GetSprXPos(k) + (int8)v1, GetSprYPos(k) - 2);
    ProcessStunnedNormalSprite_StunnedBabyYoshi_01A34F(k);
  } else {
    ProcessStunnedNormalSprite_StunnedBabyYoshi_01A34F(k);
  }
}

void ProcessStunnedNormalSprite_StunnedBabyYoshi_01A34F(uint8 k) {  // 01a34f
  ProcessStunnedNormalSprite_StunnedMechaKoopa_01A169(k);
  GenericGFXRtDraw1Tile16x16(k);
  SetBabyYoshiDynamicGraphicsPointer(k);
}

GetDrawInfoRes GetDrawInfo_Bank01_ReturnsTwice(uint8 k) {  // 01a365
  Sprite(k).yoffscreen_flag() = 0;
  Sprite(k).xoffscreen_flag() = (uint16)(GetSprXPos(k) - mirror.current_layer1_xpos()) >= 256;

  uint8 r0; r0 = Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
  uint8 r1; r1 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();

  uint16 tx; tx = GetSprXPos(k) + 0x40 - mirror.current_layer1_xpos();
  Sprite(k).table15c4() = (tx >= 0x180);
  if (tx >= 0x180) {
    return GetDrawInfoRes{ .idx = 0xff, .x = r0, .y = r1 };
  } else {
    uint8 v2; v2 = (Sprite(k).current_status() != 9 && (Sprite(k).property_bits190f() & 0x20) != 0) ? 1 : 0;
    do {
      uint16 ty = GetSprYPos(k) + kGetDrawInfo_DATA_01A361[v2] - mirror.current_layer1_ypos();
      if (ty >= 256)
        Sprite(k).yoffscreen_flag() |= kGetDrawInfo_DATA_01A363[v2];
    } while ((--v2 & 0x80) == 0);
    return GetDrawInfoRes{ .idx = Sprite(k).oamindex(), .x = r0, .y = r1 };
  }
}

void GenericGFXRtMoveTileOffscreenVertically(uint8 k, uint8 j) {  // 01a3df
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), (uint8)(4 * j));
  uint8 v2; v2 = Sprite(k).yoffscreen_flag();
  if (v2 & 1) {
    sprites.oamtile_size_buffer()[j + 64] = 1;
    oam[64].xpos = 0x80;
  }
  if (v2 & 2) {
    sprites.oamtile_size_buffer()[j + 65] = 1;
    oam[65].xpos = 0x80;
  }
}

void CheckNormalSpriteToNormalSpriteCollision(uint8 j) {  // 01a40d
  if (j && ((counters.global_frames() ^ j) & 1)) {
    for (int k = static_cast<int>(j) - 1; k >= 0; --k) {
      if (Sprite(k).current_status() >= 8 &&
          Sprite(j).table1632() == (Sprite(k).table1632() | Sprite(k).table15d0() | Sprite(j).decrementing_table1564() | Sprite(k).decrementing_table1564() |
                                (Sprite(j).property_bits1686() | Sprite(k).property_bits1686()) & 8)) {
        sprites.second_tracked_sprite_index() = k;
        uint16 r0w = GetSprXPos(k);
        uint16 r2w = GetSprXPos(j);
        if ((uint16)(r0w - r2w + 16) < 0x20) {
          r0w = GetSprYPos(k) + kCheckNormalSpriteToNormalSpriteColl_DATA_01A40B[(Sprite(k).property_bits1662() & 0xF) != 0];
          r2w = GetSprYPos(j) + kCheckNormalSpriteToNormalSpriteColl_DATA_01A40B[(Sprite(j).property_bits1662() & 0xF) != 0];
          if ((uint16)(r0w - r2w + 12) < 0x18)
            CheckNormalSpriteToNormalSpriteColl_01A4BA(k, j);
        }
      }
    }
  }
}

void CheckNormalSpriteToNormalSpriteColl_01A4BA(uint8 k, uint8 j) {  // 01a4ba
  uint8 v2; v2 = Sprite(j).current_status();
  if (v2 == 8) {
    uint8 v3; v3 = Sprite(k).current_status();
    if (v3 == 8)
      goto LABEL_41;
    if (v3 != 9) {
      if (v3 != 10) {
        if (v3 != 11)
          return;
        goto LABEL_39;
      }
      goto LABEL_50;
    }
    goto LABEL_35;
  }
  if (v2 != 9) {
    if (v2 != 10) {
      if (v2 != 11)
        return;
      uint8 v6; v6 = Sprite(k).current_status();
      if (v6 != 8 && v6 != 9 && v6 != 10 && v6 != 11)
        return;
LABEL_39:
      sub_1A685(k, j);
      return;
    }
    goto LABEL_19;
  }
  if ((Sprite(j).table1588() & 4) != 0) {
    uint8 v4; v4 = Sprite(k).current_status();
    if (v4 != 8) {
      if (v4 != 9) {
        if (v4 != 10) {
          if (v4 != 11)
            return;
          goto LABEL_39;
        }
        goto LABEL_50;
      }
LABEL_36:
      if (Sprite(k).current_status() == 9 && !CheckNormalSpriteLevelColl_Floor(k)) {
        if (Sprite(k).spriteid() == 15)
          goto LABEL_39;
LABEL_50:
        if ((uint8)(Sprite(j).spriteid() + 125) < 2) {
          ChangeNormalSpriteDirection(k);
          Sprite(k).yspeed() = 0;
          CheckNormalSpriteToNormalSpriteColl_01A5D3(j);
        } else {
          sub_1A5DA();
        }
        return;
      }
LABEL_41:;
      uint8 r0; r0 = GetSprXPos(k) >= GetSprXPos(j);
      if ((Sprite(j).property_bits1686() & 0x10) == 0) {
        uint8 v7; v7 = sprites.current_slotid();
        uint8 ka = Sprite(v7).table157c();
        Sprite(v7).table157c() = r0;
        if (ka != Sprite(v7).table157c() && !Sprite(v7).decrementing_table15ac())
          Sprite(v7).decrementing_table15ac() = 8;
      }
      if ((Sprite(k).property_bits1686() & 0x10) == 0) {
        uint8 kb = Sprite(k).table157c();
        Sprite(k).table157c() = r0 ^ 1;
        if (kb != Sprite(k).table157c() && !Sprite(k).decrementing_table15ac())
          Sprite(k).decrementing_table15ac() = 8;
      }
      return;
    }
LABEL_35:
    CheckNormalSpriteToNormalSpriteColl_01A6D9(k, j);
    CheckNormalSpriteToNormalSpriteColl_01A6D9(j, k);
    if (Sprite(j).decrementing_table1558() | Sprite(k).decrementing_table1558())
      return;
    goto LABEL_36;
  }
  if (Sprite(j).spriteid() == 15)
    goto LABEL_39;
LABEL_19:;
  uint8 v5; v5 = Sprite(k).current_status();
  switch (v5) {
  case 8: sub_1A625(k, j); return;
  case 9: sub_1A642(k, j); return;
  case 0xA:
  case 0xB: goto LABEL_39;
  }
}

void CheckNormalSpriteToNormalSpriteColl_01A5D3(uint8 j) {  // 01a5d3
  SolidSpriteBlock_Entry2(j);
}

void sub_1A5DA() {  // 01a5da
  if (CheckNormalSpriteToNormalSpriteColl_01A77C_ReturnsTwice(sprites.current_slotid(), sprites.second_tracked_sprite_index()))
    return;
  uint8 v1; v1 = sprites.current_slotid();
  uint8 v0; v0 = sprites.second_tracked_sprite_index();
  Sprite(v1).current_status() = 2;
  SpawnContactEffectFromSide_NoKickSound(v1);
  Sprite(v1).xspeed() = Sprite(v0).xspeed() & 0x80 ? -16 : 16;
  Sprite(v1).yspeed() = -48;
  uint8 j = v1;
  uint8 v3; v3 = ++Sprite(v0).table1626();
  if (v3 < 8)
    AudioManager::PlaySfx1(kStompSoundTable_Bank01[v3 - 1]);
  uint8 v4; v4 = v3;
  if (v3 >= 8)
    v4 = 8;
  GivePoints_Entry2(j, v4);
}

void sub_1A625(uint8 k, uint8 j) {  // 01a625
  if ((uint8)(Sprite(k).spriteid() + 125) >= 2) {
    if (CheckNormalSpriteToNormalSpriteColl_01A77C_ReturnsTwice(k, j))
      return;
    k = sprites.second_tracked_sprite_index();
    j = sprites.current_slotid();
    sub_1A64A(k, j);
  } else {
    ChangeNormalSpriteDirection(j);
    Sprite(j).yspeed() = 0;
    SolidSpriteBlock_Entry2(k);
  }
}

void sub_1A642(uint8 k, uint8 j) {  // 01a642
  if (CheckNormalSpriteLevelColl_Floor(k))
    sub_1A64A(k, j);
  else
    sub_1A685(k, j);
}

void sub_1A64A(uint8 k, uint8 j) {  // 01a64a
  uint8 v2; v2 = ++Sprite(j).table1626();
  if (v2 < 8)
    AudioManager::PlaySfx1(kStompSoundTable_Bank01[v2 - 1]);
  uint8 v3; v3 = v2;
  if (v2 >= 8)
    v3 = 8;
  GivePoints(k, v3);
  Sprite(k).current_status() = 2;
  SpawnContactEffectFromSide_NoKickSound(k);
  uint8 v4; v4 = 16;
  if (Sprite(j).xspeed() & 0x80)
    v4 = -16;
  Sprite(k).xspeed() = v4;
  Sprite(k).yspeed() = -48;
}

void sub_1A685(uint8 k, uint8 j) {  // 01a685
  if (Sprite(k).spriteid() == 0x83 || Sprite(k).spriteid() == 0x84) {
    SolidSpriteBlock_Entry2(k);
  } else {
    Sprite(k).current_status() = 2;
    Sprite(k).yspeed() = -48;
  }
  uint8 v2; v2 = Sprite(j).spriteid();
  if (v2 != 0x80) {
    if (v2 == 0x83 || v2 == 0x84) {
      CheckNormalSpriteToNormalSpriteColl_01A5D3(j);
    } else {
      Sprite(j).current_status() = 2;
      Sprite(j).yspeed() = -48;
    }
  }
  SpawnContactEffectFromSide(k);
  GivePoints(k, 4);
  Sprite(k).xspeed() = (Sprite(k).xspeed() & 0x80) ? 16 : -16;
  Sprite(j).xspeed() = -Sprite(k).xspeed();
}

void CheckNormalSpriteToNormalSpriteColl_01A6D9(uint8 k, uint8 j) {  // 01a6d9
  uint8 r0; r0 = j;
  if (CheckNormalSpriteLevelColl_Floor(k) && (Sprite(j).table1588() & 4) != 0 && (Sprite(k).property_bits1656() & 0x40) != 0 &&
      !(Sprite(k).decrementing_table1558() | Sprite(j).decrementing_table1558())) {
    uint16 r2; r2 = 0;
    int8 v2; v2 = Sprite(k).xpos_lo() - Sprite(j).xpos_lo();
    if (v2 >= 0)
      ++r2;
    if ((uint8)(v2 + 8) >= 0x10 && Sprite(k).table157c() == r2) {
      if (Sprite(k).spriteid() == 2) {
        Sprite(k).decrementing_table163e() = 32;
        Sprite(k).decrementing_table1558() = 32;
        Sprite(k).decrementing_table1564() = 35;
        Sprite(k).table160e() = j;
      } else {
        sub_1A72E(k, j);
      }
    }
  }
}

void CheckNormalSpriteToNormalSpriteColl_PlayKickSfx() {  // 01a728
  AudioManager::PlaySfx1(3);
}

void sub_1A72E(uint8 k, uint8 j) {  // 01a72e
  if (!Sprite(j).decrementing_table1540() && Sprite(j).spriteid() < 0xF && (Sprite(j).table1588() & 4) != 0) {
    int8 v2; v2 = Sprite(j).table15f6();
    if (v2 >= 0) {
      Sprite(k).yspeed() = -32;
      uint8 v3; v3 = 24;
      if (Sprite(k).table164a())
        v3 = 44;
      Sprite(k).decrementing_table1558() = v3;
      Sprite(j).table1594() = k;
      Sprite(k).table1594() = j;
    } else {
      Sprite(j).table15f6() = v2 & 0x7F;
      Sprite(j).yspeed() = -32;
      Sprite(j).decrementing_table1564() = 32;
      CheckNormalSpriteToNormalSpriteColl_01A755(k);
    }
  }
}

void CheckNormalSpriteToNormalSpriteColl_01A755(uint8 k) {  // 01a755
  Sprite(k).table00c2() = 32;
  Sprite(k).decrementing_table1558() = 32;
}

uint8 CheckNormalSpriteToNormalSpriteColl_01A77C_ReturnsTwice(uint8 k, uint8 j) {  // 01a77c
  if (Sprite(k).spriteid() == 2 && !Sprite(j).table187b()) {
    uint8 v2; v2 = Sprite(k).table157c();
    if (v2 != Sprite(j).table157c()) {
      if (!Sprite(k).table1534()) {
        Sprite(k).table1528() = 0;
        Sprite(k).decrementing_table163e() = 0;
        SetSprXPos(j, GetSprXPos(k) + PAIR16(kCheckNormalSpriteToNormalSpriteColl_DATA_01A77A[v2], kCheckNormalSpriteToNormalSpriteColl_DATA_01A778[v2]));
        Sprite(k).table160e() = j;
        Sprite(k).table1534() = 1;
      }
      return true;
    }
  }
  return false;
}

uint8 CheckPlayerToNormalSpriteCollision(uint8 k) {  // 01a7e4
  if ((Sprite(k).property_bits167a() & 0x20) != 0 || !(Sprite(k).xoffscreen_flag() | (counters.global_frames() ^ k) & 1))
    return CheckPlayerToNormalSpriteColl_ProcessInteract(k);
  else
    return 0;
}

uint8 CheckPlayerToNormalSpriteColl_ReturnNoContact() {  // 01a7f5
  return 0;
}

uint8 CheckPlayerToNormalSpriteColl_ProcessInteract(uint8 k) {  // 01a7f7
  if ((uint8)(player.current_xpos() - GetSprXPos(k) + 80) >= 0xA0)
    return 0;
  if ((uint8)(player.current_ypos() - GetSprYPos(k) + 96) >= 0xC0)
    return 0;
  else
    return CheckPlayerToNormalSpriteColl_01A80F(k);
}

uint8 CheckPlayerToNormalSpriteColl_01A80F(uint8 k) {  // 01a80f
  uint8 v8;
  CollInfo ci;

  if (player.current_state())
    return 0;
  int8 v2; v2 = 0;
  if ((misc.nmito_use_flag() & 0x40) == 0)
    v2 = Sprite(k).table1632() ^ player.current_layer_priority();
  if (v2)
    return 0;
  Hitbox::GetMarioClipping(&ci);
  Hitbox::GetSpriteClippingA(k, &ci);
  if (!Hitbox::CheckContactLegacy(&ci))
    return 0;
  if ((Sprite(k).property_bits167a() & 0x80) != 0)
    return 1;
  if (timers.star_power() && (Sprite(k).property_bits167a() & 2) == 0)
    return CheckPlayerToNormalSpriteColl_01A847(k);
  player.star_kill_count() = 0;
  if (Sprite(k).decrementing_table154c())
    return 0;
  Sprite(k).decrementing_table154c() = 8;
  if (Sprite(k).current_status() == 9) {
    CheckPlayerToNormalSpriteColl_01AA42(k);
    return 0;
  }
  uint8 v3; v3 = (ci.r5 >= 0x14);
  if ((int8)(ci.r11 - !v3 - (((uint8)(ci.r5 - 20) < (uint8)player.current_ypos()) + HIBYTE(player.current_ypos()))) < 0 ||
      (player.yspeed() & 0x80) != 0 && (Sprite(k).property_bits190f() & 0x10) == 0 && !counters.consecutive_enemies_stomped() ||
      CheckNormalSpriteLevelColl_Floor(k) && !player.in_air_flag()) {
LABEL_27:
    if (!player.sliding_on_ground() || (Sprite(k).property_bits190f() & 4) != 0) {
      v3 = 0;
      if (!timers.player_hurt()) {
        v3 = 0;
        if (!player.riding_yoshi_flag()) {
          if ((Sprite(k).property_bits1686() & 0x10) == 0)
            Sprite(k).table157c() = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
          uint8 v4; v4 = Sprite(k).spriteid();
          v3 = v4 >= 0x53;
          if (v4 != 83)
            DamagePlayer_Hurt();
        }
      }
      return v3;
    } else {
      CheckNormalSpriteToNormalSpriteColl_PlayKickSfx();
      return CheckPlayerToNormalSpriteColl_01A847(k);
    }
  }
  if ((Sprite(k).property_bits1656() & 0x10) == 0) {
    if (player.riding_yoshi_flag() | player.spin_jump_flag()) {
      CheckPlayerToNormalSpriteColl_01A8D8(k);
      return v3;
    }
    goto LABEL_27;
  }
  if (player.riding_yoshi_flag() | player.spin_jump_flag()) {
    SpawnContactEffectFromAbove(k);
    player.yspeed() = -8;
    if (player.riding_yoshi_flag())
      BoostMarioSpeed();
    SprStatus02_Dead_SetNorSprStatus04(k);
    SpawnSpinJumpStars(k);
    CheckPlayerToNormalSpriteColl_01AB46(k);
    AudioManager::PlaySfx1(8);
LABEL_62:;
    uint8 v10; v10 = Sprite(k).spriteid();
    if (v10 == 30)
      Sprite(sprites.lakitu_cloud_slot_index()).decrementing_table1540() = 31;
    return v10 >= 0x1E;
  }
  CheckPlayerToNormalSpriteColl_01A8D8(k);
  if (Sprite(k).table187b()) {
    uint8 v5; v5 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
    uint8 v6; v6 = 24;
    if (v5)
      v6 = -24;
    player.xspeed() = v6;
    return 1;
  } else {
    CheckPlayerToNormalSpriteColl_01AB46(k);
    uint8 v7; v7 = Sprite(k).spriteid();
    if ((Sprite(k).property_bits1686() & 0x40) == 0) {
      if ((uint8)(Sprite(k).spriteid() - 4) < 0xD && player.cape_flying_phase() || (Sprite(k).property_bits1656() & 0x20) != 0) {
        Sprite(k).current_status() = 3;
        Sprite(k).decrementing_table1540() = 32;
        Sprite(k).xspeed() = Sprite(k).yspeed() = 0;
        return 0;
      }
      if ((Sprite(k).property_bits1662() & 0x80) == 0) {
        uint8 v11; v11 = Sprite(k).current_status();
        Sprite(k).table1626() = 0;
        if (v11 == 8)
          CheckPlayerToNormalSpriteColl_SetStunnedTimer(k);
        else
          CheckPlayerToNormalSpriteColl_01AA0B(k);
//        printf("Unknown return value in carry!\n");
        return 0;
      }
      Sprite(k).current_status() = 2;
      Sprite(k).xspeed() = Sprite(k).yspeed() = 0;
      goto LABEL_62;
    }
    if (v7 < 0x72) {
      if (v7 == 110) {
        Sprite(k).table00c2() = 2;
        Sprite(k).decrementing_table1540() = -1;
        v8 = 111;
      } else if (v7 < 0x3F) {
        v8 = kGenericSpriteToSpawnTable[v7];
      } else {
        Sprite(k).decrementing_table1540() = 0x80;
        v8 = kGenericSpriteToSpawnTable[v7 - 46];
      }
    } else {
      CheckPlayerToNormalSpriteColl_SpawnFeatherFromSuperKoopa(k);
      v8 = 2;
    }
    Sprite(k).spriteid() = v8;
    uint8 r15; r15 = Sprite(k).table15f6() & 0xE;
    InitializeNormalSpriteRAMTables_YXPPCCCTAndPropertyTables(k);
    Sprite(k).table15f6() = r15 | Sprite(k).table15f6() & 0xF1;
    Sprite(k).yspeed() = 0;
    uint8 v9; v9 = Sprite(k).spriteid();
    if (v9 == 2)
      ++Sprite(k).table151c();
    return v9 >= 2;
  }
}

uint8 CheckPlayerToNormalSpriteColl_01A847(uint8 k) {  // 01a847
  SpawnContactEffectFromSide(k);
  uint8 v1; v1 = ++player.star_kill_count();
  if (player.star_kill_count() >= 8) {
    v1 = 8;
    player.star_kill_count() = 8;
  }
  GivePoints(k, v1);
  if (player.star_kill_count() < 8)
    AudioManager::PlaySfx1(kStompSoundTable_Bank01[player.star_kill_count() - 1]);
  Sprite(k).current_status() = 2;
  Sprite(k).yspeed() = -48;
  Sprite(k).xspeed() = kCheckPlayerToNormalSpriteColl_DATA_01A839[CheckPlayerPositionRelativeToSprite_Bank01_X(k)];
  return 0;
}

uint8 CheckPlayerToNormalSpriteColl_ReturnNoContact2() {  // 01a87c
  return 0;
}

void CheckPlayerToNormalSpriteColl_01A8D8(uint8 k) {  // 01a8d8
  AudioManager::PlaySfx1(2);
  BoostMarioSpeed();
  SpawnContactEffectFromAbove(k);
  EventSystem::EmitEnemyStomp(k, Sprite(k).spriteid());
}

void CheckPlayerToNormalSpriteColl_01AA0B(uint8 k) {  // 01aa0b
  if (Sprite(k).table00c2()) {
    CheckPlayerToNormalSpriteColl_SetStunnedTimer(k);
  } else {
    Sprite(k).decrementing_table1540() = 0;
    Sprite(k).current_status() = 9;
  }
}

void CheckPlayerToNormalSpriteColl_SetStunnedTimer(uint8 k) {  // 01aa14
  uint8 v2; v2 = Sprite(k).spriteid();
  uint8 v1; v1 = (v2 == 15 || v2 == 17 || v2 == 0xA2 || v2 == 13) ? -1 : 2;
  Sprite(k).decrementing_table1540() = v1;
  Sprite(k).current_status() = 9;
}

void BoostMarioSpeed() {  // 01aa33
  if (!player.climbing_flag()) {
    player.yspeed() = ((io.controller_hold1() & 0x80) != 0) ? -88 : -48;
  }
}

void CheckPlayerToNormalSpriteColl_01AA42(uint8 k) {  // 01aa42
  if (player.riding_yoshi_flag() | player.spin_jump_flag() && (player.yspeed() & 0x80) == 0 && (Sprite(k).property_bits1656() & 0x10) != 0) {
    SpawnContactEffectFromAbove(k);
    player.yspeed() = -8;
    if (player.riding_yoshi_flag())
      BoostMarioSpeed();
    SprStatus02_Dead_SetNorSprStatus04(k);
    SpawnSpinJumpStars(k);
    CheckPlayerToNormalSpriteColl_01AB46(k);
    AudioManager::PlaySfx1(8);
    if (Sprite(k).spriteid() == 30)
      Sprite(sprites.lakitu_cloud_slot_index()).decrementing_table1540() = 31;
  } else {
    if ((io.controller_hold1() & 0x40) != 0 && !(player.riding_yoshi_flag() | player.carrying_something_flag1())) {
      Sprite(k).current_status() = 11;
      ++player.carrying_something_flag1();
      timers.display_player_pick_up_pose() = 8;
      return;
    }
    uint8 v1; v1 = Sprite(k).spriteid();
    if (v1 != 0x80) {
      if (v1 != 62) {
        if (v1 != 13 && v1 != 45 && v1 != 0xA2) {
          if (v1 == 15)
            Sprite(k).yspeed() = -16;
          else
            CheckPlayerToNormalSpriteColl_01AB46(k);
        }
        CheckNormalSpriteToNormalSpriteColl_PlayKickSfx();
        Sprite(k).table00c2() = Sprite(k).decrementing_table1540();
        Sprite(k).current_status() = 10;
        Sprite(k).decrementing_table154c() = 16;
        Sprite(k).xspeed() = kSprStatus0B_Carried_ShellXSpeed[CheckPlayerPositionRelativeToSprite_Bank01_X(k)];
        return;
      }
      if (Sprite(k).decrementing_table163e())
        return;
    }
    Sprite(k).decrementing_table154c() = 0;
    if ((uint8)(Sprite(k).ypos_lo() - player.current_ypos() + 8) >= 0x20) {
      if ((int8)(Sprite(k).ypos_lo() - player.current_ypos() - 24) >= 0) {
        if ((player.yspeed() & 0x80) == 0) {
          player.yspeed() = 0;
          player.in_air_flag() = 0;
          ++misc.player_on_solid_sprite();
          uint8 r0; r0 = player.riding_yoshi_flag() ? 47 : 31;
          player.ypos() = GetSprYPos(k) - r0;
          if (Sprite(k).spriteid() == 62) {
            Sprite(k).property_bits167a() &= ~0x80;
            AudioManager::PlaySfx1(11);
            if ((misc.music_register_backup() & 0x80) == 0)
              AudioManager::PlayMusic(14);
            Sprite(k).decrementing_table163e() = 32;
            Sprite(k).table15f6() &= ~1;
            uint8 v4; v4 = Sprite(k).table151c();
            *(&timers.blue_pswitch() + v4) = -80;
            timers.shake_layer1() = 32;
            if (v4 == 1)
              CheckPlayerToNormalSpriteColl_TurnSpritesIntoSilverCoins();
          }
        }
      } else {
        player.yspeed() = 16;
      }
    } else {
      CheckPlayerToNormalSpriteColl_01AB31(k);
    }
  }
}

void CheckPlayerToNormalSpriteColl_01AB31(uint8 k) {  // 01ab31
  player.xspeed() = 0;
  player.xpos() += kCheckPlayerToNormalSpriteColl_DATA_01AB2D[CheckPlayerPositionRelativeToSprite_Bank01_X(k)];
}

void CheckPlayerToNormalSpriteColl_01AB46(uint8 k) {  // 01ab46
  int8 v1; v1 = Sprite(k).table1626() + counters.consecutive_enemies_stomped()++;
  uint8 v2; v2 = v1 + 1;
  if ((uint8)(v1 + 1) < 8)
    AudioManager::PlaySfx1(kStompSoundTable_Bank01[v2 - 1]);
  uint8 v3; v3 = v1 + 1;
  if (v2 >= 8)
    v3 = 8;
  GivePoints(k, v3);
}

void SpawnContactEffectFromSide(uint8 k) {  // 01ab6f
  CheckNormalSpriteToNormalSpriteColl_PlayKickSfx();
  SpawnContactEffectFromSide_NoKickSound(k);
}

void SpawnContactEffectFromSide_NoKickSound(uint8 k) {  // 01ab72
  if (!CheckIfNormalSpriteOffScreen(k)) {
    uint8 j = 3;
    while (SmokeSprite(j).spriteid()) {
      if ((--j & 0x80) != 0) {
        ++j;
        break;
      }
    }
    SmokeSprite(j).spriteid() = 2;
    SmokeSprite(j).xpos_lo() = Sprite(k).xpos_lo();
    SmokeSprite(j).ypos_lo() = Sprite(k).ypos_lo();
    SmokeSprite(j).timer() = 8;
  }
}

void SpawnContactEffectFromAbove(uint8 k) {  // 01ab99
  if (!CheckIfNormalSpriteOffScreen(k)) {
    uint8 j = 3;
    while (SmokeSprite(j).spriteid()) {
      if ((--j & 0x80) != 0) {
        ++j;
        break;
      }
    }
    SmokeSprite(j).spriteid() = 2;
    SmokeSprite(j).xpos_lo() = player.xpos();
    SmokeSprite(j).ypos_lo() = player.ypos() + (player.riding_yoshi_flag() ? 30 : 20);
    SmokeSprite(j).timer() = 8;
  }
}

void SubOffscreen_Bank01_Entry4(uint8 k) {  // 01ac21
  SubOffscreen_Bank01_01AC2D(k, 6);
}

void SubOffscreen_Bank01_Entry3(uint8 k) {  // 01ac27
  SubOffscreen_Bank01_01AC2D(k, 4);
}

void SubOffscreen_Bank01_Entry2(uint8 k) {  // 01ac2b
  SubOffscreen_Bank01_01AC2D(k, 2);
}

void SubOffscreen_Bank01_01AC2D(uint8 k, uint8 a) {  // 01ac2d
  SubOffscreen_Bank01_01AC33(k, a);
}

void SubOffscreen_Bank01_Entry1(uint8 k) {  // 01ac31
  SubOffscreen_Bank01_01AC33(k, 0);
}

void SubOffscreen_Bank01_01AC33(uint8 k, uint8 r3) {  // 01ac33
  if (EntityManager::IsSlotPersistent(k))
    return;
  if (CheckIfNormalSpriteOffScreen(k)) {
    if ((misc.level_layout_flags() & 1) != 0) {
      if ((Sprite(k).property_bits167a() & 4) == 0 && !(counters.global_frames() & 1)) {
        if (Sprite(k).xpos_hi() >= 2) {
          SubOffscreen_Bank01_EraseSprite(k);
        } else {
          uint8 v4; v4 = (counters.global_frames() & 2) != 0;
          if (!v4 || Sprite(k).spriteid() != 34 && Sprite(k).spriteid() != 36) {
            uint16 t = PAIR16(kSubOffscreen_Bank01_SpriteOffScreen1_Hi[v4], kSubOffscreen_Bank01_SpriteOffScreen1_Lo[v4]) + 
                mirror.current_layer1_ypos() - GetSprYPos(k);
            uint8 r0; r0 = (t >> 8) ^ (v4 ? 0x80 : 0);
            if ((r0 & 0x80) != 0)
              SubOffscreen_Bank01_EraseSprite(k);
          }
        }
      }
    } else {
      uint16 y; y = GetSprYPos(k);
      bool want_erase; want_erase = g_lunar_magic ? LmHook_WantEraseSprite(k, y) : !sign8(((y + 80) >> 8) - 2);
      if (want_erase) {
        SubOffscreen_Bank01_EraseSprite(k);
      } else if ((Sprite(k).property_bits167a() & 4) == 0) {
        uint8 v4; v4 = r3 | counters.global_frames() & 1;
        uint16 t = PAIR16(kSubOffscreen_Bank01_SpriteOffScreen2_Hi[v4], kSubOffscreen_Bank01_SpriteOffScreen2_Lo[v4]) +
            mirror.current_layer1_xpos() - GetSprXPos(k);
        uint8 r0; r0 = (t >> 8) ^ (v4 & 1 ? 0x80 : 0);
        if ((r0 & 0x80) != 0)
          SubOffscreen_Bank01_EraseSprite(k);
      }
    }
  }
}

void SubOffscreen_Bank01_EraseSprite(uint8 k) {  // 01ac80
  if (Sprite(k).spriteid() == 31) {
    sprites.sprite_to_respawn() = Sprite(k).spriteid();
    timers.respawn_sprite() = -1;
  }
  if (Sprite(k).current_status() >= 8) {
    uint8 v1; v1 = Sprite(k).load_status_table_index();
    if (v1 != 0xFF)
      sprites.load_status()[v1] = 0;
  }
  Sprite(k).current_status() = 0;
}

uint8 GetRand() {  // 01acf9
  GetRand_01AD07(1);
  return GetRand_01AD07(0);
}

uint8 GetRand_01AD07(uint8 j) {  // 01ad07
  misc.rngroutine_scratchram148b() += 4 * misc.rngroutine_scratchram148b() + 1;
  uint8 carry = misc.rngroutine_scratchram148c() >> 7;
  misc.rngroutine_scratchram148c() *= 2;
  misc.rngroutine_scratchram148c() ^= carry ^ (misc.rngroutine_scratchram148c() >> 5 & 1) ^ 1;
  uint8 rv = misc.rngroutine_scratchram148b() ^ misc.rngroutine_scratchram148c();
  *(&misc.random_byte1() + j) = rv;
  return rv;
}

uint8 CheckPlayerPositionRelativeToSprite_Bank01_X(uint8 k) {  // 01ad30
  int t; t = player.current_xpos() - GetSprXPos(k);
//  r15 = t;
  return sign16(t) != 0;
}

uint8 CheckPlayerPositionRelativeToSprite_Bank01_Y(uint8 k) {  // 01ad42
  int t; t = player.current_ypos() - GetSprYPos(k);
//  r14 = t;
  return sign16(t) != 0;
}

void Spr085_Unused(uint8 k) {  // 01ad59
  Sprite(k).table151c() = (Sprite(k).xpos_lo() >> 4) & 3;
  ++Sprite(k).table157c();
}

void Spr083_LeftFlyingBlock(uint8 k) {  // 01ad6e
  if (Sprite(k).decrementing_table163e()) {
    Sprite(k).oamindex() = 0;
    if (!player.riding_yoshi_flag())
      Sprite(k).oamindex() = 4;
  }
  GenericGFXRtDraw1Tile16x16(k);
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  --oam[64].ypos;
  Sprite(k).table1528() = 0;
  if (!Sprite(k).table00c2()) {
    DrawWingTiles(k);
    if (!game_flags.sprites_locked()) {
      if ((counters.global_frames() & 1) == 0) {
        uint8 v2; v2 = Sprite(k).table1594() & 1;
        Sprite(k).yspeed() += kSpr083_LeftFlyingBlock_Acceleration[v2];
        if (Sprite(k).yspeed() == kSpr083_LeftFlyingBlock_MaxYSpeed[v2])
          ++Sprite(k).table1594();
      }
      UpdateNormalSpritePosition_Y(k);
      if (Sprite(k).spriteid() == 0x83) {
        Sprite(k).xspeed() = -12;
      } else if (!Sprite(k).decrementing_table1540() && (counters.global_frames() & 3) == 0) {
        uint8 v4; v4 = Sprite(k).table1534() & 1;
        Sprite(k).xspeed() += kSpr083_LeftFlyingBlock_Acceleration[v4];
        if (Sprite(k).xspeed() == kSpr083_LeftFlyingBlock_MaxXSpeed[v4]) {
          ++Sprite(k).table1534();
          Sprite(k).decrementing_table1540() = 32;
        }
      }
      UpdateNormalSpritePosition_X(k);
      Sprite(k).table1528() = sprites.position_disp();
      ++Sprite(k).table1570();
    }
  }
  CheckNormalSpriteToNormalSpriteCollision(k);
  SolidSpriteBlock(k);
  SubOffscreen_Bank01_Entry1(k);
  uint8 v6; v6 = Sprite(k).decrementing_table1558();
  if (v6 == 8 && Sprite(k).table00c2() != 2) {
    uint8 v12; v12 = Sprite(k).decrementing_table1558();
    ++Sprite(k).table00c2();
    Sprite(k).decrementing_table163e() = 80;
    level.xpos() = GetSprXPos(k);
    level.ypos() = GetSprYPos(k);
    Sprite(k).load_status_table_index() = -1;
    uint8 v7; v7 = Sprite(k).table151c();
    if (!player.current_power_up())
      v7 += 4;
    uint8 r5; r5 = kSpr083_LeftFlyingBlock_DATA_01AE88[v7];
    SpawnBounceSprite_02887D(r5);
    uint8 v8; v8 = misc.scratch7e185e();
    int v9; v9 = misc.scratch7e185e();
    Sprite(misc.scratch7e185e()).table1528() = 1;
    if (Sprite(v9).spriteid() == 117)
      Sprite(v8).table00c2() = -1;
    v6 = v12;
  }
  uint8 r0; r0 = kSpr083_LeftFlyingBlock_DATA_01AE7F[v6 >> 1];
  OamEnt *v10 = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  v10[64].ypos -= r0;
  v10[64].charnum = Sprite(k).table00c2() ? 46 : 42;
}

void Spr060_FlatPalaceSwitch_Init(uint8 k) {  // 01ae90
  ;
}

void Spr060_FlatPalaceSwitch(uint8 k) {  // 01ae91
  Spr060_FlatPalaceSwitch_Sub(k);
}

void Spr026_Thwomp_Init(uint8 k) {  // 01ae96
  Sprite(k).table151c() = Sprite(k).ypos_lo();
  Sprite(k).xpos_lo() += 8;
}

void Spr026_Thwomp_Init_Return(uint8 k) {  // 01aea2
  ;
}

void Spr026_Thwomp(uint8 k) {  // 01aea3
  Spr026_Thwomp_Draw(k);
  if (Sprite(k).current_status() == 8 && !game_flags.sprites_locked()) {
    SubOffscreen_Bank01_Entry1(k);
    CheckPlayerToNormalSpriteCollision(k);
    switch (Sprite(k).table00c2()) {
    case 0x00: Spr026_Thwomp_Waiting(k); break;
    case 0x01: Spr026_Thwomp_Falling(k); break;
    case 0x02: Spr026_Thwomp_Rising(k); break;
    default: break;
    }
  }
}

void Spr026_Thwomp_Waiting(uint8 k) {  // 01aec3
  if (Sprite(k).yoffscreen_flag())
    goto LABEL_6;
  if (!Sprite(k).xoffscreen_flag()) {
    Sprite(k).table157c() = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
    int xx; xx = player.current_xpos() - GetSprXPos(k);
    Sprite(k).table1528() = 0;
    if ((uint8)(xx + 64) < 0x80)
      Sprite(k).table1528() = 1;
    if ((uint8)(xx + 36) < 0x50) {
LABEL_6:
      Sprite(k).table1528() = 2;
      ++Sprite(k).table00c2();
      Sprite(k).yspeed() = 0;
    }
  }
}

void Spr026_Thwomp_Falling(uint8 k) {  // 01aefa
  UpdateNormalSpritePosition_Y(k);
  if (Sprite(k).yspeed() < 0x3E)
    Sprite(k).yspeed() += (Sprite(k).yspeed() >= 0x3E) + 4;
  HandleNormalSpriteLevelCollision(k);
  if (CheckNormalSpriteLevelColl_Floor(k)) {
    SetNormalSpriteYSpeedBasedOnSlope(k);
    timers.shake_layer1() = 24;
    AudioManager::PlaySfx3(9);
    Sprite(k).decrementing_table1540() = 64;
    ++Sprite(k).table00c2();
  }
}

void Spr026_Thwomp_Rising(uint8 k) {  // 01af24
  if (!Sprite(k).decrementing_table1540()) {
    Sprite(k).table1528() = 0;
    if (Sprite(k).ypos_lo() == Sprite(k).table151c()) {
      Sprite(k).table00c2() = 0;
    } else {
      Sprite(k).yspeed() = -16;
      UpdateNormalSpritePosition_Y(k);
    }
  }
}

void Spr026_Thwomp_Draw(uint8 k) {  // 01af54
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r2; r2 = Sprite(k).table1528();
  uint8 v2; v2 = 3;
  if (r2)
    v2 = 4;
  do {
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSpr026_Thwomp_XDisp[v2] + drt.x;
    oam[64].ypos = kSpr026_Thwomp_YDisp[v2] + drt.y;
    oam[64].flags = sprites.tile_priority() | kSpr026_Thwomp_Prop[v2];
    uint8 v4; v4 = kSpr026_Thwomp_Tiles[v2];
    if (v2 == 4) {
      if (r2 == 2)
        v4 = -54;
      v2 = 4;
    }
    oam[64].charnum = v4;
    drt.idx += 4;
  } while ((--v2 & 0x80) == 0);
  NormalSpritePlatformGFXRt_01B37E(k, 4);
}

void Spr027_Thwimp(uint8 k) {  // 01af9f
  uint8 v2;
  if (Sprite(k).current_status() != 8 || game_flags.sprites_locked())
    goto LABEL_17;
  SubOffscreen_Bank01_Entry1(k);
  CheckPlayerToNormalSpriteCollision(k);
  UpdateNormalSpritePosition_X(k);
  UpdateNormalSpritePosition_Y(k);
  HandleNormalSpriteLevelCollision(k);
  int8 v1; v1 = Sprite(k).yspeed();
  if (v1 >= 0) {
    if ((uint8)v1 >= 0x40) {
      v2 = 64;
      goto LABEL_8;
    }
    v1 += ((uint8)v1 >= 0x40) + 5;
  }
  v2 = v1 + 3;
LABEL_8:
  Sprite(k).yspeed() = v2;
  if (CheckNormalSpriteLevelColl_Ceiling(k))
    Sprite(k).yspeed() = 16;
  if (CheckNormalSpriteLevelColl_Floor(k)) {
    SetNormalSpriteYSpeedBasedOnSlope(k);
    Sprite(k).xspeed() = Sprite(k).yspeed() = 0;
    uint8 v3; v3 = Sprite(k).decrementing_table1540();
    if (v3) {
      if (v3 == 1) {
        Sprite(k).yspeed() = -96;
        ++Sprite(k).table00c2();
        Sprite(k).xspeed() = (Sprite(k).table00c2() & 1) ? -16 : 16;
      }
    } else {
      AudioManager::PlaySfx1(1);
      Sprite(k).decrementing_table1540() = 64;
    }
  }
LABEL_17:
  GenericGFXRtDraw4Tiles8x8Square(k, 1);
}

void Spr016_VerticalCheepCheep_Init(uint8 k) {  // 01b00b
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
  ++Sprite(k).table151c();
}

void SprXXX_FixedMovementCheepCheep_Init_Return(uint8 k) {  // 01b011
  ;
}

void Spr017_GeneratorCheepCheep_Init(uint8 k) {  // 01b014
  Sprite(k).xspeed() = kSpr017_GeneratorCheepCheep_Init_InitXSpeed[CheckPlayerPositionRelativeToSprite_Bank01_X(k)];
}

void Spr016_VerticalCheepCheep(uint8 k) {  // 01b033
  if (Sprite(k).current_status() != 8 || game_flags.sprites_locked())
    goto LABEL_23;
  SetNormalSpriteAnimationFrame(k);
  if (Sprite(k).table164a()) {
    HandleNormalSpriteLevelCollision(k);
    SetFacingDirectionBasedOnSpeed(k);
    Sprite(k).table15f6() &= ~0x80;
    if ((kSprXXX_FixedMovementCheepCheep_DATA_01B031[Sprite(k).table151c()] & Sprite(k).table1588()) != 0 ||
        !Sprite(k).decrementing_table1540()) {
      Sprite(k).decrementing_table1540() = 0x80;
      ++Sprite(k).table00c2();
    }
    uint8 v1; v1 = Sprite(k).table00c2() & 1;
    if (Sprite(k).table151c())
      v1 += 2;
    Sprite(k).xspeed() = kSprXXX_FixedMovementCheepCheep_SwimmingXSpeed[v1];
    Sprite(k).yspeed() = kSprXXX_FixedMovementCheepCheep_SwimmingYSpeed[v1];
    if ((UpdateNormalSpritePosition_X(k) & 0xC) == 0)
      UpdateNormalSpritePosition_Y(k);
  } else {
    HandleNormalSpriteGravity(k);
    if (CheckNormalSpriteLevelColl_Wall(k))
      ChangeNormalSpriteDirection(k);
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      if (sprites.sprite_buoyancy_settings())
        SpawnWaterSplash_VerticalCheepCheepEntry(k);
      Sprite(k).xspeed() = kSprXXX_FixedMovementCheepCheep_FloppingXSpeed[(counters.global_frames() + GetRand()) & 7];
      GetRand();
      Sprite(k).yspeed() = kSprXXX_FixedMovementCheepCheep_FloppingYSpeed[misc.random_byte2() & 3];
      if ((misc.random_byte1() & 0x40) == 0)
        Sprite(k).table15f6() ^= 0x80;
      GetRand();
      if ((misc.random_byte1() & 0x80) == 0)
        SetFacingDirectionBasedOnSpeed(k);
    }
    Sprite(k).table1602() += 2;
  }
  CheckNormalSpriteToNormalSpriteCollision(k);
  if (!(CheckPlayerToNormalSpriteCollision(k) & 1))
    goto LABEL_23;
  if (Sprite(k).table164a() && !timers.star_power()) {
    if (!player.riding_yoshi_flag())
      DamagePlayer_Hurt();
LABEL_23:
    SprXXX_FixedMovementCheepCheep_01B10A(k);
    return;
  }
  KickHelplessSprite(k);
  SprXXX_FixedMovementCheepCheep_01B10A(k);
}

void SprXXX_FixedMovementCheepCheep_01B10A(uint8 k) {  // 01b10a
  uint8 r0; r0 = (Sprite(k).table1602() >> 1) ^ 1;
  Sprite(k).table15f6() = r0 | Sprite(k).table15f6() & 0xFE;
  GenericGFXRtDraw1Tile16x16(k);
  SubOffscreen_Bank01_Entry1(k);
  Sprite(k).table15f6() >>= 1;
  Sprite(k).table15f6() = 2 * Sprite(k).table15f6() + 1;
}

void KickHelplessSprite(uint8 k) {  // 01b12a
  timers.display_player_kicking_pose() = 16;
  AudioManager::PlaySfx1(3);
  uint8 v1; v1 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
  Sprite(k).xspeed() = kSprXXX_FixedMovementCheepCheep_KickedXSpeed[v1];
  Sprite(k).yspeed() = -32;
  Sprite(k).current_status() = 2;
  player.facing_direction() = v1;
  GivePoints(k, 1);
}

void SpawnSparklesSpriteEntry(uint8 k) {  // 01b14e
  SpawnSparkles_GoalSphereEntry(k, counters.global_frames() & 3);
}

void SpawnSparkles_GoalSphereEntry(uint8 k, uint8 a) {  // 01b152
  if (!(game_flags.sprites_locked() | (uint8)(Sprite(k).yoffscreen_flag() | a))) {
    int8 v3; v3 = (GetRand() & 0xF) - 4;
    uint16 x = GetSprXPos(k) + v3;
    uint8 r2; r2 = x;
    if ((uint16)(x - mirror.current_layer1_xpos()) < 256) {
      uint8 v5; v5 = (misc.random_byte2() & 0xF) - 2;  // not signed?
      uint16 r0w = GetSprYPos(k) + v5;
      SpawnSparkles(r0w, r2);
    }
  }
}

void Spr017_GeneratorCheepCheep(uint8 k) {  // 01b192
  Spr018_SurfaceJumpingCheepCheep_01B209(k);
  if (!game_flags.sprites_locked()) {
    SetNormalSpriteAnimationFrame(k);
    UpdateNormalSpritePosition_X(k);
    UpdateNormalSpritePosition_Y(k);
    HandleNormalSpriteLevelCollision(k);
    uint8 v1; v1 = Sprite(k).yspeed();
    if (sign8(v1 - 32))
      ++v1;
    Sprite(k).yspeed() = v1;
  }
}

void Spr018_SurfaceJumpingCheepCheep(uint8 k) {  // 01b1b4
  if (game_flags.sprites_locked()) {
    Spr018_SurfaceJumpingCheepCheep_01B209(k);
  } else {
    Sprite(k).table151c() = Sprite(k).table164a();
    HandleNormalSpriteGravity(k);
    if (Sprite(k).table164a()) {
      uint8 v1; v1 = Sprite(k).table00c2();
      if (v1 == 3) {
        Sprite(k).yspeed() -= ((counters.global_frames() & 3) == 0) ? 2 : 1;
      } else {
        ++Sprite(k).table00c2();
        Sprite(k).yspeed() = kSpr018_SurfaceJumpingCheepCheep_YSpeed[v1];
        Sprite(k).decrementing_table1540() = 16;
        Sprite(k).table164a() = 0;
      }
    } else {
      Sprite(k).table1570() += 2;
      if (Sprite(k).table151c()) {
        Sprite(k).decrementing_table1540() = 16;
        if (Sprite(k).table00c2() == 3) {
          Sprite(k).table00c2() = 0;
          Sprite(k).yspeed() = -48;
        }
      }
    }
    SetNormalSpriteAnimationFrame(k);
    Spr018_SurfaceJumpingCheepCheep_01B209(k);
  }
}

void Spr018_SurfaceJumpingCheepCheep_01B209(uint8 k) {  // 01b209
  CheckPlayerAndNormalSpriteCollisions(k);
  SetFacingDirectionBasedOnSpeed(k);
  SprXXX_FixedMovementCheepCheep_01B10A(k);
}

void SprXXX_BuoyantPlatformsAndMine_Init_SpikeBallEntry(uint8 k) {  // 01b216
  SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
  uint8 v1; v1 = Sprite(k).table157c();
  if ((Sprite(k).xpos_lo() & 0x10) != 0)
    v1 += 2;
  Sprite(k).xspeed() = kSprXXX_BuoyantPlatformsAndMine_Init_InitialXSpeed[v1];
  SprXXX_BuoyantPlatformsAndMine_Init_InitFloatingPlat(k);
}

void SprXXX_BuoyantPlatformsAndMine_Init_BuoyantCheckboardPlatformEntry(uint8 k) {  // 01b22b
  ++Sprite(k).table1602();
  SprXXX_BuoyantPlatformsAndMine_Init_FloatingOrangePlatformEntry(k);
}

void SprXXX_BuoyantPlatformsAndMine_Init_FloatingOrangePlatformEntry(uint8 k) {  // 01b22e
  if (sprites.sprite_buoyancy_settings())
    SprXXX_BuoyantPlatformsAndMine_Init_InitFloatingPlat(k);
  else
    ++Sprite(k).table00c2();
}

void SprXXX_BuoyantPlatformsAndMine_Init_InitFloatingPlat(uint8 k) {  // 01b236
  Sprite(k).table151c() = 3;
  do {
    HandleNormalSpriteLevelCollision(k);
    if (Sprite(k).table164a())
      break;
    if ((--Sprite(k).table151c() & 0x80) != 0) {
      SprXXX_BuoyantPlatformsAndMine_Init_01B262(k);
      return;
    }
    SetSprYPos(k, GetSprYPos(k) + 8);
  } while ((GetSprYPos(k) >> 8) < 2);
}

void SprXXX_BuoyantPlatformsAndMine_Init_Return(uint8 k) {  // 01b25d
  ;
}

void Spr057_VerticalCheckerboardPlatform_Init(uint8 k) {  // 01b25e
  ++Sprite(k).table1602();
}

void SprXXX_BuoyantPlatformsAndMine_Init_01B262(uint8 k) {  // 01b262
  Sprite(k).current_status() = 1;
}

void SprXXX_BuoyantPlatformsAndMine_Init_HorizontalTurnBlockBridgeEntry(uint8 k) {  // 01b267
  ;
}

void Spr058_VerticalRockPlatform(uint8 k) {  // 01b26c
  NormalSpritePlatformDraw(k);
  if (!game_flags.sprites_locked()) {
    if (!Sprite(k).decrementing_table1540() && (++Sprite(k).table00c2() & 3) == 0) {
      uint8 v1; v1 = Sprite(k).table151c() & 1;
      uint8 v2; v2 = kSpr055_HorizontalCheckerboardPlatform_DATA_01B268[v1] + Sprite(k).yspeed();
      Sprite(k).yspeed() = v2;
      Sprite(k).xspeed() = v2;
      if (v2 == kSpr055_HorizontalCheckerboardPlatform_DATA_01B26A[v1]) {
        ++Sprite(k).table151c();
        Sprite(k).decrementing_table1540() = (Sprite(k).spriteid() == 85) ? 8 : 24;
      }
    }
    if (Sprite(k).spriteid() >= 0x57) {
      UpdateNormalSpritePosition_Y(k);
      sprites.position_disp() = 0;
    } else {
      UpdateNormalSpritePosition_X(k);
    }
    Sprite(k).table1528() = sprites.position_disp();
    SolidSpriteBlock(k);
    SubOffscreen_Bank01_Entry2(k);
  }
}

void NormalSpritePlatformDraw(uint8 k) {  // 01b2d1
  GetDrawInfoRes drt;

  if (kNormalSpritePlatformGFXRt_DATA_01B2C3[(uint8)(Sprite(k).spriteid() - 85)]) {
    if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
      return;
    uint8 r0; r0 = Sprite(k).spriteid() == 94;
    uint8 v1; v1 = drt.idx;
    int8 v2; v2 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].ypos = v2;
    oam[66].ypos = v2;
    oam[68].ypos = v2;
    if (r0) {
      oam[70].ypos = v2;
      oam[72].ypos = v2;
    }
    int8 v4; v4 = v2 + 16;
    oam[65].ypos = v4;
    oam[67].ypos = v4;
    if (r0) {
      oam[69].ypos = v4;
      oam[71].ypos = v4;
    }
    uint8 v5; v5 = 8;
    if (!r0)
      v5 = 4;
    uint8 r1; r1 = v5;
    uint8 r2; r2 = v5 - 1;
    uint8 r3; r3 = Sprite(sprites.current_slotid()).table15f6();
    int8 v6; v6 = 0;
    if (Sprite(sprites.current_slotid()).spriteid() < 0x5B)
      v6 = 9;
    int8 v17; v17 = v6;
    int8 v7; v7 = Sprite(sprites.current_slotid()).xpos_lo() - mirror.current_layer1_xpos();
    uint8 v8; v8 = v17;
    do {
      OamEnt *v9 = get_OamEnt(oam_state.buf(), v1);
      v9[64].xpos = v7;
      int8 v18; v18 = v7 + 8;
      v9[64].charnum = kNormalSpritePlatformGFXRt_DiagPlatTiles[v8];
      int8 v10; v10 = r3 | sprites.tile_priority();
      if (r1 < r2)
        v10 |= 0x40;
      v9[64].flags = v10;
      v7 = v18;
      v1 += 4;
      ++v8;
    } while ((--r1 & 0x80) == 0);
    uint8 v11; v11 = sprites.current_slotid();
    uint8 v12; v12 = Sprite(sprites.current_slotid()).oamindex();
    if (!r0) {
      if (Sprite(sprites.current_slotid()).spriteid() >= 0x5B) {
        OamEnt *v14 = get_OamEnt(oam_state.buf(), v12);
        v14[68].charnum = -53;
        v14[67].charnum = -28;
      } else {
        OamEnt *v13; v13 = get_OamEnt(oam_state.buf(), v12);
        v13[68].charnum = -123;
        v13[67].charnum = -120;
      }
    }
    uint8 v15; v15 = 8;
    if (!r0)
      v15 = 4;
    NormalSpritePlatformGFXRt_01B37E(v11, v15);
  } else {
    NormalSpritePlatformGFXRt_DrawFlatPlatform(k);
  }
}

void NormalSpritePlatformGFXRt_DrawFlatPlatform(uint8 k) {  // 01b2df
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r1; r1 = Sprite(k).table1602();
  int8 v2; v2 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
  oam[64].ypos = v2;
  oam[65].ypos = v2;
  oam[66].ypos = v2;
  if (r1) {
    oam[67].ypos = v2;
    oam[68].ypos = v2;
  }
  int8 v4; v4 = Sprite(sprites.current_slotid()).xpos_lo() - mirror.current_layer1_xpos();
  oam[64].xpos = v4;
  v4 += 16;
  oam[65].xpos = v4;
  int8 v5; v5 = v4 + 16;
  oam[66].xpos = v5;
  if (r1) {
    int8 v6; v6 = v5 + 16;
    oam[67].xpos = v6;
    oam[68].xpos = v6 + 16;
  }
  uint8 v7; v7 = sprites.current_slotid();
  if (r1) {
    oam[64].charnum = -22;
    oam[65].charnum = -21;
    oam[66].charnum = -21;
    oam[67].charnum = -21;
    oam[68].charnum = -20;
  } else {
    oam[64].charnum = 96;
    oam[65].charnum = 97;
    oam[66].charnum = 97;
    oam[67].charnum = 97;
    oam[68].charnum = 98;
  }
  int8 v8; v8 = Sprite(v7).table15f6() | sprites.tile_priority();
  oam[64].flags = v8;
  oam[65].flags = v8;
  oam[66].flags = v8;
  oam[67].flags = v8;
  oam[68].flags = v8;
  if (!r1)
    oam[66].charnum = 98;
  if (r1)
    NormalSpritePlatformGFXRt_01B37E(v7, 4);
  else
    NormalSpritePlatformGFXRt_01B37E(v7, 2);
}

void NormalSpritePlatformGFXRt_01B37E(uint8 k, uint8 a) {  // 01b37e
  FinishOAMWrite(k, 2, a);
}

uint8 SolidSpriteBlock(uint8 k) {  // 01b457
  uint8 r = CheckPlayerToNormalSpriteColl_ProcessInteract(k);
  if (!r)
    return 0;
  
  uint8 r0; r0 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
  if (sign8(player.on_screen_pos_y() + 24 - r0)) {
    if ((player.yspeed() & 0x80) == 0 && (player.blocked_flags() & 8) == 0) {
      player.yspeed() = 16;
      misc.player_on_solid_sprite() = 1;
      uint8 r1; r1 = player.riding_yoshi_flag() ? 47 : 31;
      player.ypos() = GetSprYPos(k) - r1;
      if ((player.blocked_flags() & 3) == 0)
        player.xpos() += (int8)Sprite(k).table1528();
      return 1;
    }
    return 0;
  }
  if (Sprite(k).property_bits190f() & 1)
    return 0;
  uint8 v7; v7 = 0;
  if (player.ducking_flag() || !player.current_power_up())
    v7 = 8;
  if (player.riding_yoshi_flag())
    v7 += 8;
  if ((uint8)(player.on_screen_pos_y() + v7) < r0)
    return sub_1B505(k);
  if ((player.yspeed() & 0x80) == 0)
    return 0;
  player.yspeed() = 16;
  if (Sprite(k).spriteid() >= 0x83)
    return SolidSpriteBlock_Entry2(k);
  AudioManager::PlaySfx1(1);
  return 0;
}

uint8 SolidSpriteBlock_Entry2(uint8 k) {  // 01b4e2
  Sprite(k).decrementing_table1564() = 15;
  if (!Sprite(k).table00c2()) {
    ++Sprite(k).table00c2();
    Sprite(k).decrementing_table1558() = 16;
  }
  AudioManager::PlaySfx1(1);
  return 0;
}

uint8 sub_1B505(uint8 k) {  // 01b505
  uint8 v1; v1 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
  uint8 v2; v2 = Sprite(k).spriteid();
  if (v2 == 0xA9)
    goto LABEL_7;
  if (v2 == 0x9C || v2 == 0xBB || v2 == 96 || v2 == 73) {
    v1 += 2;
LABEL_7:
    v1 += 2;
  }
  player.xpos() = GetSprXPos(k) + PAIR16(kSolidSpriteBlock_DATA_01B4FF[v1], kSolidSpriteBlock_DATA_01B4F9[v1]);
  player.xspeed() = 0;
  return 0;
}

void SprXXX_BuoyantPlatformsAndMine_FloatingOrangePlatformEntry(uint8 k) {  // 01b536
  if (Sprite(k).table00c2()) {
    NormalSpritePlatformDraw(k);
    if (!game_flags.sprites_locked()) {
      UpdateNormalSpritePosition_X(k);
      Sprite(k).table1528() = sprites.position_disp();
      if (SolidSpriteBlock(k)) {
        game_flags.active_fast_background_scroll_generator() = 1;
        Sprite(k).xspeed() = 8;
      }
    }
  } else {
    SprXXX_BuoyantPlatformsAndMine_01B563(k);
  }
}

void SprXXX_BuoyantPlatformsAndMine_SpikeBallEntry(uint8 k) {  // 01b559
  if (Sprite(k).current_status() == 8)
    SprXXX_BuoyantPlatformsAndMine_01B563(k);
  else
    SprXXX_BuoyantPlatformsAndMine_SpikeBallDraw(k);
}

void SprXXX_BuoyantPlatformsAndMine_01B563(uint8 k) {  // 01b563
  if (!game_flags.sprites_locked()) {
    if ((Sprite(k).table1588() & 0xC) == 0)
      UpdateNormalSpritePosition_Y(k);
    sprites.position_disp() = 0;
    if (Sprite(k).spriteid() == 0xA4)
      UpdateNormalSpritePosition_X(k);
    if (sign8(Sprite(k).yspeed() - 64))
      ++Sprite(k).yspeed();
    if (Sprite(k).table164a()) {
      uint8 r0; r0 = (Sprite(k).spriteid() >= 0x5D) ? -4 : -8;
      uint8 v2; v2 = Sprite(k).yspeed();
      if ((v2 & 0x80) == 0 || v2 >= r0)
        Sprite(k).yspeed() = v2 - 2;
    }
    uint8 v10; v10 = player.yspeed();
    int8 v3;
    if (Sprite(k).spriteid() == 0xA4) {
      CheckPlayerToNormalSpriteCollision(k);
      v3 = 0;
    } else {
      v3 = SolidSpriteBlock(k);
    }
    uint8 r0; r0 = v10;
    misc.scratch7e185e() = 0;
    if (v3) {
      if (Sprite(k).spriteid() >= 0x5D) {
        r0 = player.current_power_up() ? 3 : 2;
        if (sign8(Sprite(k).yspeed() - r0))
          Sprite(k).yspeed() += 2;
      }
      ++misc.scratch7e185e();
      if (r0 >= 0x20)
        Sprite(k).yspeed() = r0 >> 2;
    }
    bool v5; v5 = misc.scratch7e185e() == Sprite(k).table151c();
    Sprite(k).table151c() = misc.scratch7e185e();
    if (!v5 && !misc.scratch7e185e() && (player.yspeed() & 0x80) != 0) {
      r0 = player.current_power_up() ? 8 : 6;
      if (sign8(Sprite(k).yspeed() - 32))
        Sprite(k).yspeed() += r0;
    }
    if ((counters.global_frames() & 1) == 0) {
      int8 v7; v7 = Sprite(k).yspeed();
      if (v7)
        Sprite(k).yspeed() = v7 + (v7 < 0 ? 2 : 0) - 1;
      uint8 v8; v8 = misc.scratch7e185e();
      if (misc.scratch7e185e()) {
        v8 = player.current_power_up() ? 5 : 2;
      }
      uint16 old_y; old_y = GetSprYPos(k);
      SetSprYPos(k, old_y - v8);
      HandleNormalSpriteLevelCollision(k);
      SetSprYPos(k, old_y);
    }
  }
  SubOffscreen_Bank01_Entry1(k);
  if (Sprite(k).spriteid() == 0xA4)
    SprXXX_BuoyantPlatformsAndMine_SpikeBallDraw(k);
  else
    NormalSpritePlatformDraw(k);
}

void SprXXX_BuoyantPlatformsAndMine_SpikeBallDraw(uint8 k) {  // 01b666
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  for (uint8 i = 3; (i & 0x80) == 0; --i) {
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSprXXX_BuoyantPlatformsAndMine_SpikeBallXDisp[i] + drt.x;
    oam[64].ypos = kSprXXX_BuoyantPlatformsAndMine_SpikeBallYDisp[i] + drt.y;
    oam[64].charnum = ((uint8)((counters.local_frames() >> 2) & 4) >> 1) - 86;
    oam[64].flags = kSprXXX_BuoyantPlatformsAndMine_SpikeBallProp[i];
    drt.idx += 4;
  }
  FinishOAMWrite(k, 2, 3);
}

void SprXXX_TurnBlockBridge_HorizontalAndVerticalTurnBlockBridgeEntry(uint8 k) {  // 01b6a5
  SubOffscreen_Bank01_Entry1(k);
  uint16 t; t = SprXXX_TurnBlockBridge_Draw(k);
  SprXXX_TurnBlockBridge_01B852(k, t);
  SprXXX_TurnBlockBridge_01B6B2(k);
}

void SprXXX_TurnBlockBridge_01B6B2(uint8 k) {  // 01b6b2
  uint8 v1; v1 = Sprite(k).table00c2() & 1;
  if (Sprite(k).table151c() == kSprXXX_TurnBlockBridge_BlkBridgeLength[v1]) {
    Sprite(k).decrementing_table1540() = kSprXXX_TurnBlockBridge_BlkBridgeTiming[v1];
    ++Sprite(k).table00c2();
  } else if (!(game_flags.sprites_locked() | Sprite(k).decrementing_table1540())) {
    Sprite(k).table151c() += kSprXXX_TurnBlockBridge_TurnBlkBridgeSpeed[v1];
  }
}

void SprXXX_TurnBlockBridge_HorizontalTurnBlockBridgeEntry(uint8 k) {  // 01b6da
  SubOffscreen_Bank01_Entry1(k);
  uint16 t; t = SprXXX_TurnBlockBridge_Draw(k);
  SprXXX_TurnBlockBridge_01B852(k, t);
  SprXXX_TurnBlockBridge_01B6E7(k);
}

void SprXXX_TurnBlockBridge_01B6E7(uint8 k) {  // 01b6e7
  uint8 v1; v1 = Sprite(k).table00c2();
  if (Sprite(k).table151c() == kSprXXX_TurnBlockBridge_BlkBridgeLength[v1]) {
    Sprite(k).decrementing_table1540() = kSprXXX_TurnBlockBridge_BlkBridgeTiming[v1];
    Sprite(k).table00c2() ^= 1;
  } else if (!(game_flags.sprites_locked() | Sprite(k).decrementing_table1540())) {
    Sprite(k).table151c() += kSprXXX_TurnBlockBridge_TurnBlkBridgeSpeed[v1];
  }
}

uint16 SprXXX_TurnBlockBridge_Draw(uint8 k) {  // 01b710
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return 0;
  uint8 arr[4] = { 0 };
  uint8 v1; v1 = Sprite(k).table00c2() & 2;
  uint8 v2; v2 = Sprite(k).table151c();
  arr[v1] = v2;
  arr[v1 + 1] = v2 >> 1;
  int8 v3; v3 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  oam[68].ypos = v3;
  oam[66].ypos = v3 - arr[2];
  oam[67].ypos = v3 - arr[3];
  oam[64].ypos = arr[2] + v3;
  oam[65].ypos = arr[3] + v3;
  int8 v5; v5 = Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
  oam[68].xpos = v5;
  oam[66].xpos = v5 - arr[0];
  oam[67].xpos = v5 - arr[1];
  oam[64].xpos = arr[0] + v5;
  oam[65].xpos = arr[1] + v5;
  oam[65].charnum = 64;
  oam[67].charnum = 64;
  oam[68].charnum = 64;
  oam[66].charnum = 64;
  oam[64].charnum = 64;
  uint8 v6; v6 = sprites.tile_priority();
  oam[67].flags = v6;
  oam[65].flags = v6;
  oam[66].flags = v6;
  oam[68].flags = v6;
  oam[64].flags = v6 | 0x60;
  NormalSpritePlatformGFXRt_01B37E(k, 4);
  return arr[0] | arr[2] << 8;
}

void FinishOAMWrite(uint8 k, uint8 j, uint8 a) {  // 01b7bb
  uint8 r11; r11 = j;
  uint8 r8; r8 = a;
  uint8 v3; v3 = Sprite(k).oamindex();
  uint16 r0w = GetSprYPos(k);
  uint8 r6; r6 = r0w - mirror.current_layer1_ypos();
  uint16 r2w = GetSprXPos(k);
  uint8 r7; r7 = r2w - mirror.current_layer1_xpos();
  do {
    uint8 v4; v4 = v3 >> 2;
    uint8 v5; v5 = r11;
    if ((r11 & 0x80) != 0)
      v5 = sprites.oamtile_size_buffer()[v4 + 64] & 2;
    sprites.oamtile_size_buffer()[v4 + 64] = v5;
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v3);
    uint16 r4w = r2w + (int8)(oam[64].xpos - r7);
    if (FinishOAMWrite_01B844(r4w))
      sprites.oamtile_size_buffer()[(v3 >> 2) + 64] |= 1;
    if (Spr05F_BrownChainedPlatform_01C9BF(r0w + (int8)(oam[64].ypos - r6)))
      oam[64].ypos = -16;
    v3 += 4;
  } while ((--r8 & 0x80) == 0);
}

uint8 FinishOAMWrite_01B844(uint16 r4w) {  // 01b844
  return (uint16)(r4w - mirror.current_layer1_xpos()) >= 0x100;
}

void SprXXX_TurnBlockBridge_01B852(uint8 k, uint16 t) {  // 01b852
  uint8 R0; R0 = t;
  uint8 r2; r2 = t >> 8;
  uint8 r14; r14 = R0;
  uint8 r13; r13 = r2;

  if (!Sprite(k).table15c4() && !player.current_state() && SprXXX_TurnBlockBridge_01B8FF(k, R0, r2)) {
    r2 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
    if ((uint8)(player.on_screen_pos_y() + 24) >= (uint8)(r2 - r13)) {
      r2 += r13;
      int8 v5; v5 = -1;
      if (player.ducking_flag() || !player.current_power_up())
        v5 = 8;
      if ((uint8)(player.on_screen_pos_y() + v5) < r2) {
        uint8 r0; r0 = r14 + 16;
        if ((uint8)(Sprite(k).xpos_lo() - mirror.current_layer1_xpos()) >= (uint8)player.on_screen_pos_x())
          r0 = -r0;
        player.xpos() = GetSprXPos(k) + (int8)r0;
        player.xspeed() = 0;
      } else if ((player.yspeed() & 0x80) != 0) {
        player.yspeed() = 16;
      }
    } else if ((player.yspeed() & 0x80) == 0) {
      player.yspeed() = 0;
      misc.player_on_solid_sprite() = 1;
      uint8 r0; r0 = r13 + (player.riding_yoshi_flag() ? 47 : 31);
      player.ypos() = GetSprYPos(k) - r0;
      player.xpos() += (int8)sprites.position_disp();
    }
  }
}

uint8 SprXXX_TurnBlockBridge_01B8FF(uint8 k, uint16 R0, uint16 r2) {  // 01b8ff
//  r14 = r0;
//  r13 = r2;
  CollInfo ci;
  SetHiLo(&ci.r10, &ci.r4, GetSprXPos(k) - R0);
  ci.r6 = 2 * R0 + 16;
  SetHiLo(&ci.r11, &ci.r5, GetSprYPos(k) - r2);
  ci.r7 = 2 * r2 + 16;
  Hitbox::GetMarioClipping(&ci);
  return Hitbox::CheckContactLegacy(&ci);
}

void SprXXX_NetKoopas_Init_HorizontalNetKoopaEntry(uint8 k) {  // 01b93e
  Sprite(k).xspeed() = kSprXXX_NetKoopas_Init_InitXSpeed[CheckPlayerPositionRelativeToSprite_Bank01_X(k)];
  SprXXX_NetKoopas_Init_01B950(k);
}

void SprXXX_NetKoopas_Init_VerticalNetKoopaEntry(uint8 k) {  // 01b948
  ++Sprite(k).table00c2();
  ++Sprite(k).xspeed();
  Sprite(k).yspeed() = -8;
  SprXXX_NetKoopas_Init_01B950(k);
}

void SprXXX_NetKoopas_Init_01B950(uint8 k) {  // 01b950
  Sprite(k).table1632() = (Sprite(k).xpos_lo() & 0x10) == 0;
  if ((Sprite(k).table15f6() & 2) == 0) {
    Sprite(k).xspeed() *= 2;
    Sprite(k).yspeed() *= 2;
  }
}

void SprXXX_NetKoopas(uint8 k) {  // 01b97f
  uint8 v1; v1 = Sprite(k).decrementing_table1540();
  if (!v1) {
    if (game_flags.sprites_locked()) {
LABEL_30:;
      uint8 v10; v10 = Sprite(k).table157c();
      Sprite(k).table157c() = (uint8)(Sprite(k).table1570() & 8) >> 3;
      uint8 v8; v8 = sprites.tile_priority();
      Sprite(k).table1602() = Sprite(k).table1632();
      if (Sprite(k).table1632())
        sprites.tile_priority() = 16;
      GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
      sprites.tile_priority() = v8;
      Sprite(k).table157c() = v10;
      return;
    }
    HandleNormalSpriteLevelCollision(k);
    if ((kSprXXX_NetKoopas_DATA_01B97D[Sprite(k).table00c2()] & Sprite(k).table1588()) != 0)
      goto LABEL_16;
    uint8 v4; v4 = sprites.map16_tile_touched_vert_lo();
    int8 v5; v5 = Sprite(k).yspeed();
    if (v5) {
      if (v5 < 0) {
LABEL_22:
        if (v4 < 7 || v4 >= 0x1D)
          Sprite(k).decrementing_table1540() = 80;
        goto LABEL_25;
      }
      if (sprites.map16_tile_touched_vert_lo() < 7 || sprites.map16_tile_touched_vert_lo() >= 0x1D) {
LABEL_16:
        ChangeNormalSpriteDirection(k);
        SprXXX_NetKoopas_01BA7F(k);
        goto LABEL_25;
      }
    }
    v4 = sprites.map16_tile_touched_horiz_lo();
    goto LABEL_22;
  }
  if (v1 < 0x30) {
LABEL_25:
    if (!game_flags.sprites_locked()) {
      ++Sprite(k).table1570();
      SetFacingDirectionBasedOnSpeed(k);
      if (Sprite(k).table00c2())
        UpdateNormalSpritePosition_Y(k);
      else
        UpdateNormalSpritePosition_X(k);
      CheckPlayerToNormalSpriteCollision(k);
      SubOffscreen_Bank01_Entry1(k);
    }
    goto LABEL_30;
  }
  if (v1 >= 0x40) {
    if (v1 == 64 && !game_flags.sprites_locked()) {
      Sprite(k).table1632() ^= 1;
      ChangeNormalSpriteDirection(k);
      SprXXX_NetKoopas_01BA7F(k);
    }
    goto LABEL_25;
  }
  uint16 old_y; old_y = GetSprYPos(k);
  uint8 v2; v2 = v1 >= 0x38;
  if (Sprite(k).table00c2()) {
    v2 += 2;
    AddSprYPos(k, -12);
    if (Sprite(k).table1632())
      ++v2;
  }
  if ((overworld.level_tile_settings()[73] & 0x80) != 0)
    v2 += 5;
  Sprite(k).table1602() = kSprXXX_NetKoopas_DATA_01B969[v2];
  uint8 v6; v6 = Sprite(k).table15f6();
  Sprite(k).table15f6() = kSprXXX_NetKoopas_DATA_01B973[v2] | v6 & 0xFE;
  GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
  Sprite(k).table15f6() = v6;
  SetSprYPos(k, old_y);
}

void SprXXX_NetKoopas_01BA7F(uint8 k) {  // 01ba7f
  Sprite(k).yspeed() = -Sprite(k).yspeed();
}

void Spr054_ClimbingNetDoor_Init(uint8 k) {  // 01ba87
  AddHiLo(&Sprite(k).ypos_lo(), &Sprite(k).xpos_lo(), 0x708);  // wtf?
}

void Spr054_ClimbingNetDoor(uint8 k) {  // 01bacd
  SubOffscreen_Bank01_Entry1(k);
  if (Sprite(k).decrementing_table154c() == 1) {
    AudioManager::PlaySfx1(15);
    Spr054_ClimbingNetDoor_UpdateClimbingNetDoorTiles(k, 0x19);
    Sprite(k).decrementing_table1540() = 31;
    timers.on_swinging_climbing_net_door() = 31;
    sprites.player_xspeed_on_swinging_net_door() = player.xpos() - 16 - Sprite(k).xpos_lo();
  }
  if (!(Sprite(k).decrementing_table154c() | Sprite(k).decrementing_table1540())) {
    CollInfo ci;
    Hitbox::GetSpriteClippingA(k, &ci);
    Spr054_ClimbingNetDoor_01BC1D(&ci);
    if (Hitbox::CheckContactLegacy(&ci)) {
      if (timers.display_player_net_punch_pose() == 1)
        Sprite(k).decrementing_table154c() = 6;
    }
  }
  uint8 v1; v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    if (v1 == 1) {
      Spr054_ClimbingNetDoor_UpdateClimbingNetDoorTiles(k, 0x1A);
      v1 = 1;
    }
    if (v1 == 16)
      player.current_layer_priority() ^= 1;
    Sprite(k).oamindex() = 48;
    uint8 r3; r3 = 48;
    uint8 v2; v2 = 48;
    uint8 r0; r0 = Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
    uint8 r1; r1 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
    uint8 r2; r2 = Sprite(k).decrementing_table1540() >> 1;
    uint8 v3; v3 = r2;
    uint8 r6; r6 = kSpr054_ClimbingNetDoor_AnimationFrame[r2];
    int8 v4; v4 = kSpr054_ClimbingNetDoor_XDisp[r2] + r0;
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), 0x30);
    oam[64].xpos = v4;
    oam[65].xpos = v4;
    oam[66].xpos = v4;
    if (r6 != 2) {
      int8 v6; v6 = r0 + 32 - kSpr054_ClimbingNetDoor_XDisp[v3];
      oam[67].xpos = v6;
      oam[68].xpos = v6;
      oam[69].xpos = v6;
      if (!r6) {
        int8 v7; v7 = r0 + 16;
        oam[70].xpos = r0 + 16;
        oam[71].xpos = v7;
        oam[72].xpos = v7;
      }
    }
    uint8 v8; v8 = r1;
    oam[64].ypos = r1;
    oam[67].ypos = v8;
    oam[70].ypos = v8;
    v8 += 16;
    oam[65].ypos = v8;
    oam[68].ypos = v8;
    oam[71].ypos = v8;
    v8 += 16;
    oam[66].ypos = v8;
    oam[69].ypos = v8;
    oam[72].ypos = v8;
    uint8 n = 8;
    uint8 v9; v9 = 9 * r6;
    do {
      get_OamEnt(oam_state.buf(), v2)[64].charnum = kSpr054_ClimbingNetDoor_Tiles[v9];
      v2 += 4;
      ++v9;
    } while ((--n & 0x80) == 0);
    uint8 v10; v10 = r3;
    for (int8 i = 8; i >= 0; --i) {
      int8 v12; v12 = sprites.tile_priority() | 9;
      if ((uint8)i < 6)
        v12 = sprites.tile_priority() | 0x49;
      if (!i || i == 3 || i == 6)
        v12 |= 0x80;
      get_OamEnt(oam_state.buf(), v10)[64].flags = v12;
      v10 += 4;
    }
    uint8 v13; v13 = r6;
    NormalSpritePlatformGFXRt_01B37E(sprites.current_slotid(), 8);
    if (v13) {
      if (v13 == 2) {
        sprites.oamtile_size_buffer()[79] = 3;
        sprites.oamtile_size_buffer()[80] = 3;
        sprites.oamtile_size_buffer()[81] = 3;
      }
      sprites.oamtile_size_buffer()[82] = 3;
      sprites.oamtile_size_buffer()[83] = 3;
      sprites.oamtile_size_buffer()[84] = 3;
    }
  }
}

void Spr054_ClimbingNetDoor_01BC1D(CollInfo *ci) {  // 01bc1d
  SetHiLo(&ci->r8, &ci->r0, player.xpos());
  SetHiLo(&ci->r9, &ci->r1, player.ypos());
  ci->r2 = 16;
  ci->r3 = 16;
}

void Spr020_Magic(uint8 k) {  // 01bc38
  uint8 v3;
  if (game_flags.sprites_locked() ||
      (SpawnSparklesSpriteEntry(k), UpdateNormalSpritePosition_Y(k), UpdateNormalSpritePosition_X(k),
       v3 = Sprite(k).yspeed(), Sprite(k).yspeed() = -1, HandleNormalSpriteLevelCollision(k), Sprite(k).yspeed() = v3,
       !CheckNormalSpriteLevelColl_Ceiling(k)) ||
      Sprite(k).xoffscreen_flag()) {
    CheckPlayerAndNormalSpriteCollisions(k);
    Sprite(k).table15f6() = kSpr020_Magic_Palettes[(counters.global_frames() >> 2) & 3];
    Spr020_Magic_Draw(k);
    SubOffscreen_Bank01_Entry1(k);
    if ((uint8)(Sprite(k).ypos_lo() - mirror.current_layer1_ypos()) >= 0xE0)
      Sprite(k).current_status() = 0;
  } else {
    AudioManager::PlaySfx1(1);
    Sprite(k).current_status() = 0;
    if ((uint8)(sprites.map16_tile_touched_vert_lo() - 17) < 0x1D) {
      uint8 tt = GetRand();
      uint8 v1; v1 = counters.global_frames() + player.xspeed() + misc.random_byte2() + tt;
      uint8 v2; v2 = 120;
      if (v1 != 53) {
        v2 = 33;
        if (v1 >= 8) {
          v2 = 39;
          if (v1 < 0xF7)
            v2 = 7;
        }
      }
      Sprite(k).spriteid() = v2;
      Sprite(k).current_status() = 8;
      InitializeNormalSpriteRAMTables(k);
      SetSprXPos(k, level.xpos() & ~0xf);
      SetSprYPos(k, level.ypos() & ~0xf);
      level.map16_to_generate() = 2;
      GenerateTile();
    }
    Spr020_Magic_01BD98(k);
  }
}

void Spr020_Magic_Draw(uint8 k) {  // 01bcf0
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r3; r3 = (counters.local_frames() >> 1) & 0xF;
  uint8 r2; r2 = (r3 + 12) & 0xF;
  drt.y -= 4;
  drt.x -= 4;
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
  oam[64].ypos = kSpr020_Magic_Disp[(r3 + 12) & 0xF] + drt.y;
  oam[64].xpos = kSpr020_Magic_Disp[r3] + drt.x;
  r2 = (r2 + 5) & 0xF;
  oam[65].ypos = kSpr020_Magic_Disp[r2] + drt.y;
  r3 = (r3 + 5) & 0xF;
  oam[65].xpos = kSpr020_Magic_Disp[r3] + drt.x;
  r2 = (r2 + 5) & 0xF;
  oam[66].ypos = kSpr020_Magic_Disp[r2] + drt.y;
  r3 = (r3 + 5) & 0xF;
  oam[66].xpos = kSpr020_Magic_Disp[r3] + drt.x;
  uint8 v3; v3 = sprites.current_slotid();
  int8 v4; v4 = sprites.tile_priority() | Sprite(sprites.current_slotid()).table15f6();
  oam[64].flags = v4;
  oam[65].flags = v4;
  oam[66].flags = v4;
  oam[64].charnum = -120;
  oam[65].charnum = -119;
  oam[66].charnum = -104;
  FinishOAMWrite(v3, 0, 2);
}

void Spr020_Magic_01BD98(uint8 k) {  // 01bd98
  uint8 v1; v1 = 3;
  while (SmokeSprite(v1).spriteid()) {
    if ((--v1 & 0x80) != 0)
      return;
  }
  SmokeSprite(v1).spriteid() = 1;
  SmokeSprite(v1).xpos_lo() = Sprite(k).xpos_lo();
  SmokeSprite(v1).ypos_lo() = Sprite(k).ypos_lo();
  SmokeSprite(v1).timer() = 27;
}

void Spr01F_MagiKoopa_Init(uint8 k) {  // 01bdb8
  for (int i = SpritePool::LastIndex(); i >= 0; --i) {
    if (i != sprites.current_slotid() && Sprite(i).current_status() && Sprite(i).spriteid() == 31) {
      Sprite(k).current_status() = 0;
      return;
    }
  }
  timers.disappearing_sprite() = 0;
}

void Spr01F_MagiKoopa(uint8 k) {  // 01bdd6
  Sprite(k).table15d0() = 1;
  if (Sprite(k).xoffscreen_flag())
    Sprite(k).table00c2() = 0;
  switch (Sprite(k).table00c2() & 3) {
  case 0x00: Spr01F_MagiKoopa_State00_FindOpenSpace(k); break;
  case 0x01: Spr01F_MagiKoopa_State01_FadeIn(k); break;
  case 0x02: Spr01F_MagiKoopa_State02_Shoot(k); break;
  case 0x03: Spr01F_MagiKoopa_State03_FadeOut(k); break;
  default: break;
  }
}

void Spr01F_MagiKoopa_State00_FindOpenSpace(uint8 k) {  // 01bdf2
  if (timers.disappearing_sprite()) {
    Sprite(k).current_status() = 0;
  } else if (!game_flags.sprites_locked()) {
    mirror.color_math_select_and_enable() = 36;
    if (!Sprite(k).decrementing_table1540()) {
      uint8 r = GetRand();
      if (r < 0xD1) {
        SetSprYPos(k, (mirror.current_layer1_ypos() + r) & ~0xf);
        SetSprXPos(k, (mirror.current_layer1_xpos() + GetRand()) & ~0xf);
        if ((uint8)(player.current_xpos() - GetSprXPos(k) + 32) >= 0x40) {
          Sprite(k).yspeed() = 0;
          Sprite(k).xspeed() = 1;
          HandleNormalSpriteLevelCollision(k);
          if (CheckNormalSpriteLevelColl_Floor(k)) {
            uint8 v2; v2 = sprites.map16_tile_touched_horiz_hi();
            if (!sprites.map16_tile_touched_horiz_hi()) {
              ++Sprite(k).table00c2();
              Sprite(k).table1570() = 0;
              Spr01F_MagiKoopa_BE82(k, v2);
              Sprite(k).table157c() = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
            }
          }
        }
      }
    }
  }
}

void Spr01F_MagiKoopa_State01_FadeIn(uint8 k) {  // 01be5f
  Spr01F_MagiKoopa_01C004(k);
  Sprite(k).table1602() = 0;
  GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
}

void Spr01F_MagiKoopa_State02_Shoot(uint8 k) {  // 01be6e
  Sprite(k).table15d0() = 0;
  CheckPlayerAndNormalSpriteCollisions(k);
  Sprite(k).table157c() = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
  uint8 v1; v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    Spr01F_MagiKoopa_BE86(k, v1);
  } else {
    ++Sprite(k).table00c2();
    Spr01F_MagiKoopa_BE82(k, 0);
  }
}

void Spr01F_MagiKoopa_BE82(uint8 k, uint8 a) {  // 01be82
  mirror.color_math_select_and_enable() = 52;
  Spr01F_MagiKoopa_BE86(k, a);
}

void Spr01F_MagiKoopa_BE86(uint8 k, uint8 a) {  // 01be86
  if (a == 64) {
    if (!(Sprite(k).xoffscreen_flag() | game_flags.sprites_locked()))
      Spr01F_MagiKoopa_01BF1D(k);
    a = 64;
  }
  int8 v6; v6 = a >> 6;
  Sprite(k).table1602() = kSpr01F_MagiKoopa_DATA_01BE69[a >> 6] | ((Sprite(k).decrementing_table1540() & 8) != 0);
  GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
  if ((uint8)(Sprite(k).table1602() - 2) >= 2 && (Sprite(k).table1602() - 2) & 1) {
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    ++oam[64].ypos;
    k = sprites.current_slotid();
  }
  if (v6 == 1)
    SpawnSparklesSpriteEntry(k);
  if (Sprite(k).table1602() >= 4) {
    uint8 v3; v3 = Sprite(k).oamindex();
    OamEnt *v4 = get_OamEnt(oam_state.buf(), v3);
    v4[66].xpos = kSpr01F_MagiKoopa_WandXDisp[Sprite(k).table157c()] + Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
    v4[66].ypos = Sprite(k).ypos_lo() - mirror.current_layer1_ypos() + 16;
    int8 v5; v5 = 0;
    if (!(Sprite(k).table157c() & 1))
      v5 = 64;
    v4[66].flags = Sprite(k).table15f6() | sprites.tile_priority() | v5;
    v4[66].charnum = -103;
    sprites.oamtile_size_buffer()[(v3 >> 2) + 66] = Sprite(k).xoffscreen_flag();
  }
}

void Spr01F_MagiKoopa_State03_FadeOut(uint8 k) {  // 01bf16
  if (Spr01F_MagiKoopa_01BFE3_ReturnsTwice(k))
    return;
  GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
}

void Spr01F_MagiKoopa_01BF1D(uint8 k) {  // 01bf1d
  uint8 j = SpritePool::AllocateSlot(true);
  if (j == 0xFF)
    return;
  AudioManager::PlaySfx1(16);
  Sprite(j).current_status() = 8;
  Sprite(j).spriteid() = 32;
  SetSprXPos(j, GetSprXPos(k));
  SetSprYPos(j, GetSprYPos(k) + 10);
  InitializeNormalSpriteRAMTables(j);
  PointU8 pt; pt = AimTowardsPlayer_Bank01(j, 0x20);
  Sprite(j).yspeed() = pt.y;
  Sprite(j).xspeed() = pt.x;
}

PointU8 AimTowardsPlayer_Bank01(uint8 k, uint8 a) {  // 01bf6a
  uint8 r1; r1 = a;
  uint8 r2; r2 = CheckPlayerPositionRelativeToSprite_Bank01_Y(k);
  uint8 v2; v2 = player.current_ypos() - GetSprYPos(k);
  if ((v2 & 0x80) != 0)
    v2 = -v2;
  uint8 r12; r12 = v2;
  uint8 r3; r3 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
  uint8 v3; v3 = player.current_xpos() - GetSprXPos(k);
  if ((v3 & 0x80) != 0)
    v3 = -v3;
  uint8 r13; r13 = v3;
  int8 v4; v4 = 0;
  uint8 v5; v5 = r13;
  if (r13 < r12) {
    v4 = 1;
    r13 = r12;
    r12 = v5;
  }
  uint8 r11; r11 = 0;
  uint8 r0; r0 = 0;
  uint8 v6; v6 = r1;
  do {
    uint8 v7; v7 = r12 + r11;
    if ((uint8)(r12 + r11) >= r13) {
      v7 -= ((uint8)(r12 + r11) < r13) + r13;
      ++r0;
    }
    r11 = v7;
    --v6;
  } while (v6);
  if (v4) {
    uint8 v8; v8 = r0;
    r0 = r1;
    r1 = v8;
  }
  if (r2)
    r0 = -r0;
  if (r3)
    r1 = -r1;
  return PointU8{.x = r1, .y = r0 };
}

bool Spr01F_MagiKoopa_01BFE3_ReturnsTwice(uint8 k) {  // 01bfe3
  if (!Sprite(k).decrementing_table1540()) {
    Sprite(k).decrementing_table1540() = 2;
    if (--Sprite(k).table1570()) {
      Spr01F_MagiKoopa_01C028(k);
    } else {
      ++Sprite(k).table00c2();
      Sprite(k).decrementing_table1540() = 16;
      return true;
    }
  }
  return false;
}

void Spr01F_MagiKoopa_01C004(uint8 k) {  // 01c004
  if (!Sprite(k).decrementing_table1540()) {
    Sprite(k).decrementing_table1540() = 4;
    uint8 v1; v1 = ++Sprite(k).table1570();
    if (v1 == 9)
      mirror.color_math_select_and_enable() = 36;
    if (v1 == 9) {
      ++Sprite(k).table00c2();
      Sprite(k).decrementing_table1540() = 112;
    } else {
      Spr01F_MagiKoopa_01C028(k);
    }
  }
}

void Spr01F_MagiKoopa_01C028(uint8 k) {  // 01c028
  unsigned int v4;

  uint8 v1; v1 = 16 * (Sprite(k).table1570() - 1);
  uint8 r0; r0 = 0;
  uint8 v2; v2 = palettes.dynamic_palette_upload_index();
  do {
    palettes.dynamic_palette_colors()[v2++] = *((uint8 *)kSpr01F_MagiKoopa_MagiKoopaFadePalettes + v1++);
    ++r0;
  } while (r0 != 16);
  uint8 v3; v3 = palettes.dynamic_palette_upload_index();
  v4 = palettes.dynamic_palette_upload_index();
  *(&palettes.dynamic_palette_bytes_to_upload() + palettes.dynamic_palette_upload_index()) = 16;
  *(&palettes.dynamic_palette_cgramaddress() + v4) = -16;
  palettes.dynamic_palette_colors()[v3 + 16] = 0;
  palettes.dynamic_palette_upload_index() = v3 + 18;
}

void Spr07B_GoalTape_Init_01C062(uint8 k) {  // 01c062
  Spr07B_GoalTape_Init(k);
  AddSprYPos(k, -76);
}

void Spr07B_GoalTape_Init(uint8 k) {  // 01c075
  SetHiLo(&Sprite(k).table151c(), &Sprite(k).table00c2(), GetSprXPos(k) - 8);
  Sprite(k).table1528() = Sprite(k).ypos_lo();
  uint8 v2; v2 = Sprite(k).ypos_hi();
  if (!g_lunar_magic) {
    Sprite(k).table187b() = v2;
    v2 &= 1;
    Sprite(k).ypos_hi() = v2;
  }
  Sprite(k).table1534() = v2;
}

void Spr07B_GoalTape(uint8 k) {  // 01c098
  Spr07B_GoalTape_Draw(k);
  if (!game_flags.sprites_locked() && !Sprite(k).table1602()) {
    if (!Sprite(k).decrementing_table1540()) {
      Sprite(k).decrementing_table1540() = 124;
      ++Sprite(k).table1588();
    }
    Sprite(k).yspeed() = kSpr07B_GoalTape_YSpeed[Sprite(k).table1588() & 1];
    UpdateNormalSpritePosition_Y(k);
    uint16 r0w = Sprite(k).table00c2() | Sprite(k).table151c() << 8;
    if ((uint16)(player.xpos() - r0w) < 0x10 &&
        (uint8)(Sprite(k).table1534() & 1) >= (HIBYTE(player.ypos()) + (Sprite(k).table1528() < LOBYTE(player.ypos())))) {
      game_flags.secret_goal_sprite() = Sprite(k).table187b() >> 2;
      AudioManager::PlayMusic(12);
      misc.music_register_backup() = -1;
      timers.end_level() = -1;
      timers.star_power() = 0;
      ++Sprite(k).table1602();
      if (CheckPlayerToNormalSpriteCollision(k)) {
        AudioManager::PlaySfx3(9);
        ++Sprite(k).table160e();
        Sprite(k).table1594() = Sprite(k).table1528() - Sprite(k).ypos_lo();
        Sprite(k).decrementing_table1540() = 0x80;
        Spr07B_GoalTape_GiveBonusStars(k);
      } else {
        Sprite(k).property_bits1686() = 0;
      }
      Spr07B_GoalTape_TriggerGoalTape();
    }
  }
}

void Spr07B_GoalTape_Draw(uint8 k) {  // 01c12d
  GetDrawInfoRes drt;

  if (Sprite(k).table160e()) {
    if (Sprite(k).decrementing_table1540())
      Spr07B_GoalTape_BonusStarNumbersDraw(k);
    else
      Sprite(k).current_status() = 0;
  } else {
    if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
      return;
    int8 v2; v2 = drt.x - 8;
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = drt.x - 8;
    v2 += 8;
    oam[65].xpos = v2;
    oam[66].xpos = v2 + 8;
    int8 v4; v4 = drt.y + 8;
    oam[64].ypos = drt.y + 8;
    oam[65].ypos = v4;
    oam[66].ypos = v4;
    oam[64].charnum = -44;
    oam[65].charnum = -43;
    oam[66].charnum = -43;
    oam[64].flags = 50;
    oam[65].flags = 50;
    oam[66].flags = 50;
    FinishOAMWrite(k, 0, 2);
  }
}

void Spr079_VineHead(uint8 k) {  // 01c183
  uint8 v2; v2 = sprites.tile_priority();
  if (Sprite(k).decrementing_table1540() >= 0x20)
    sprites.tile_priority() = 16;
  GenericGFXRtDraw1Tile16x16(k);
  int8 v1; v1 = -84;
  if ((counters.local_frames() & 8) != 0)
    v1 = -82;
  get_OamEnt(oam_state.buf(), Sprite(k).oamindex())[64].charnum = v1;
  sprites.tile_priority() = v2;
  if (!game_flags.sprites_locked()) {
    Sprite(k).yspeed() = -16;
    UpdateNormalSpritePosition_Y(k);
    if (Sprite(k).decrementing_table1540() < 0x20 &&
        ((HandleNormalSpriteLevelCollision(k), Sprite(k).table1588()) || (Sprite(k).ypos_hi() & 0x80) != 0)) {
      SubOffscreen_Bank01_EraseSprite(k);
    } else if ((Sprite(k).ypos_lo() & 0xF) == 0) {
      level.xpos() = GetSprXPos(k);
      level.ypos() = GetSprYPos(k);
      level.map16_to_generate() = 3;
      GenerateTile();
    }
  }
}

void Spr080_Key(uint8 k) {  // 01c1f2
  if (Sprite(k).current_status() != 12 && !game_flags.sprites_locked()) {
    if (Sprite(k).spriteid() == 125 && Sprite(k).decrementing_table1540()) {
      uint8 v6; v6 = sprites.tile_priority();
      sprites.tile_priority() = 16;
      PowerUpAndItemDraw(k);
      sprites.tile_priority() = v6;
      Sprite(k).yspeed() = -8;
      UpdateNormalSpritePosition_Y(k);
      return;
    }
    if ((counters.global_frames() & 1) == 0) {
      uint8 v1; v1 = Sprite(k).table151c() & 1;
      uint8 v2; v2 = kSprXXX_FlyingItems_YAcceleration[v1] + Sprite(k).yspeed();
      Sprite(k).yspeed() = v2;
      if (v2 == kSprXXX_FlyingItems_MaxYSpeed[v1])
        ++Sprite(k).table151c();
    }
    Sprite(k).xspeed() = 12;
    UpdateNormalSpritePosition_X(k);
    uint8 v7; v7 = Sprite(k).yspeed();
    Sprite(k).yspeed() = v7 - 2;
    UpdateNormalSpritePosition_Y(k);
    Sprite(k).yspeed() = v7;
    SubOffscreen_Bank01_Entry1(k);
    ++Sprite(k).table1570();
  }
  if (Sprite(k).spriteid() == 125) {
    Sprite(k).table157c() = 1;
  } else {
    if (Sprite(k).table00c2() == 2) {
      if ((counters.global_frames() & 3) == 0)
        SpawnSparklesSpriteEntry(k);
      Sprite(k).table15f6() ^= (counters.local_frames() >> 1) & 0xE;
    }
    DrawWingTiles(k);
  }
  if (Sprite(k).table00c2()) {
    GetDrawInfo_Bank01_ReturnsTwice(k);
    return;
  }
  PowerUpAndItemDraw(k);
  if (CheckPlayerToNormalSpriteCollision(k) & 1) {
    uint8 v3; v3 = Sprite(k).spriteid();
    switch (v3) {
    case 0x7E:
      SprXXX_PowerUps_01C4F0(k);
      GiveCoins_MultipleCoins(5);
      GivePoints(k, 3);
LABEL_37:
      Sprite(k).current_status() = 0;
      return;
    case 0x7F: SprXXX_PowerUps_GiveMario1Up(k); goto LABEL_37;
    case 0x80:
      if ((player.yspeed() & 0x80) == 0) {
        Sprite(k).current_status() = 9;
        player.yspeed() = -48;
        Sprite(k).yspeed() = 0;
        Sprite(k).decrementing_table1540() = 0;
        Sprite(k).property_bits167a() &= ~0x80;
      }
      break;
    case 0x7D:
      for (int i = SpritePool::LastIndex(); i >= 0; --i) {
        if (Sprite(i).current_status() == 11 && Sprite(i).spriteid() != 125)
          Sprite(i).current_status() = 9;
      }
      uint8 v5; v5 = 0;
      if (!timers.inflate_from_pballoon())
        v5 = 11;
      Sprite(k).current_status() = v5;
      Sprite(k).yspeed() = player.yspeed();
      Sprite(k).xspeed() = player.xspeed();
      timers.inflate_from_pballoon() = 9;
      timers.player_has_pballoon() = -1;
      AudioManager::PlaySfx1(30);
      break;
    }
  }
}

void SprXXX_PowerUps_ChangingItemEntry(uint8 k) {  // 01c317
  Sprite(k).table151c() = 1;
  if (!Sprite(k).table15d0())
    ++Sprite(k).table187b();
  Sprite(k).spriteid() = kSprXXX_PowerUps_ChangingItemSprite[(Sprite(k).table187b() >> 6) & 3];
  InitializeNormalSpriteRAMTables_YXPPCCCTAndPropertyTables(k);
  SprXXX_PowerUps_StarEntry(k);
  Sprite(k).spriteid() = -127;
  InitializeNormalSpriteRAMTables_YXPPCCCTAndPropertyTables(k);
}

void SprXXX_PowerUps_FireFlowerEntry(uint8 k) {  // 01c349
  Sprite(k).table157c() = (uint8)(counters.local_frames() & 8) >> 3;
  SprXXX_PowerUps_StarEntry(k);
}

void SprXXX_PowerUps_StarEntry(uint8 k) {  // 01c353
  if (Sprite(k).table160e()) {
    GenericGFXRtDraw1Tile16x16(k);
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    oam[64].charnum = 0x80;
    oam[64].flags = sprites.tile_priority() | kSprXXX_PowerUps_EatenBerryGfxProp[yoshi.berry_being_eaten()];
    return;
  }
  uint8 v7; v7 = sprites.tile_priority();
  SprXXX_PowerUps_01C4AC(k);
  if (!Sprite(k).table1534()) {
    if (Sprite(k).decrementing_table1540()) {
      HandleNormalSpriteLevelCollision(k);
      if (!Sprite(k).table1528())
        sprites.tile_priority() = 16;
      if (!game_flags.sprites_locked()) {
        Sprite(k).yspeed() = -4;
        UpdateNormalSpritePosition_Y(k);
      }
    } else if (!game_flags.sprites_locked() && Sprite(k).current_status() != 12) {
      ++Sprite(k).table1570();
      SetXSpeedBasedOnNormalSpriteFacingDirection(k);
      uint8 v2; v2 = Sprite(k).spriteid();
      if (v2 == 117) {
        v2 = Sprite(k).table151c();
        if (!v2)
          Sprite(k).xspeed() = 0;
      }
      if (v2 != 118 && v2 != 33 && !Sprite(k).table151c())
        Sprite(k).xspeed() *= 2;
      int8 v3; v3 = Sprite(k).table00c2();
      if (v3) {
        if (v3 >= 0) {
          HandleNormalSpriteLevelCollision(k);
          if (!Sprite(k).table1588())
            Sprite(k).table00c2() = 0;
        }
      } else {
        if (misc.nmito_use_flag() == 0xC1 || (misc.nmito_use_flag() & 0x40) == 0) {
          HandleNormalSpriteGravity(k);
        } else {
          Sprite(k).table1588() = 0;
          Sprite(k).xspeed() = 0;
          if (!Sprite(k).ypos_hi() && Sprite(k).ypos_lo() >= 0xA0) {
            Sprite(k).ypos_lo() &= 0xF0;
            Sprite(k).table1588() |= 4;
            SetXSpeedBasedOnNormalSpriteFacingDirection(k);
          }
          UpdateNormalSpritePosition_X(k);
          UpdateNormalSpritePosition_Y(k);
          Sprite(k).yspeed() += 3;
        }
        if ((counters.global_frames() & 3) != 0)
          --Sprite(k).yspeed();
      }
      SubOffscreen_Bank01_Entry1(k);
      if (CheckNormalSpriteLevelColl_Ceiling(k))
        Sprite(k).yspeed() = 0;
      if (CheckNormalSpriteLevelColl_Floor(k)) {
        if (Sprite(k).spriteid() == 33) {
          SetXSpeedBasedOnNormalSpriteFacingDirection(k);
          uint8 v6; v6 = Sprite(k).yspeed() + 1;
          SetNormalSpriteYSpeedBasedOnSlope(k);
          uint8 v4; v4 = -(v6 >> 1);
          if (v4 < 0xFC && (Sprite(k).table1588() & 0x80) == 0)
            Sprite(k).yspeed() = v4;
        } else {
          SetNormalSpriteYSpeedBasedOnSlope(k);
          if (Sprite(k).table151c() || Sprite(k).spriteid() == 118)
            Sprite(k).yspeed() = -56;
        }
      }
      if (!(Sprite(k).table00c2() | Sprite(k).decrementing_table1558()) && CheckNormalSpriteLevelColl_Wall(k))
        ChangeNormalSpriteDirection(k);
    }
    goto LABEL_51;
  }
  if (!game_flags.sprites_locked()) {
    Sprite(k).yspeed() = 16;
    UpdateNormalSpritePosition_Y(k);
  }
  if ((counters.local_frames() & 0xC) != 0) {
LABEL_51:
    if (Sprite(k).decrementing_table1540() < 0x36) {
      uint8 v5; v5 = Sprite(k).table00c2();
      if (v5 && v5 != 0xFF || Sprite(k).table1632())
        sprites.tile_priority() = 16;
      PowerUpAndItemDraw(k);
    }
    sprites.tile_priority() = v7;
  }
}

void SprXXX_PowerUps_01C4AC(uint8 k) {  // 01c4ac
  if (CheckPlayerToNormalSpriteColl_01A80F(k) & 1 && (!Sprite(k).table151c() || !Sprite(k).table00c2()) &&
      !Sprite(k).decrementing_table154c()) {
    SprXXX_PowerUps_01C4BF(k);
  }
}

void SprXXX_PowerUps_01C4BF(uint8 k) {  // 01c4bf
  if (Sprite(k).decrementing_table1540() < 0x18) {
    Sprite(k).current_status() = 0;
    if (Sprite(k).spriteid() == 33) {
      GiveCoins_OneCoin();
      uint8 v1;
      if ((Sprite(k).table15f6() & 0xE) == 2) {
        v1 = counters.current_silver_coins()++;
        if (v1 >= 0xA)
          v1 = 10;
      } else {
        v1 = 1;
      }
      GivePoints(k, v1);
      SprXXX_PowerUps_01C4F0(k);
    } else {
      SprXXX_PowerUps_01C538(k, Sprite(k).spriteid());
    }
  }
}

void SprXXX_PowerUps_01C4F0(uint8 k) {  // 01c4f0
  uint8 v1; v1 = 3;
  while (SmokeSprite(v1).spriteid()) {
    if ((--v1 & 0x80) != 0)
      return;
  }
  SmokeSprite(v1).spriteid() = 5;
  SmokeSprite(v1).xpos_lo() = Sprite(k).xpos_lo();
  SmokeSprite(v1).ypos_lo() = Sprite(k).ypos_lo();
  SmokeSprite(v1).timer() = 16;
}

void SprXXX_PowerUps_01C538(uint8 k, uint8 a) {  // 01c538
  uint8 v2; v2 = player.current_power_up() | (4 * (a - 116));
  if (kSprXXX_PowerUps_ItemBoxSprite[v2]) {
    player.current_item_box() = kSprXXX_PowerUps_ItemBoxSprite[v2];
    AudioManager::PlaySfx3(11);
  }
  switch (kSprXXX_PowerUps_GivePowerPtrIndex[v2]) {
  case 0x00: SprXXX_PowerUps_GiveMarioMushroom(k); break;
  case 0x01: SprXXX_PowerUps_01C56F(k); break;
  case 0x02: SprXXX_PowerUps_GiveMarioStar(k); break;
  case 0x03: SprXXX_PowerUps_GiveMarioCape(k); break;
  case 0x04: SprXXX_PowerUps_GiveMarioFire(k); break;
  case 0x05: SprXXX_PowerUps_GiveMario1Up(k); break;
  default: break;
  }
  EventSystem::EmitItemCollected(k, a);
}

void SprXXX_PowerUps_Return01C560() {  // 01c560
  ;
}

void SprXXX_PowerUps_GiveMarioMushroom(uint8 k) {  // 01c561
  player.current_state() = 2;
  player.anim_timer() = 47;  // bug fixed!
  game_flags.sprites_locked() = 47;
  SprXXX_PowerUps_01C56F(k);
}

void SprXXX_PowerUps_01C56F(uint8 k) {  // 01c56f
  if (!Sprite(k).table1534())
    GivePoints(k, 4);
  AudioManager::PlaySfx1(10);
}

void GivePlayerStarPower() {  // 01c580
  timers.star_power() = -1;
  AudioManager::PlayMusic(13);
  misc.music_register_backup() |= 0x80;
}

void SprXXX_PowerUps_GiveMarioStar(uint8 k) {  // 01c592
  GivePlayerStarPower();
  SprXXX_PowerUps_01C56F(k);
}

void SprXXX_PowerUps_GiveMarioCape(uint8 k) {  // 01c598
  player.current_power_up() = 2;
  AudioManager::PlaySfx1(13);
  GivePoints(k, 4);
  SprXXX_PowerUps_01C5AE();
  ++game_flags.sprites_locked();
}

void SprXXX_PowerUps_01C5AE() {  // 01c5ae
  if (!(HIBYTE(player.on_screen_pos_x()) | HIBYTE(player.on_screen_pos_y()))) {
    player.current_state() = 3;
    player.anim_timer() = 24;
    uint8 v0; v0 = 3;
    while (SmokeSprite(v0).spriteid()) {
      if ((--v0 & 0x80) != 0) {
        if ((--sprites.smoke_spr_slot_to_overwrite() & 0x80) != 0)
          sprites.smoke_spr_slot_to_overwrite() = 3;
        v0 = sprites.smoke_spr_slot_to_overwrite();
        break;
      }
    }
    SmokeSprite(v0).spriteid() = -127;
    SmokeSprite(v0).timer() = 27;
    SmokeSprite(v0).ypos_lo() = player.ypos() + 8;
    SmokeSprite(v0).xpos_lo() = player.xpos();
  }
}

void SprXXX_PowerUps_GiveMarioFire(uint8 k) {  // 01c5ec
  timers.player_palette_cycle() = 32;
  game_flags.sprites_locked() = 32;
  player.current_state() = 4;
  player.current_power_up() = 3;
  SprXXX_PowerUps_01C56F(k);
}

void SprXXX_PowerUps_GiveMario1Up(uint8 k) {  // 01c5fe
  GivePoints(k, Sprite(k).table1594() + 8);
}

void PowerUpAndItemDraw(uint8 k) {  // 01c61a
  GetDrawInfoRes drt;
  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r10; r10 = 0;
  if (!game_flags.reznor_room_oamindex_timer() && misc.nmito_use_flag() != 0xC1 && (misc.nmito_use_flag() & 0x40) != 0) {
    Sprite(k).oamindex() = 0xD8;
    drt.idx = 0xD8;
  }
  if (Sprite(k).spriteid() == 33) {
    PowerUpAndItemGFXRt_DrawCoinSprite(k);
  } else {
    if (Sprite(k).spriteid() == 118)
      r10 = kPowerUpAndItemGFXRt_StarPalValues[(counters.global_frames() >> 1) & 3];
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = drt.x;
    oam[64].ypos = drt.y - 1;
    int8 v3; v3 = 0;
    if (!(Sprite(k).table157c() & 1))
      v3 = 64;
    oam[64].flags = r10 ^ (Sprite(k).table15f6() | sprites.tile_priority() | v3);
    oam[64].charnum = kPowerUpAndItemGFXRt_PowerUpTiles[(uint8)(Sprite(k).spriteid() - 116)];
    NormalSpritePlatformGFXRt_01B37E(sprites.current_slotid(), 0);
  }
}

void PowerUpAndItemGFXRt_DrawCoinSprite(uint8 k) {  // 01c645
  GetDrawInfoRes drt;
  uint8 v3;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
  oam[64].xpos = drt.x;
  oam[64].ypos = drt.y;
  oam[64].charnum = -24;
  oam[64].flags = sprites.tile_priority() | Sprite(k).table15f6();
  if ((((uint8)(counters.local_frames() + k) >> 2) & 3) != 0) {
    uint8 ka = k;
    uint8 v4; v4 = ((uint8)(counters.local_frames() + k) >> 2) & 3;
    int8 v5; v5 = drt.x + 4;
    OamEnt *v6 = get_OamEnt(oam_state.buf(), drt.idx);
    v6[64].xpos = drt.x + 4;
    v6[65].xpos = v5;
    v6[65].ypos = drt.y + 8;
    uint8 v7; v7 = kPowerUpAndItemGFXRt_DrawCoinSprite_Tiles[v4 - 1];
    v6[64].charnum = v7;
    v6[65].charnum = v7;
    v6[65].flags = v6[64].flags | 0x80;
    k = ka;
    v3 = 0;
  } else {
    v3 = 2;
  }
  FinishOAMWrite(k, v3, 1);
}

void Spr077_Feather(uint8 k) {  // 01c6ed
  if (!game_flags.sprites_locked()) {
    if (Sprite(k).table00c2()) {
      HandleNormalSpriteLevelCollision(k);
      if (!Sprite(k).table1588())
        Sprite(k).table00c2() = 0;
LABEL_14:
      SetFacingDirectionBasedOnSpeed(k);
      goto LABEL_15;
    }
    if (Sprite(k).current_status() != 12) {
      if (Sprite(k).decrementing_table154c()) {
        UpdateNormalSpritePosition_Y(k);
        ++Sprite(k).yspeed();
      } else {
        uint8 v1; v1 = Sprite(k).table1528() & 1;
        uint8 v2; v2 = kSpr077_Feather_XAccelerarion[v1] + Sprite(k).xspeed();
        Sprite(k).xspeed() = v2;
        if (v2 == kSpr077_Feather_MaxXSpeed[v1])
          ++Sprite(k).table1528();
        if ((Sprite(k).xspeed() & 0x80) != 0)
          ++v1;
        Sprite(k).yspeed() = kSpr077_Feather_YSpeed[v1] + 6;
        SubOffscreen_Bank01_Entry1(k);
        UpdateNormalSpritePosition_X(k);
        UpdateNormalSpritePosition_Y(k);
      }
      goto LABEL_14;
    }
  }
LABEL_15:
  SprXXX_PowerUps_01C4AC(k);
  PowerUpAndItemDraw(k);
}

void Spr05F_BrownChainedPlatform_Init(uint8 k) {  // 01c74a
  Sprite(k).table151c() = 0x80;
  Sprite(k).table1528() = 1;
  AddSprXYPos(k, 120, 104);
}

void Spr05F_BrownChainedPlatform(uint8 k) {  // 01c773
  SubOffscreen_Bank01_Entry3(k);
  if (!game_flags.sprites_locked() && !(Sprite(k).table1602() | counters.global_frames() & 3)) {
    int8 v1; v1 = 1;
    int8 v2; v2 = Sprite(k).table1504();
    if (v2) {
      if (v2 >= 0)
        v1 = -1;
      Sprite(k).table1504() += v1;
    }
  }
  uint8 v24; v24 = Sprite(k).table151c();
  uint8 v23; v23 = Sprite(k).table1528();
  Sprite(k).table151c() = -v24;
  Sprite(k).table1528() = (2 - ((v24 != 0) + Sprite(k).table1528())) & 1;
  CalcTiltPlatformArgs ctpa = Spr05F_BrownChainedPlatform_01CACB(k);
  GetSineAndCosineOfTiltingPlatform();
  PointU16 pt; pt = CalculateCircleCoordinatesForTiltingPlaform(ctpa);
  Sprite(k).table1528() = v23;
  Sprite(k).table151c() = v24;
  sprites.position_disp() = pt.x - Sprite(k).table00c2();
  Sprite(k).table00c2() = pt.x;
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  oam[64].ypos = pt.y - mirror.current_layer1_ypos() - 8;
  oam[64].xpos = pt.x - mirror.current_layer1_xpos() - 8;
  oam[64].charnum = -94;
  oam[64].flags = 49;
  uint8 v4; v4 = 0;
  uint8 v5; v5 = pt.y - ctpa.temp14b2;
  if ((int8)(pt.y - ctpa.temp14b2) < 0) {
    v5 = ctpa.temp14b2 - pt.y;
    v4 = 1;
  }
  uint8 r0; r0 = v4;
  uint16 r2w = SnesDivide(v5 << 8, 5);
  uint16 r6; r6 = r2w;
  uint8 v6; v6 = 0;
  uint8 v7; v7 = pt.x - ctpa.temp14b0;
  if ((int8)(pt.x - ctpa.temp14b0) < 0) {
    v7 = ctpa.temp14b0 - pt.x;
    v6 = 1;
  }
  uint8 r1; r1 = v6;
  uint16 r4w = SnesDivide(v7 << 8, 5);
  uint16 r8w = r4w;
  uint8 v8; v8 = Sprite(k).oamindex() + 4;
  uint8 r10; r10 = ctpa.temp14b2 - mirror.current_layer1_ypos() - 8;
  OamEnt *v9 = get_OamEnt(oam_state.buf(), v8);
  v9[64].ypos = ctpa.temp14b2 - mirror.current_layer1_ypos() - 8;
  uint8 r11; r11 = ctpa.temp14b0 - mirror.current_layer1_xpos() - 8;
  v9[64].xpos = r11;
  v9[64].charnum = -94;
  v9[64].flags = 49;
  for (int8 i = 3; i >= 0; --i) {
    v8 += 4;
    OamEnt *v12 = get_OamEnt(oam_state.buf(), v8);
    if (r0)
      v12[64].ypos = r10 - (r6 >> 8);
    else
      v12[64].ypos = (r6 >> 8) + r10;
    r6 += r2w;
    if (r1)
      v12[64].xpos = r11 - (r8w >> 8);
    else
      v12[64].xpos = (r8w >> 8) + r11;
    r8w += r4w;
    v12[64].charnum = -94;
    v12[64].flags = 49;
  }
  for (uint8 j = 3; (j & 0x80) == 0; --j) {
//    r2 = j;
    v8 += 4;
    OamEnt *v14 = get_OamEnt(oam_state.buf(), v8);
    v14[64].ypos = pt.y - mirror.current_layer1_ypos() - 16;
    v14[64].xpos = kSpr05F_BrownChainedPlatform_PlatformXDisp[j] + pt.x - mirror.current_layer1_xpos();
    v14[64].charnum = kSpr05F_BrownChainedPlatform_PlatformTiles[j];
    v14[64].flags = 49;
  }
  uint8 R8; R8 = 9;
  uint16 r0w = ctpa.temp14b2 - 8;
  r2w = ctpa.temp14b0 - 8;
  uint8 v15; v15 = Sprite(sprites.current_slotid()).oamindex();
  OamEnt *v16 = get_OamEnt(oam_state.buf(), v15);
  uint8 ypos; ypos = v16[65].ypos;
  uint8 xpos; xpos = v16[65].xpos;
  PointU16 pt2;
  do {
    sprites.oamtile_size_buffer()[(v15 >> 2) + 64] = 2;
    int8 v17; v17 = 0;
    OamEnt *v18; v18 = get_OamEnt(oam_state.buf(), v15);
    int8 v19; v19 = v18[64].xpos - xpos;
    uint16 r4w = r2w + (int8)v19;
    if (FinishOAMWrite_01B844(r4w) & 1)
      sprites.oamtile_size_buffer()[(v15 >> 2) + 64] = 3;
    int8 v21; v21 = v18[64].ypos - ypos;
    uint16 r9; r9 = r0w + (int8)v21;
    if (Spr05F_BrownChainedPlatform_01C9BF(r9) & 1)
      v18[64].ypos = -16;
    if (R8 == 9) {
      pt2.x = r4w;
      pt2.y = r9;
    }
    v15 += 4;
  } while ((--R8 & 0x80) == 0);
  uint8 v22; v22 = sprites.current_slotid();
  get_OamEnt(oam_state.buf(), Sprite(sprites.current_slotid()).oamindex())[65].ypos = -16;
  if (!game_flags.sprites_locked()) {
    Spr05F_BrownChainedPlatform_UpdateAngle(v22);
    sub_1C9EC(v22, pt2);
  }
}

uint8 Spr05F_BrownChainedPlatform_01C9BF(uint16 r9) {  // 01c9bf
  return (uint16)(r9 + 16 - mirror.current_layer1_ypos()) >= 0x100;
}

void sub_1C9DA(uint8 k) {  // 01c9da
  if (Sprite(k).table160e()) {
    Sprite(k).table160e() = 0;
    Spr05F_BrownChainedPlatform_01C9E2(k);
  }
}

void Spr05F_BrownChainedPlatform_01C9E2(uint8 k) {  // 01c9e2
  PlayerDraw();
  sprites.current_slotid() = k;
}

void sub_1C9EC(uint8 k, PointU16 pt) {  // 01c9ec
  uint16 t; t = pt.x - mirror.current_layer1_xpos() + 16;
  uint8 v1; v1 = game_flags.sprites_locked() | (t >= 0x120);
  Sprite(k).table15c4() = v1;
  if (!v1) {
    uint8 v2; v2 = Spr05F_BrownChainedPlatform_01CA9C(k, pt);
    Sprite(k).table1602() = 0;
    if (v2 & 1) {
      Sprite(k).table160e() = 1;
      uint8 r3; r3 = pt.y - mirror.current_layer1_ypos();
      uint8 r14; r14 = pt.y - mirror.current_layer1_ypos() - 8;
      if ((uint8)(player.on_screen_pos_y() + 24) < r14) {
        if ((player.yspeed() & 0x80) == 0) {
          player.yspeed() = 0;
          misc.player_on_solid_sprite() = 3;
          Sprite(k).table1602() = 3;
          uint8 r15; r15 = player.riding_yoshi_flag() ? 56 : 40;
          player.ypos() = pt.y - r15;
          if ((player.blocked_flags() & 3) == 0)
            player.xpos() += (int8)sprites.position_disp();
          Spr05F_BrownChainedPlatform_01C9E2(k);
          if ((io.controller_press1() & 0x80) == 0)
            player.hide_player_tile_flags() = -1;
          if (counters.global_frames() & 1) {
            uint8 v6; v6 = (PAIR16(Sprite(k).table1528(), Sprite(k).table151c()) + 0x80) >> 8 & 1;
            uint8 v7; v7 = Sprite(k).table1504();
            if (v7 != kSpr05F_BrownChainedPlatform_DATA_01C9D8[v6])
              Sprite(k).table1504() = kSpr05F_BrownChainedPlatform_DATA_01C9D6[v6] + v7;
          }
        } else {
          Spr05F_BrownChainedPlatform_01C9E2(k);
        }
      }
    } else {
      sub_1C9DA(k);
    }
  }
}

uint8 Spr05F_BrownChainedPlatform_01CA9C(uint8 k, PointU16 pt) {  // 01ca9c
  CollInfo ci;
  SetHiLo(&ci.r10, &ci.r4, pt.x - 24);
  ci.r6 = 64;
  SetHiLo(&ci.r11, &ci.r5, pt.y - 12);
  ci.r7 = 19;
  Hitbox::GetMarioClipping(&ci);
  return Hitbox::CheckContactLegacy(&ci);
}

CalcTiltPlatformArgs Spr05F_BrownChainedPlatform_01CACB(uint8 k) {  // 01cacb
  CalcTiltPlatformArgs rv;
  rv.temp14bc = 80;
  rv.temp14bf = 0;
  misc.rotating_object_xradius_hi() = 0;
  rv.temp14b0 = GetSprXPos(k) - 80;
  rv.temp14b2 = GetSprYPos(k);
  misc.m7_rotation() = PAIR16(Sprite(k).table1528(), Sprite(k).table151c());
  return rv;
}

void GetSineAndCosineOfTiltingPlatform() {  // 01cb20
  sprites.brown_roating_platform_angle_sign1() = HIBYTE(misc.m7_rotation());
  sprites.brown_rotating_platform_sine() = kCircleCoordinates[(uint16)((2 * misc.m7_rotation()) & 0x1FF) >> 1];
  uint16 r0w = misc.m7_rotation() + 128;
  sprites.brown_rotating_platform_cosine() = kCircleCoordinates[(uint16)((2 * (misc.m7_rotation() + 128)) & 0x1FF) >> 1];
  sprites.brown_roating_platform_angle_sign2() = r0w >> 8;
}

PointU16 CalculateCircleCoordinatesForTiltingPlaform(CalcTiltPlatformArgs inp) {  // 01cb53
  unsigned int v5;
  unsigned int v10;

  uint16 r2w = sprites.brown_rotating_platform_cosine();
  uint16 r0w = inp.temp14bc;
  uint32 out = CalculateCircleCoordinatesForTiltingPlaform_01CC28(r0w, r2w);
  bool sign = sprites.brown_roating_platform_angle_sign2() & 1;
  uint16 v0; v0 = out;
  if (sign)
    v0 = -v0;
  uint16 r8w = v0;
  uint16 v1; v1 = out >> 16;
  if (sign)
    v1 = -v1;
  uint16 r10w = v1;
  r2w = sprites.brown_rotating_platform_sine();
  r0w = inp.temp14bf;
  out = CalculateCircleCoordinatesForTiltingPlaform_01CC28(r0w, r2w);
  sign = sprites.brown_roating_platform_angle_sign1() & 1;
  uint16 v2; v2 = out;
  if (sign)
    v2 = -v2;
  uint16 v3; v3 = out >> 16;
  if (sign)
    v3 = -v3;
  v5 = __PAIR32__(r10w, r8w) + __PAIR32__(v3, v2);
  uint16 temp14b8_ = inp.temp14b0 + (v5 >> 8);
  r2w = sprites.brown_rotating_platform_cosine();
  r0w = inp.temp14bf;
  out = CalculateCircleCoordinatesForTiltingPlaform_01CC28(r0w, r2w);
  sign = sprites.brown_roating_platform_angle_sign2() & 1;
  uint16 v6; v6 = out;
  if (sign)
    v6 = -v6;
  r8w = v6;
  uint16 v7; v7 = out >> 16;
  if (sign)
    v7 = -v7;
  r10w = v7;
  r2w = sprites.brown_rotating_platform_sine();
  r0w = inp.temp14bc;
  out = CalculateCircleCoordinatesForTiltingPlaform_01CC28(r0w, r2w);
  sign = sprites.brown_roating_platform_angle_sign1() & 1;
  uint16 v8; v8 = out;
  if (sign)
    v8 = -v8;
  uint16 v9; v9 = out >> 16;
  if (sign)
    v9 = -v9;
  v10 = __PAIR32__(v9, v8) - __PAIR32__(r10w, r8w);
  uint16 temp14ba_ = inp.temp14b2 - (v10 >> 8);
  return PointU16{ .x = temp14b8_, .y = temp14ba_ };
}

uint32 CalculateCircleCoordinatesForTiltingPlaform_01CC28(uint16 R0_W_, uint16 R2_W_) {  // 01cc28
  uint8 r4, r5, r6, r7;

  uint16 mult;
  
  mult = Mult8x8(R0_W_, R2_W_);
  r4 = mult;
  r5 = mult >> 8;

  mult = Mult8x8(R0_W_, R2_W_ >> 8);
  uint16 t; t = r5 + (mult & 0xff);
  r5 = t;
  r6 = (t >> 8) + (mult >> 8);

  mult = Mult8x8(R0_W_ >> 8, R2_W_);

  t = r5 + (mult & 0xff);
  r5 = t;
  r6 += (t >> 8) + (mult >> 8);

  mult = Mult8x8(R0_W_ >> 8, R2_W_ >> 8);

  t = r6 + (mult & 0xff);
  r6 = t;
  r7 = (t >> 8) + (mult >> 8);

  return r7 << 24 | r6 << 16 | r5 << 8 | r4;
}

CheckPlatformCollRet CheckTiltingPlatformCollision(uint16 temp14b4, uint16 temp14b6) {  // 01cc9d
  CheckPlatformCollRet rv = { 0 };
  if (temp14b4 >= 256 || temp14b6 >= 256) {
    rv.out_of_bounds = true;
    return rv;
  }
  CalcTiltPlatformArgs args = {
    .temp14b0 = mirror.m7_center_xpos(),
    .temp14b2 = mirror.m7_center_ypos(),
    .temp14bc = (uint16)(temp14b4 - mirror.m7_center_xpos()),
    .temp14bf = (uint16)(temp14b6 - mirror.m7_center_ypos()),
  };
  GetSineAndCosineOfTiltingPlatform();
  PointU16 pt; pt = CalculateCircleCoordinatesForTiltingPlaform(args);
  rv.pt = pt;
  rv.retval = sprites.cutscene_sprite_table_0AF6()[pt.y & 0xF0 | (pt.x >> 4) & 0xF] >= 0x15;
  return rv;
}

void Spr05F_BrownChainedPlatform_UpdateAngle(uint8 k) {  // 01ccf0
  uint16 t; t = Sprite(k).table1510() + (uint8)(16 * Sprite(k).table1504());
  Sprite(k).table1510() = t;
  int8 spd = (int8)Sprite(k).table1504() >> 4;
  uint16 pos = PAIR16(Sprite(k).table1528(), Sprite(k).table151c()) + spd + (t >> 8);
  Sprite(k).table151c() = pos;
  Sprite(k).table1528() = pos >> 8;
}

void Spr029_KoopaKids_Init(uint8 k) {  // 01cd2f
  uint8 v1; v1 = Sprite(k).ypos_lo() >> 4;
  Sprite(k).table00c2() = v1;
  if (v1 < 5) {
    Sprite(k).ypos_lo() = -112;
    if (v1 < 3) {
      Sprite(k).table157c() = 1;
      misc.m7_angle() = 0x2020;
      InitializeMode7TilemapsAndPalettes(k);
      uint8 v2; v2 = kSpr029_KoopaKids_Init_DATA_01CD92[Sprite(k).table00c2()];
      Sprite(k).table187b() = v2;
      if (v2 == 1) {
        Sprite(k).table1534() = 38;
        Sprite(k).table160e() = -40;
      } else {
        if (!v2)
          Sprite(k).xpos_lo() = 112;
        Sprite(k).xpos_hi() = 1;
      }
    } else {
      Spr029_KoopaKids_Init_SetPosition(k);
      SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
    }
  } else {
    Sprite(k).xpos_lo() = 120;
    SetSprYPos(k, 0x140);
    Sprite(k).decrementing_table1540() = 0x80;
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_GetDrawInfo(uint8 k) {  // 01cda7
  GetDrawInfo_Bank01_ReturnsTwice(k);
}

void Spr029_KoopaKid_MortonRoyLudwig(uint8 k) {  // 01cdab
  player.freeze_player_flag() = 0;
  uint8 v1; v1 = Sprite(k).table1602();
  if (v1 < 0x1B) {
    uint8 v2; v2 = kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CDA5[Sprite(k).table157c()];
    if (Sprite(k).decrementing_table15ac() < 8)
      v2 ^= 0x80;
    v1 = v2 + kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CD9C[Sprite(k).table1602()] +
         kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CD99[Sprite(k).table00c2()];
  }
  misc.mode7_tilemap_index() = v1;
  UpdateMode7SpriteAnimations(k);
  Spr029_KoopaKid_MortonRoyLudwig_GetDrawInfo(k);
  if (!game_flags.sprites_locked()) {
    Spr029_KoopaKid_MortonRoyLudwig_01D2A8(k);
    Spr029_KoopaKid_MortonRoyLudwig_01D3B1(k);
    if (Sprite(k).table187b() != 1 && !Sprite(k).decrementing_table163e()) {
      uint8 v3; v3 = Sprite(k).table157c();
      Sprite(k).table157c() = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
      if (v3 != Sprite(k).table157c())
        Sprite(k).decrementing_table15ac() = 16;
    }
    switch (Sprite(k).table151c()) {
    case 0x00: Spr029_KoopaKid_MortonRoyLudwig_01CE1E(k); break;
    case 0x01: Spr029_KoopaKid_MortonRoyLudwig_01CE3E(k); break;
    case 0x02: Spr029_KoopaKid_MortonRoyLudwig_State02(k); break;
    case 0x03: Spr029_KoopaKid_MortonRoyLudwig_State03_Hurt(k); break;
    case 0x04: Spr029_KoopaKid_MortonRoyLudwig_State04_Dying(k); break;
    case 0x05: Spr029_KoopaKid_MortonRoyLudwig_State05_ActivateLevelEnd(k); break;
    default: break;
    }
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_01CE1E(uint8 k) {  // 01ce1e
  if (Sprite(k).table187b() == 1) {
    game_flags.layer1_horiz_scroll_level_setting() = 0;
    ++sprites.morton_and_roy_left_pillar_status();
    sprites.morton_and_roy_left_pillar_yposition() = 0;
    ++game_flags.sprites_locked();
    ++Sprite(k).table151c();
  } else if ((uint8)mirror.current_layer1_xpos() >= 0x7E) {
    ++Sprite(k).table151c();
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_01CE3E(uint8 k) {  // 01ce3e
  player.xspeed() = 0;
  UpdateNormalSpritePosition_Y(k);
  uint8 v1; v1 = Sprite(k).yspeed();
  if (sign8(v1 - 64))
    v1 += 3;
  Sprite(k).yspeed() = v1;
  if (Spr029_KoopaKid_MortonRoyLudwig_01D0C0(k) & 1) {
    ++Sprite(k).table151c();
    if (Sprite(k).table00c2() >= 2)
      Sprite(k).decrementing_table1540() = -1;
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_State02(uint8 k) {  // 01ce5f
  switch (Sprite(k).table00c2()) {
  case 0x00:
  case 0x01: Spr029_KoopaKid_MortonRoyLudwig_ProcessRoysAttacks(k); break;
  case 0x02: Spr029_KoopaKid_MortonRoyLudwig_ProcessLudwigsAttacks(k); break;
  default: break;
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_ProcessLudwigsAttacks(uint8 k) {  // 01ce6b
  uint8 v5;

  uint8 v1; v1 = Sprite(k).table1528();
  if (v1) {
    if (v1 == 1) {
      if (Sprite(k).decrementing_table1540() || (v5 = CheckPlayerPositionRelativeToSprite_Bank01_X(k), v5 != Sprite(k).xpos_hi())) {
        uint8 v6; v6 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
        if (Sprite(k).xspeed() != kSpr029_KoopaKid_MortonRoyLudwig_LudwigMaxXSpeed[v6])
          Sprite(k).xspeed() += kSprXXX_ParachutingEnemy_DATA_01D4E7[v6];
        UpdateNormalSpritePosition_X(k);
        Sprite(k).table1602() = kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CEB0[(counters.local_frames() >> 2) & 3];
      } else {
        ++Sprite(k).table1528();
        Sprite(k).table160e() = kSpr029_KoopaKid_MortonRoyLudwig_DATA_01CEB4[v5];
        Sprite(k).decrementing_table1540() = 48;
        Sprite(k).decrementing_table1558() = 96;
        Sprite(k).yspeed() = -40;
      }
    } else {
      if (v1 != 2) {
        Unreachable();
        return;
      }
      uint8 v8; v8 = Sprite(k).decrementing_table1540();
      if (v8) {
        if (v8 == 1) {
          Sprite(k).xspeed() = Sprite(k).table160e();
          AudioManager::PlaySfx3(8);
        }
        int8 v9; v9 = Sprite(k).xspeed();
        if (v9) {
          Sprite(k).xspeed() += (v9 < 0) ? 1 : -1;
        }
        return;
      }
      if (Spr029_KoopaKid_MortonRoyLudwig_01D0C0(k) && (Sprite(k).yspeed() & 0x80) == 0) {
        Sprite(k).xspeed() = Sprite(k).yspeed() = 0;
        Sprite(k).table1528() = 0;
        goto LABEL_14;
      }
      UpdateNormalSpritePosition_X(k);
      UpdateNormalSpritePosition_Y(k);
      if (!(counters.global_frames() & 1) && (int8)Sprite(k).yspeed() <= 111)
        ++Sprite(k).yspeed();
      if (Sprite(k).decrementing_table1558() || misc.m7_rotation()) {
        int8 v10; v10 = __CFSHL__(Sprite(k).xspeed(), 1) ? -4 : 4;
        misc.m7_rotation() = (misc.m7_rotation() + v10) & 0x1ff;
      }
      uint8 v13; v13 = 6;
      if ((int8)Sprite(k).yspeed() >= 8) {
        v13 = 5;
        if (Sprite(k).yspeed() >= 0x10)
          v13 = 2;
      }
      Sprite(k).table1602() = v13;
    }
  } else {
    misc.m7_rotation() = 0;
    uint8 v2; v2 = Sprite(k).decrementing_table1540();
    if (!v2) {
      ++Sprite(k).table1528();
LABEL_14:
      Sprite(k).decrementing_table1540() = -1;
      return;
    }
    int8 v3; v3 = 3;
    if ((v2 & 0x30) == 0)
      v3 = 4;
    uint8 v4; v4 = v3;
    if (Sprite(k).decrementing_table15ac())
      v4 = 5;
    Sprite(k).table1602() = v4;
    if ((Sprite(k).decrementing_table1540() & 0x3F) == 46) {
      Sprite(k).decrementing_table163e() = 48;
      Spr029_KoopaKid_MortonRoyLudwig_01D059(k);
    }
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_State03_Hurt(uint8 k) {  // 01cf7d
  UpdateNormalSpritePosition_Y(k);
  ++Sprite(k).yspeed();
  Spr029_KoopaKid_MortonRoyLudwig_01D0C0(k);
  uint8 v1; v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    if (v1 < 0x40) {
      if ((uint8)misc.m7_angle() != 32)
        LOBYTE(misc.m7_angle()) = misc.m7_angle() + 1;
      if (HIBYTE(misc.m7_angle()) != 32)
        --HIBYTE(misc.m7_angle());
      Sprite(k).table1602() = 7;
    } else if (v1 == 64) {
      if (++Sprite(k).table1626() >= 3)
        Spr029_KoopaKid_MortonRoyLudwig_01CFD0(k);
    } else {
      Sprite(k).table1602() = (counters.local_frames() & 4) != 0 ? 7 : 6;
    }
  } else {
    Sprite(k).table151c() = 2;
    if (Sprite(k).table00c2())
      Sprite(k).table164a() = 32;
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_01CFD0(uint8 k) {  // 01cfd0
  AudioManager::PlaySfx1(31);
  Sprite(k).table151c() = 4;
  Sprite(k).decrementing_table1540() = 19;
}

void Spr029_KoopaKid_MortonRoyLudwig_State04_Dying(uint8 k) {  // 01cfe0
  uint8 v1; v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    AddSprYPos(k, -1);
    --HIBYTE(misc.m7_angle());
    if ((v1 & 3) != 0)
      LOBYTE(misc.m7_angle()) = misc.m7_angle() - 1;
  } else {
    misc.m7_rotation() = (misc.m7_rotation() + 6) & 0x1ff;
    LOBYTE(misc.m7_angle()) = misc.m7_angle() + 1;
    ++HIBYTE(misc.m7_angle());
  }
  if (HIBYTE(misc.m7_angle()) >= 0xA0) {
    if (!Sprite(k).xoffscreen_flag()) {
      SmokeSprite(0).spriteid() = 1;
      SmokeSprite(0).xpos_lo() = Sprite(k).xpos_lo() - 8;
      SmokeSprite(0).ypos_lo() = Sprite(k).ypos_lo() + 8;
      SmokeSprite(0).timer() = 27;
    }
    Sprite(k).ypos_lo() = -48;
    UpdateMode7SpriteAnimations(k);
    ++Sprite(k).table151c();
    Sprite(k).decrementing_table1540() = 48;
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_State05_ActivateLevelEnd(uint8 k) {  // 01d043
  if (!Sprite(k).decrementing_table1540()) {
    ++misc.currently_active_boss_end_cutscene();
    --timers.end_level();
    AudioManager::PlayMusic(11);
    Sprite(k).current_status() = 0;
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_01D059(uint8 k) {  // 01d059
  AudioManager::PlaySfx3(23);
  uint8 j = 4;
  while (Sprite(j).current_status()) {
    if ((--j & 0x80) != 0) {
      j = FindFreeNormalSpriteSlot_HighPriority();
      if ((j & 0x80) != 0)
        return;
      break;
    }
  }
  Sprite(j).current_status() = 8;
  Sprite(j).spriteid() = 52;
  SetSprYPos(j, GetSprYPos(k) + 3);
  SetSprXPos(j, GetSprXPos(k) + (int8)kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D057[Sprite(k).table157c()]);
  InitializeNormalSpriteRAMTables(j);
  Sprite(j).table157c() = Sprite(k).table157c();
  Sprite(j).xspeed() = kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D0BE[Sprite(j).table157c()];
  Sprite(j).decrementing_table1540() = 48;
}

uint8 Spr029_KoopaKid_MortonRoyLudwig_01D0C0(uint8 k) {  // 01d0c0
  if ((Sprite(k).yspeed() & 0x80) != 0 || Sprite(k).ypos_hi())
    return 0;
  uint8 t; t = kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D0DE[(HIBYTE(misc.m7_angle()) >> 1) - 8];
  if (Sprite(k).ypos_lo() < t)
    return 0;
  Sprite(k).ypos_lo() = t;
  Sprite(k).yspeed() = 0;
  return 1;
}

void Spr029_KoopaKid_MortonRoyLudwig_ProcessRoysAttacks(uint8 k) {  // 01d116
  uint8 v1; v1 = Sprite(k).table1528();
  if (v1) {
    if (v1 == 1) {
      uint8 v14; v14 = Sprite(k).decrementing_table1540();
      if (v14) {
        if (v14 == 1) {
          Sprite(k).table1528() = 0;
          uint8 v15; v15 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
          Sprite(k).table157c() = v15;
          Sprite(k).table1594() = (2 * v15) ^ 2;
          Sprite(k).decrementing_table15ac() = 10;
        }
      } else {
        Sprite(k).table1602() = 6;
        UpdateNormalSpritePosition_Y(k);
        if (Sprite(k).yspeed() < 0x70)
          Sprite(k).yspeed() += 4;
        if (misc.m7_rotation())
          misc.m7_rotation() = (misc.m7_rotation() + 8) & 0x1ff;
        if (Spr029_KoopaKid_MortonRoyLudwig_01D0C0(k)) {
          timers.shake_layer1() = 32;
          if (!player.in_air_flag())
            timers.stun_player() = 40;
          AudioManager::PlaySfx3(9);
          Sprite(k).decrementing_table1540() = 40;
          misc.m7_rotation() = 0;
        }
      }
    } else {
      Unreachable();
    }
    return;
  }
  int8 v2; v2 = counters.local_frames() >> 1;
  if (Sprite(k).table1626() < 2)
    v2 = counters.local_frames() >> 2;
  uint8 v3; v3 = kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D142[v2 & 3];
  if (Sprite(k).decrementing_table15ac())
    v3 = 5;
  Sprite(k).table1602() = v3;
  uint8 v4; v4 = Sprite(k).table164a();
  if (v4) {
    if ((int8)Sprite(k).xpos_lo() >= 80) {
      --Sprite(k).table164a();
      if (!(v4 & 1)) {
        ++Sprite(k).table1534();
        --Sprite(k).table160e();
      }
    }
  }
  uint8 arr[8] = {
    Sprite(k).table1534(), Sprite(k).table1534(),
    Sprite(k).table160e(), Sprite(k).table160e(), Sprite(k).table160e(), Sprite(k).table160e(),
    Sprite(k).table1534(), Sprite(k).table1534(),
  };
  if ((uint8)(2 * misc.m7_rotation())) {
LABEL_34:;
    uint8 v12; v12 = Sprite(k).table157c();
    misc.m7_rotation() = (misc.m7_rotation() + PAIR16(kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D23B[v12], kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D239[v12])) & 0x1ff;
    return;
  }
  uint8 v5; v5 = Sprite(k).table1594();
  if (!(v5 & 1)) {
    uint8 v6; v6 = Sprite(k).xpos_lo();
    if (v5) {
      if (v6 < Sprite(k).table160e())
        goto LABEL_25;
    } else if (v6 >= Sprite(k).table1534()) {
      goto LABEL_25;
    }
    goto LABEL_33;
  }
  if (!Sprite(k).table157c())
    v5 += 4;
  Sprite(k).xpos_lo() = arr[v5];
  uint8 v7; v7 = Sprite(k).table1594();
  uint8 v8; v8 = Sprite(k).ypos_lo();
  if (v7 != 3) {
    if (v8 >= kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D13E[v7])
      goto LABEL_25;
    goto LABEL_33;
  }
  if (v8 >= kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D13E[3]) {
LABEL_33:
    Sprite(k).table1594() = (kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D23D[Sprite(k).table157c()] + Sprite(k).table1594()) & 3;
    goto LABEL_34;
  }
LABEL_25:;
  uint8 v9; v9 = Sprite(k).table1626();
  if (v9 >= 2)
    v9 = 2;
  uint8 v10; v10 = Sprite(k).table1594() + 4 * v9;
  Sprite(k).xspeed() = kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D122[v10];
  Sprite(k).yspeed() = kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D12E[v10];
  UpdateNormalSpritePosition_X(k);
  UpdateNormalSpritePosition_Y(k);
  uint8 v11; v11 = Sprite(k).table1594();
  if (!Sprite(k).table157c())
    v11 ^= 2;
  if (v11 == 2) {
    if ((uint8)(player.current_xpos() - GetSprXPos(k) + 16) < 0x20)
      ++Sprite(k).table1528();
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_01D2A8(uint8 k) {  // 01d2a8
  if (Sprite(k).table151c() < 3 && (Sprite(k).table187b() != 3 || Sprite(k).table1528() < 3)) {
    CollInfo ci;
    Hitbox::GetMarioClipping(&ci);
    Spr029_KoopaKid_MortonRoyLudwig_01D40B(k, &ci);
    if (Hitbox::CheckContactLegacy(&ci)) {
      if (!sprites.decrementing_table1fe2()[k]) {
        sprites.decrementing_table1fe2()[k] = 8;
        if (player.in_air_flag()) {
          if (Sprite(k).table1602() < 0x10 && Sprite(k).table1602() >= 6 || (uint8)(player.ypos() + 8) >= Sprite(k).ypos_lo()) {
            sub_1D31E(k);
          } else if (Sprite(k).table1594() & 1) {
            sub_1D334(k);
          } else if ((player.yspeed() & 0x80) == 0) {
            Spr029_KoopaKid_MortonRoyLudwig_01D351(k);
            player.yspeed() = -48;
            AudioManager::PlaySfx1(2);
            if (Sprite(k).table1602() < 0x1B) {
              uint8 v1; v1 = HIBYTE(misc.m7_angle()) >> 1;
              misc.m7_angle() = 0x2818;
              uint8 v2; v2 = kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D0DE[12] - kSpr029_KoopaKid_MortonRoyLudwig_DATA_01D0DE[v1 - 8];
              AddSprYPos(k, v2);
              Sprite(k).xspeed() = 0;
              Sprite(k).yspeed() = 0;
              Sprite(k).decrementing_table1540() = 0x80;
              Sprite(k).table151c() = 3;
              AudioManager::PlaySfx3(40);
            } else {
              Spr029_KoopaKid_MortonRoyLudwig_01D309(k);
            }
          }
        } else {
          DamagePlayer_Hurt();
        }
      }
    }
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_01D309(uint8 k) {  // 01d309
  player.xspeed() = sign8(Sprite(k).xpos_lo() - 8 - player.xpos()) ? 32 : -32;
}

void sub_1D31E(uint8 k) {  // 01d31e
  AudioManager::PlaySfx1(1);
  if ((player.yspeed() & 0x80) == 0) {
    Spr029_KoopaKid_MortonRoyLudwig_01D309(k);
    player.yspeed() = -48;
  } else {
    player.yspeed() = 16;
  }
}

void sub_1D334(uint8 k) {  // 01d334
  AudioManager::PlaySfx1(1);
  if ((player.yspeed() & 0x80) == 0) {
    player.xspeed() = ((Sprite(k).xpos_lo() & 0x80) != 0) ? -32 : 32;
    player.yspeed() = -80;
  } else {
    player.yspeed() = 32;
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_01D351(uint8 k) {  // 01d351
  uint16 xpos; xpos = GetSprXPos(k);
  uint16 ypos; ypos = GetSprYPos(k);
  SetSprXPos(k, xpos - 8);
  Sprite(k).ypos_lo() += 8;
  SpawnContactEffectFromAbove(k);
  SetSprXYPos(k, xpos, ypos);
}

void Spr029_KoopaKid_MortonRoyLudwig_01D3B1(uint8 k) {  // 01d3b1
  if (Sprite(k).table151c() < 3) {
    for (uint8 i = 10; i != 7; --i) {
      sprites.second_tracked_sprite_index() = i;
      if (ExtSprite(i).spriteid() == 5) {
        CollInfo ci;
        SetHiLo(&ci.r8, &ci.r0, PAIR16(ExtSprite(i).xpos_hi(), ExtSprite(i).xpos_lo()));
        SetHiLo(&ci.r9, &ci.r1, PAIR16(ExtSprite(i).ypos_hi(), ExtSprite(i).ypos_lo()));
        ci.r2 = 8;
        ci.r3 = 8;
        Spr029_KoopaKid_MortonRoyLudwig_01D40B(k, &ci);
        if (Hitbox::CheckContactLegacy(&ci)) {
          ExtSprite(i).spriteid() = 1;
          ExtSprite(i).decrementing_table176f() = 15;
          AudioManager::PlaySfx1(1);
          if (++Sprite(k).table1626() >= 0xC)
            Spr029_KoopaKid_MortonRoyLudwig_01CFD0(k);
        }
      }
    }
  }
}

void Spr029_KoopaKid_MortonRoyLudwig_01D40B(uint8 k, CollInfo *ci) {  // 01d40b
  SetHiLo(&ci->r10, &ci->r4, GetSprXPos(k) - 8);
  ci->r6 = 16;
  ci->r7 = 16;
  uint8 v2; v2 = (Sprite(k).table1602() >= 0x69) ? 19 : 8;
  SetHiLo(&ci->r11, &ci->r5, GetSprYPos(k) + v2);
}

void Spr034_LudwigFireball(uint8 k) {  // 01d44e
  if (!(player.freeze_player_flag() | game_flags.sprites_locked()) && Sprite(k).decrementing_table1540() < 0x10) {
    if (!Sprite(k).decrementing_table1540()) {
      SetNormalSpriteAnimationFrame(k);
      SetNormalSpriteAnimationFrame(k);
      CheckPlayerToNormalSpriteCollision(k);
    }
    UpdateNormalSpritePosition_X(k);
    uint16 r0w = GetSprXPos(k) + 32;
    if (r0w >= 0x230)
      Sprite(k).current_status() = 0;
  }
  GetDrawInfoRes drt;
  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r3; r3 = 2 * Sprite(k).table1602();
  uint8 r2; r2 = 2 * Sprite(k).table157c();
  uint8 v2; v2 = kSpr034_LudwigFireball_OAMIndexes[k];
  Sprite(k).oamindex() = v2;
  uint8 v3; v3 = v2;
  int8 v4; v4 = Sprite(k).decrementing_table1540() < 8;
  uint8 v9;
  do {
    v9 = v4;
    int8 v8; v8 = v4;
    uint8 v5; v5 = r2 + v4;
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v3);
    oam[64].xpos = kSpr034_LudwigFireball_XDisp[v5] + drt.x;
    uint8 v7; v7 = ((counters.local_frames() & 2) != 0) ? 0x80 : 0;
    oam[64].flags = kSpr034_LudwigFireball_Prop[v5] | v7;
    oam[64].ypos = drt.y + 2;
    oam[64].charnum = kSpr034_LudwigFireball_Tiles[(uint8)(r3 + v8)];
    v3 += 4;
    v4 = v9 - 1;
  } while (v4 >= 0);
  FinishOAMWrite(k, 2, 1);
}

void Spr03F_ParachuteGoomba(uint8 k) {  // 01d4fb
  if (Sprite(k).current_status() != 8)
    goto LABEL_25;
  if (!game_flags.sprites_locked() && !Sprite(k).decrementing_table1540()) {
    if (counters.global_frames() & 1)
      AddSprYPos(k, 1);
    if (!Sprite(k).table151c()) {
      if (counters.global_frames() & 1) {
        uint8 v2; v2 = Sprite(k).table00c2() & 1;
        uint8 v3; v3 = kSprXXX_ParachutingEnemy_DATA_01D4E7[v2] + Sprite(k).table1570();
        Sprite(k).table1570() = v3;
        if (v3 == kSprXXX_ParachutingEnemy_DATA_01D4E9[v2])
          ++Sprite(k).table00c2();
      }
      uint8 v17; v17 = Sprite(k).xspeed();
      uint8 v4; v4 = kSprXXX_ParachutingEnemy_DATA_01D4EB[Sprite(k).table1570()];
      if (Sprite(k).table00c2() & 1)
        v4 = -v4;
      Sprite(k).xspeed() += v4;
      UpdateNormalSpritePosition_X(k);
      Sprite(k).xspeed() = v17;
    }
  }
  SubOffscreen_Bank01_Entry1(k);
  misc.scratch7e185e() = 0;
  uint8 v5; v5 = -16;
  uint8 v6; v6 = Sprite(k).decrementing_table1540();
  if (v6) {
    misc.scratch7e185e() = (v6 >> 1) ^ 0xF;
    v5 = misc.scratch7e185e() - 16;
  }
  uint16 old_y; old_y = GetSprYPos(k);
  SetSprYPos(k, old_y + (0xff00 | v5));
  uint8 v14; v14 = Sprite(k).table15f6();
  Sprite(k).table15f6() = v14 & 0xF1 | 6;
  uint8 v7; v7 = Sprite(k).table1570();
  Sprite(k).table1602() = kSprXXX_ParachutingEnemy_DATA_01D55E[v7];
  Sprite(k).table157c() = kSprXXX_ParachutingEnemy_DATA_01D56E[v7];
  GenericGFXRtDraw1Tile16x16(k);
  Sprite(k).table15f6() = v14;
  Sprite(k).oamindex() += 4;
  uint16 old_x; old_x = GetSprXPos(k);
  uint8 v8; v8 = Sprite(k).table1570();
  AddSprXPos(k, PAIR16(kSprXXX_ParachutingEnemy_DATA_01D58E[v8], kSprXXX_ParachutingEnemy_DATA_01D57E[v8]));
  AddSprYPos(k, (int8)(kSprXXX_ParachutingEnemy_DATA_01D59E[v8] - misc.scratch7e185e()));
  uint8 v11; v11 = Sprite(k).table1602() - 12;
  if (Sprite(k).table1602() == 13)
    v11 += Sprite(k).table157c();
  Sprite(k).table1602() = v11;
  if (Sprite(k).decrementing_table1540())
    Sprite(k).table1602() = 0;
  GenericGFXRtDraw4Tiles8x8Square(k, kSprXXX_ParachutingEnemy_DATA_01D5B0[Sprite(k).table1602()]);
  CheckPlayerAndNormalSpriteCollisions(k);
  uint8 v12; v12 = Sprite(k).decrementing_table1540();
  if (v12) {
    if (v12 == 1) {
      Sprite(k).yspeed() = 0;
      SetSprYPos(k, old_y);
      Sprite(k).decrementing_table1540() = 0x80;
LABEL_25:
      Sprite(k).spriteid() = kSprXXX_ParachutingEnemy_DATA_01D5AE[(uint8)(Sprite(k).spriteid() - 63)];
      InitializeNormalSpriteRAMTables_YXPPCCCTAndPropertyTables(k);
      return;
    }
    HandleNormalSpriteLevelCollision(k);
    if (CheckNormalSpriteLevelColl_Floor(k))
      SetNormalSpriteYSpeedBasedOnSlope(k);
    UpdateNormalSpritePosition_Y(k);
    ++Sprite(k).yspeed();
  } else if ((counters.global_frames() ^ k) & 1) {
    HandleNormalSpriteLevelCollision(k);
    if (CheckNormalSpriteLevelColl_Wall(k)) {
      Sprite(k).table151c() = 1;
      Sprite(k).table1570() = 7;
    }
    if (CheckNormalSpriteLevelColl_Floor(k))
      Sprite(k).decrementing_table1540() = 32;
  }
  SetSprXPos(k, old_x);
  SetSprYPos(k, old_y);
}

void SprXXX_ParachutingEnemy_Return(uint8 k) {  // 01d6c3
  ;
}

void SprXXX_LineGuided_Init_LineGuideRopeEntry(uint8 k) {  // 01d6c4
  if (k >= 6 && sprites.sprite_memory_setting())
    ++Sprite(k).property_bits1662();
  ++Sprite(k).decrementing_table1540();
  SprXXX_LineGuided_LineFuzzyPlats(k);
  SprXXX_LineGuided_LineFuzzyPlats(k);
  ++Sprite(k).table1626();
}

void SprXXX_LineGuided_Init_CheckerboardLineGuidePlatformEntry(uint8 k) {  // 01d6d2
  bool v1; v1 = (Sprite(k).xpos_lo() & 0x10) == 0x10;
  Sprite(k).table1602() = Sprite(k).xpos_lo() & 0x10 ^ 0x10;
  if (!v1)
    ++Sprite(k).property_bits1662();
  ++Sprite(k).decrementing_table1540();
  SprXXX_LineGuided_LineFuzzyPlats(k);
  SprXXX_LineGuided_LineFuzzyPlats(k);
  ++Sprite(k).table1626();
}

void SprXXX_LineGuided_Init_ChainsawEntry(uint8 k) {  // 01d6ed
  ++Sprite(k).table187b();
  if ((Sprite(k).xpos_lo() & 0x10) != 0) {
    ++Sprite(k).table157c();
    Sprite(k).xpos_lo() += 15;
  } else {
    AddSprXPos(k, -0x140);
  }
  SprXXX_LineGuided_Init_BrownLineGuidePlatformEntry(k);
}

void SprXXX_LineGuided_Init_BrownLineGuidePlatformEntry(uint8 k) {  // 01d711
  Sprite(k).decrementing_table1540() = 2;
}

void SprXXX_LineGuided_ChainsawEntry(uint8 k) {  // 01d719
  uint8 r2; r2 = counters.local_frames() ^ (4 * k);
  if (!(game_flags.sprites_locked() | r2 & 7)) {
    uint8 r0; r0 = kSprXXX_LineGuided_DATA_01D717[(r2 & 8) != 0];
    uint8 r1; r1 = -14;
    SpawnNormalSpriteTurnAroundSmoke_Entry2(k, r0, r1);
  }
  SprXXX_LineGuided_LineGuideGrinderEntry(k);
}

void SprXXX_LineGuided_LineGuideGrinderEntry(uint8 k) {  // 01d73a
  if (!(game_flags.sprites_locked() | Sprite(k).table1626() | counters.global_frames() & 7))
    AudioManager::PlaySfx2(4);
  SprXXX_LineGuided_LineFuzzyPlats(k);
}

void SprXXX_LineGuided_LineFuzzyPlats(uint8 k) {  // 01d74a
  uint8 v1; v1 = Sprite(k).spriteid();
  if (v1 == 100) {
    SprXXX_LineGuided_01DC54(k);
    uint8 v17; v17 = Sprite(k).xpos_lo();
    uint8 v14; v14 = Sprite(k).ypos_lo();
    SprXXX_LineGuided_01D74D(k);
    misc.scratch7e185e() = Sprite(k).ypos_lo() - v14;
    misc.scratch7e18b6() = Sprite(k).xpos_lo() - v17;
    if ((player.blocked_flags() & 3) != 0)
      return;
    if (!(CheckPlayerToNormalSpriteColl_01A80F(k) & 1))
      goto LABEL_13;
    if (Sprite(k).current_status()) {
      if (player.riding_yoshi_flag() | player.carrying_something_flag1()) {
LABEL_13:
        if (Sprite(k).decrementing_table163e()) {
          Sprite(k).decrementing_table163e() = 0;
          game_flags.player_climb_on_air() = 0;
        }
        return;
      }
      Sprite(k).decrementing_table163e() = 3;
      if (Sprite(k).decrementing_table154c())
        return;
      if (!game_flags.player_climb_on_air()) {
        if ((io.controller_hold1() & 8) == 0)
          return;
        game_flags.player_climb_on_air() = io.controller_hold1() & 8;
      }
      if ((io.controller_press1() & 0x80) == 0) {
LABEL_25:
        player.ypos() += (int8)misc.scratch7e185e();
        if (sign16(player.ypos() - GetSprYPos(k)))
          ++player.ypos();
        SprXXX_LineGuided_01DA90(misc.scratch7e18b6());
        int8 v4; v4 = Sprite(k).xpos_lo() - 8 - player.xpos();
        if (v4)
          SprXXX_LineGuided_01DA90(v4 >= 0 ? 1 : -1);
        if (Sprite(k).table1626()) {
          Sprite(k).table1626() = 0;
          Sprite(k).decrementing_table1540() = 0;
        }
        return;
      }
      player.yspeed() = -80;
    }
    game_flags.player_climb_on_air() = 0;
    Sprite(k).decrementing_table154c() = 16;
    goto LABEL_25;
  }
  if (v1 >= 0x65) {
    if (v1 == 104) {
      SprXXX_LineGuided_01DBD4(k);
    } else {
      if (v1 != 103) {
        CheckPlayerToNormalSpriteCollision(k);
        SprXXX_LineGuided_ChainsawDraw(k);
        goto LABEL_9;
      }
      SprXXX_LineGuided_01DC0B(k);
    }
    CheckPlayerToNormalSpriteCollision(k);
LABEL_9:
    SprXXX_LineGuided_01D74D(k);
    return;
  }
  uint8 r0; r0 = Sprite(k).table1602() ? 40 : 24;
  uint16 old_x; old_x = GetSprXPos(k);
  uint16 old_y; old_y = GetSprYPos(k);
  AddSprXYPos(k, -r0, -8);
  NormalSpritePlatformGFXRt_DrawFlatPlatform(k);
  SetSprXPos(k, old_x);
  SetSprYPos(k, old_y);
  uint8 v19; v19 = Sprite(k).xpos_lo();
  SprXXX_LineGuided_01D74D(k);
  int8 v7; v7 = v19 - Sprite(k).xpos_lo();
  uint8 v20; v20 = Sprite(k).table1528();
  Sprite(k).table1528() = -v7;
  old_x = GetSprXPos(k), old_y = GetSprYPos(k);
  r0 = Sprite(k).table1602() ? 40 : 24;
  AddSprXYPos(k, -r0, -8);
  if (SolidSpriteBlock(k)) {
    if (Sprite(k).table1626()) {
      Sprite(k).table1626() = 0;
      Sprite(k).decrementing_table1540() = 0;
    }
  }
  SetSprXPos(k, old_x);
  SetSprYPos(k, old_y);
  Sprite(k).table1528() = v20;
}

void SprXXX_LineGuided_01D74D(uint8 k) {  // 01d74d
  SubOffscreen_Bank01_Entry2(k);
  if (Sprite(k).decrementing_table1540() || !(Sprite(k).table1626() | game_flags.sprites_locked()))
    switch (Sprite(k).table00c2()) {
    case 0x00: SprXXX_LineGuided_State00_AtEndOfTile(k); break;
    case 0x01: SprXXX_LineGuided_State01_OnLineGuide(k); break;
    case 0x02: SprXXX_LineGuided_State02_Falling(k); break;
    default: break;
    }
}

void SprXXX_LineGuided_State01_OnLineGuide(uint8 k) {  // 01d768
  if (!game_flags.sprites_locked()) {
    if (Sprite(k).table157c()) {
      SprXXX_LineGuided_01D7B0(k, Sprite(k).table1570() - 1);
      bool v1; v1 = Sprite(k).table1570()-- == 1;
      if (v1 || Sprite(k).table187b() && counters.global_frames() & 1 && (v1 = Sprite(k).table1570() == 1, --Sprite(k).table1570(), v1))
        Sprite(k).table00c2() = 0;
    } else {
      SprXXX_LineGuided_01D7B0(k, Sprite(k).table1534());
      ++Sprite(k).table1534();
      if (Sprite(k).table187b() && counters.global_frames() & 1)
        ++Sprite(k).table1534();
      if (Sprite(k).table1534() >= Sprite(k).table1570())
        Sprite(k).table00c2() = 0;
    }
  }
}

void SprXXX_LineGuided_01D7B0(uint8 k, uint8 j) {  // 01d7b0
  uint16 t; t = PAIR16(Sprite(k).table1528(), Sprite(k).table151c()) - 0xF9DB;
  uint8 tt = kLineGuideSpeedTableData[t + j];
  uint8 r6; r6 = tt & 0xF;
  uint8 r7; r7 = tt >> 4;
  Sprite(k).ypos_lo() = r7 + (Sprite(k).ypos_lo() & 0xF0);
  Sprite(k).xpos_lo() = r6 + (Sprite(k).xpos_lo() & 0xF0);
}

static const uint8 kLineGuideSpeedTable_PtrsLo[32] = { 0xdb, 0xf0, 0x5, 0x1a, 0x2f, 0x3b, 0x4b, 0x5b, 0x6b, 0x7b, 0x87, 0x93, 0xa3, 0xb3, 0xc3, 0xd3, 0xdf, 0xf4, 0x9, 0x19, 0x29, 0x39, 0x49, 0x59, 0x69, 0x79, 0x89, 0x99, 0xa9, 0xb9, 0xc9, 0xde,  };
static const uint8 kLineGuideSpeedTable_PtrsHi[32] = { 0xf9, 0xf9, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb, 0xfb,  };

void SprXXX_LineGuided_State00_AtEndOfTile(uint8 k) {  // 01d7f4
  uint8 r4, r5;
  uint8 v1; v1 = 3;
  int r8 = -1, r10 = -1;
  r8 = GetSprYPos(k);
  r10 = GetSprXPos(k);
  do {
    sprites.second_tracked_sprite_index() = v1;
    uint16 r2w = GetSprXPos(k) + PAIR16(kSprXXX_LineGuided_DATA_01D7E5[v1], kSprXXX_LineGuided_DATA_01D7E1[v1]);
    uint16 r0w = GetSprYPos(k) + PAIR16(kSprXXX_LineGuided_DATA_01D7ED[v1], kSprXXX_LineGuided_DATA_01D7E9[v1]);
    if (Sprite(k).decrementing_table1540() || (r4 = r0w & 0xF0, (Sprite(k).ypos_lo() & 0xF0) != (r0w & 0xF0)) ||
        (r5 = r2w & 0xF0, (Sprite(k).xpos_lo() & 0xF0) != (r2w & 0xF0))) {
      if (SprXXX_LineGuided_01D94D(r0w, r2w))
        goto LABEL_22;
      if (level.currently_processed_map16_tile_lo() == 0x94) {
        if (game_flags.on_off_switch())
          goto LABEL_13;
      } else if (level.currently_processed_map16_tile_lo() == 0x95 && !game_flags.on_off_switch()) {
        goto LABEL_13;
      }
      if (level.currently_processed_map16_tile_lo() < 0x76 || level.currently_processed_map16_tile_lo() >= 0x9A)
        goto LABEL_13;
      uint8 v7; v7 = level.currently_processed_map16_tile_lo() - 118;
      if (level.currently_processed_map16_tile_lo() >= 0x96) {
LABEL_22:
        v7 = Sprite(k).table160e();
      } else {
        SetSprYPos(k, r0w);
        SetSprXPos(k, r2w);
      }
      Sprite(k).table151c() = kLineGuideSpeedTable_PtrsLo[v7];
      Sprite(k).table1528() = kLineGuideSpeedTable_PtrsHi[v7];
      Sprite(k).table1570() = kSprXXX_LineGuided_DATA_01DCD1[v7];
      Sprite(k).table1534() = 0;
      Sprite(k).table160e() = v7;
      if (Sprite(k).decrementing_table1540()) {
        Sprite(k).table00c2() = 1;
        return;
      }
      Sprite(k).table157c() = 0;
      uint8 v8;
      if (kSprXXX_LineGuided_DATA_01DCF1[v7]) {
        v8 = Sprite(k).ypos_lo() ^ ((kSprXXX_LineGuided_DATA_01DCF1[v7] == 1) ? 0xf : 0);
      } else {
        v8 = Sprite(k).xpos_lo();
      }
      if ((v8 & 0xF) >= 0xA && Sprite(k).table00c2() != 2)
        Sprite(k).table157c() = 1;
      uint8 r12; r12 = Sprite(k).ypos_lo();
      uint8 r13; r13 = Sprite(k).xpos_lo();
      SprXXX_LineGuided_State01_OnLineGuide(k);
      if ((uint8)(r12 - Sprite(k).ypos_lo() + 8) < 0x10 && (uint8)(r13 - Sprite(k).xpos_lo() + 8) < 0x10) {
        Sprite(k).table00c2() = 1;
        return;
      }
      SetSprYPos(k, r8);
      SetSprXPos(k, r10);
    }
LABEL_13:
    v1 = sprites.second_tracked_sprite_index() - 1;
  } while ((int8)(sprites.second_tracked_sprite_index() - 1) >= 0);
  if (Sprite(k).table00c2() != 2) {
    Sprite(k).table00c2() = 2;
    uint8 v5; v5 = Sprite(k).table160e();
    if (Sprite(k).table157c())
      v5 += 32;
    int8 v6; v6 = kSprXXX_LineGuided_DATA_01DD11[v5];
    if (v6 < 0)
      v6 *= 2;
    Sprite(k).yspeed() = 2 * v6;
    Sprite(k).xspeed() = 2 * kSprXXX_LineGuided_DATA_01DD51[v5];
    Sprite(k).decrementing_table1540() = 16;
  }
}

uint8 SprXXX_LineGuided_01D94D(uint16 r0w, uint16 r2w) {  // 01d94d
  uint8 r2; r2 = r2w;
  uint8 r3; r3 = r2w >> 8;
  uint8 v4; v4 = r2 >> 4;
  uint8 v3; v3 = r0w & 0xF0 | (r2 >> 4);
  uint16 r5;
  if ((misc.level_layout_flags() & 1) != 0) {
    r5 = GetLevelLayoutPtr_Vertical(r0w >> 8) + PAIR16(r2w >> 8, v3);
  } else {
    r5 = GetLevelLayoutPtr_Horizontal(r2w >> 8) + PAIR16(r0w >> 8, v3);
  }
  level.currently_processed_map16_tile_lo() = g_ram[r5];
  return kSprXXX_LineGuided_DATA_018000[v4 & 7] & g_ram[r5 + 0x10000];
}

void SprXXX_LineGuided_01DA90(uint8 a) {  // 01da90
  player.xpos() += (int8)a;
}

void SprXXX_LineGuided_State02_Falling(uint8 k) {  // 01db44
  if (!game_flags.sprites_locked()) {
    HandleNormalSpriteGravity(k);
    if (!Sprite(k).decrementing_table1540() && !sign8(Sprite(k).yspeed() - 32))
      SprXXX_LineGuided_State00_AtEndOfTile(k);
  }
}

void Spr0B4_NonLineGuideGrinder(uint8 k) {  // 01db5c
  Spr0B4_NonLineGuideGrinder_Draw(k);
  if (Sprite(k).current_status() == 8 && !game_flags.sprites_locked()) {
    if ((counters.global_frames() & 3) == 0)
      AudioManager::PlaySfx2(4);
    SubOffscreen_Bank01_Entry1(k);
    CheckPlayerToNormalSpriteCollision(k);
    Sprite(k).xspeed() = kSpr0B4_NonLineGuideGrinder_XSpeed[Sprite(k).table157c()];
    HandleNormalSpriteGravity(k);
    if (CheckNormalSpriteLevelColl_Floor(k))
      Sprite(k).yspeed() = 0;
    if (CheckNormalSpriteLevelColl_Wall(k))
      ChangeNormalSpriteDirection(k);
  }
}

void Spr0B4_NonLineGuideGrinder_Draw(uint8 k) {  // 01dba2
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  for (uint8 i = 3; (i & 0x80) == 0; --i) {
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSpr0B4_NonLineGuideGrinder_XDisp[i] + drt.x;
    oam[64].ypos = kSpr0B4_NonLineGuideGrinder_YDisp[i] + drt.y;
    oam[64].charnum = counters.local_frames() & 2 | 0x6C;
    oam[64].flags = kSpr0B4_NonLineGuideGrinder_Prop[i];
    drt.idx += 4;
  }
  FinishOAMWrite(k, 2, 3);
}

void SprXXX_LineGuided_01DBD4(uint8 k) {  // 01dbd4
  GenericGFXRtDraw1Tile16x16(k);
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  oam[64].xpos -= 8;
  oam[64].ypos -= 8;
  bool v2; v2 = (counters.local_frames() & 4) != 0;
  oam[64].charnum = -56;
  oam[64].flags = sprites.tile_priority() | kSprXXX_LineGuided_DATA_01DC09[v2];
  FinishOAMWrite(k, 2, 0);
}

void SprXXX_LineGuided_01DC0B(uint8 k) {  // 01dc0b
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  for (uint8 i = 3; (i & 0x80) == 0; --i) {
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSprXXX_LineGuided_DATA_01DC3B[i] + drt.x;
    oam[64].ypos = kSprXXX_LineGuided_DATA_01DC3F[i] + drt.y;
    oam[64].charnum = counters.local_frames() & 2 | 0x6C;
    oam[64].flags = kSprXXX_LineGuided_DATA_01DC43[i];
    drt.idx += 4;
  }
  FinishOAMWrite(k, 2, 3);
}

void SprXXX_LineGuided_01DC54(uint8 k) {  // 01dc54
  GetDrawInfoRes drt; 
  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  drt.x -= 8;
  drt.y -= 8;
  uint8 r2; r2 = ((uint8)(counters.local_frames() ^ (4 * k)) >> 3) & 3;
  uint8 v1; v1 = 5;
  if (k >= 6 && sprites.sprite_memory_setting())
    v1 = 9;
  uint8 r3; r3 = v1;
  uint8 v2; v2 = Sprite(k).oamindex();
  uint8 v3; v3 = 0;
  do {
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v2);
    oam[64].xpos = drt.x;
    uint8 v5; v5 = drt.y;
    oam[64].ypos = drt.y;
    drt.y = v5 + 16;
    oam[64].charnum = v3 ? kSprXXX_LineGuided_LineGuideRopeTiles[v3] : kSprXXX_LineGuided_RopeMotorTiles[r2];
    oam[64].flags = v3 ? 49 : 55;
    v2 += 4;
  } while (++v3 != r3);
  get_OamEnt(oam_state.buf(), v2)[63].charnum = -34;
  uint8 v8; v8 = (sprites.current_slotid() >= 6 && sprites.sprite_memory_setting()) ? 8 : 4;
  FinishOAMWrite(sprites.current_slotid(), 2, v8);
}

void Spr082_BonusGame_Init(uint8 k) {  // 01ddac
  if (game_flags.disable_bonus_game_sprite()) {
    Sprite(k).current_status() = 0;
  } else {
    uint8 v1; v1 = 9;
    do {
      Sprite(v1).current_status() = 8;
      Sprite(v1).spriteid() = -126;
      SetSprXYPos(v1, kSpr082_BonusGame_Init_DATA_01DD90[v1 - 1], 
        (int8)kSpr082_BonusGame_Init_DATA_01DD99[v1 - 1] + 256);
      InitializeNormalSpriteRAMTables(v1);
      Sprite(v1).table157c() = kSpr082_BonusGame_Init_DATA_01DDA2[v1 - 1];
      Sprite(v1).table1570() = (counters.global_frames() + v1) & 7;
      --v1;
    } while (v1);
    sprites.bonus_game_is_over_flag() = 0;
    counters.number_of_bonus_game1ups_to_spawn() = 0;
    Sprite(9).table1570() = kSpr082_BonusGame_DATA_01DE21[(counters.local_frames() + (counters.global_frames() ^ GetRand())) & 7];
    Sprite(9).table00c2() = 1;
    ++game_flags.disable_bonus_game_sprite();
  }
}

void Spr082_BonusGame(uint8 k) {  // 01de2a
  Sprite(k).xoffscreen_flag() = 0;
  if (k == 1)
    Spr082_BonusGame_Spawn1ups();
  Spr082_BonusGame_01DF19(k);
  if (!game_flags.sprites_locked() && !sprites.bonus_game_is_over_flag()) {
    if (!Sprite(k).table00c2()) {
      if ((counters.local_frames() & 3) == 0 && ++Sprite(k).table1570() == 9)
        Sprite(k).table1570() = 0;
      if (CheckPlayerToNormalSpriteCollision(k) & 1 && (player.yspeed() & 0x80) != 0) {
        int8 v1; v1 = -12;
        if (player.current_power_up())
          v1 = 0;
        if ((uint8)(Sprite(k).ypos_lo() + v1 - mirror.current_layer1_ypos()) < (uint8)player.on_screen_pos_y()) {
          player.yspeed() = 16;
          AudioManager::PlaySfx1(11);
          ++Sprite(k).table00c2();
          Sprite(k).table1570() = kSpr082_BonusGame_DATA_01DE21[Sprite(k).table1570()];
          Sprite(k).decrementing_table1540() = 16;
        }
      }
    }
    uint8 v2; v2 = Sprite(k).table157c();
    if ((v2 & 0x80) == 0) {
      if (Sprite(k).xpos_lo() == kSpr082_BonusGame_DATA_01DE19[v2] && Sprite(k).ypos_lo() == kSpr082_BonusGame_DATA_01DE1D[v2]) {
        uint8 v3; v3 = 9;
        while (Sprite(v3).table00c2()) {
          Sprite(v3).ypos_lo() = (Sprite(v3).ypos_lo() + 4) & 0xF8;
          Sprite(v3).xpos_lo() = (Sprite(v3).xpos_lo() + 4) & 0xF8;
          if (!--v3) {
            ++sprites.bonus_game_is_over_flag();
            Spr082_BonusGame_01DFD9();
            return;
          }
        }
        v2 = (Sprite(k).table157c() + 1) & 3;
        Sprite(k).table157c() = v2;
      }
      Sprite(k).xspeed() = kSpr082_BonusGame_DATA_01DE11[v2];
      Sprite(k).yspeed() = kSpr082_BonusGame_DATA_01DE15[v2];
      UpdateNormalSpritePosition_X(k);
      UpdateNormalSpritePosition_Y(k);
    }
  }
}

void Spr082_BonusGame_01DF19(uint8 k) {  // 01df19
  uint8 r0; r0 = kSpr082_BonusGame_DATA_01DF10[Sprite(k).decrementing_table1540() >> 1];
  uint8 v1; v1 = Sprite(k).oamindex();
  int8 v2; v2 = Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v1);
  oam[68].xpos = v2;
  oam[64].xpos = v2;
  oam[66].xpos = v2;
  v2 += 8;
  oam[65].xpos = v2;
  oam[67].xpos = v2;
  uint8 t4 = Sprite(k).decrementing_table154c();
  uint8 t5 = t4 ? (t4 & 0x10) != 0 : 0;

  int8 v4; v4 = Sprite(k).ypos_lo() - r0 - mirror.current_layer1_ypos();
  oam[68].ypos = v4;
  if (!t5) {
    oam[64].ypos = v4;
    oam[65].ypos = v4;
    int8 v5; v5 = v4 + 8;
    oam[66].ypos = v5;
    oam[67].ypos = v5;
  }
  uint8 v8; v8 = Sprite(k).table1570();
  oam[64].charnum = kSpr082_BonusGame_DATA_01DEE3[(uint8)(4 * v8)];
  oam[65].charnum = kSpr082_BonusGame_DATA_01DEE3[(uint8)(4 * v8) + 1];
  oam[66].charnum = kSpr082_BonusGame_DATA_01DEE3[(uint8)(4 * v8) + 2];
  oam[67].charnum = kSpr082_BonusGame_DATA_01DEE3[(uint8)(4 * v8) + 3];
  oam[68].charnum = -28;
  int8 v6; v6 = kSpr082_BonusGame_DATA_01DF07[v8] | sprites.tile_priority();
  oam[64].flags = v6;
  oam[65].flags = v6;
  oam[66].flags = v6;
  oam[67].flags = v6;
  oam[68].flags = v6 | 1;
  uint8 v7; v7 = v1 >> 2;
  sprites.oamtile_size_buffer()[v7 + 64] = 0;
  sprites.oamtile_size_buffer()[v7 + 65] = 0;
  sprites.oamtile_size_buffer()[v7 + 66] = 0;
  sprites.oamtile_size_buffer()[v7 + 67] = 0;
  sprites.oamtile_size_buffer()[v7 + 68] = 2;
}

void Spr082_BonusGame_01DFD9() {  // 01dfd9
  uint8 arr7[3], arr4[3];
  uint8 r0; r0 = 7;
  do {
    for (uint8 i = 2; (i & 0x80) == 0; --i) {
      uint8 r1; r1 = i;
      uint8 v1; v1 = kSpr082_BonusGame_DATA_01DFC1[(uint8)(i + 3 * r0)];
      uint8 r2; r2 = kSpr082_BonusGame_Init_DATA_01DD99[v1];
      uint8 r3; r3 = kSpr082_BonusGame_Init_DATA_01DD90[v1];
      uint8 j;
      for (j = 9; j != 1; --j) {
        if (Sprite(j).ypos_lo() == r2 && Sprite(j).xpos_lo() == r3)
          break;
      }
      arr4[i] = Sprite(j).table1570();
      arr7[i] = j;
    }
    if (arr4[0] == arr4[1] && arr4[0] == arr4[2]) {
      ++counters.number_of_bonus_game1ups_to_spawn();
      Sprite(arr7[0]).decrementing_table154c() = 112;
      Sprite(arr7[1]).decrementing_table154c() = 112;
      Sprite(arr7[2]).decrementing_table154c() = 112;
    }
    --r0;
  } while ((r0 & 0x80) == 0);
  uint8 v3; v3 = 41;
  counters.remaining_bonus_game1ups() = counters.number_of_bonus_game1ups_to_spawn();
  if (!counters.number_of_bonus_game1ups_to_spawn()) {
    timers.bonus_game_end() = 88;
    v3 = 42;
  }
  AudioManager::PlaySfx3(v3);
}

void Spr033_Podoboo_Init(uint8 k) {  // 01e050
  SetHiLo(&Sprite(k).table151c(), &Sprite(k).table1528(), GetSprYPos(k));
  do {
    AddSprYPos(k, 16);
    HandleNormalSpriteLevelCollision(k);
  } while (!Sprite(k).table164a());
  Spr033_Podoboo_01E0E2(k);
  Sprite(k).decrementing_table1540() = 32;
}

void Spr033_Podoboo(uint8 k) {  // 01e093
  Sprite(k).table15d0() = 0;
  uint8 v1; v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    Sprite(k).table15d0() = v1;
    if (v1 == 1)
      AudioManager::PlaySfx3(39);
  } else {
    if (!game_flags.sprites_locked()) {
      CheckPlayerToNormalSpriteCollision(k);
      SetNormalSpriteAnimationFrame(k);
      SetNormalSpriteAnimationFrame(k);
      uint8 v2; v2 = Sprite(k).table15f6() & 0x7F;
      if ((Sprite(k).yspeed() & 0x80) == 0) {
        Sprite(k).table1602() += 2;
        v2 |= 0x80;
      }
      Sprite(k).table15f6() = v2;
      HandleNormalSpriteLevelCollision(k);
      if (Sprite(k).table164a() && (Sprite(k).yspeed() & 0x80) == 0) {
        Sprite(k).decrementing_table1540() = (GetRand() & 0x3F) + 96;
        Spr033_Podoboo_01E0E2(k);
        return;
      }
      UpdateNormalSpritePosition_Y(k);
      if (!(Sprite(k).table00c2() | counters.local_frames() & 7))
        Spr033_Podoboo_SpawnPodobooFire(k);
      if (!Sprite(k).decrementing_table1564()) {
        int8 v3; v3 = Sprite(k).yspeed();
        if (v3 < 0 || (uint8)v3 < kSpr033_Podoboo_DATA_01E091[Sprite(k).table00c2()])
          Sprite(k).yspeed() = v3 + 2;
      }
      SubOffscreen_Bank01_Entry1(k);
    }
    if (Sprite(k).table00c2()) {
      if (!game_flags.sprites_locked()) {
        if ((Sprite(k).table1588() & 4) != 0) {
          Sprite(k).yspeed() = 0;
          uint8 v4; v4 = Sprite(k).decrementing_table1558();
          if (v4) {
            if (v4 == 1) {
              SprStatus02_Dead_SetNorSprStatus04(k);
              return;
            }
          } else {
            Sprite(k).decrementing_table1558() = 0x80;
          }
        } else {
          Sprite(k).xspeed() = (((counters.global_frames() + 4 * k) & 4) != 0) ? 16 : -16;
          UpdateNormalSpritePosition_X(k);
        }
      }
      if (Sprite(k).ypos_lo() >= 0xF0)
        Sprite(k).current_status() = 0;
      GenericGFXRtDraw1Tile16x16(k);
      uint8 v6; v6 = Sprite(k).oamindex();
      uint8 v7; v7 = ((uint8)(sprites.current_slotid() + ((uint8)(counters.local_frames() & 0xC) >> 1)) >> 1) & 3;
      OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v6);
      oam[64].charnum = kSpr033_Podoboo_BowserFlameTiles[v7];
      oam[64].flags = sprites.tile_priority() | kSpr033_Podoboo_BowserFlameProp[v7];
    } else {
      GenericGFXRtDraw4Tiles8x8Square(k, 1);
      *(uint16 *)&graphics.dynamic_sprite_pointers_top_lo()[6] = 0x8600;
      *(uint16 *)&graphics.dynamic_sprite_pointers_bottom_lo()[6] = 0x8800;
    }
  }
}

void Spr033_Podoboo_01E0E2(uint8 k) {  // 01e0e2
  uint8 v1; v1 = Sprite(k).ypos_lo();
  bool v2; v2 = v1 < Sprite(k).table1528();
  uint8 r0; r0 = v1 - Sprite(k).table1528();
  int8 v3; v3 = 0;
  if ((Sprite(k).ypos_hi() - (v2 + Sprite(k).table151c())) & 1)
    v3 = 0x80;
  r0 = (r0 >> 1) + v3;
  int8 v4; v4 = kSpr033_Podoboo_DATA_01E07B[r0 >> 3];
  if (v4 >= 0) {
    Sprite(k).decrementing_table1564() = v4;
    v4 = 0x80;
  }
  Sprite(k).yspeed() = v4;
}

void Spr00E_Keyhole_Init(uint8 k) {  // 01e1b8
  AddSprXPos(k, 8);
}

void Spr00E_Keyhole(uint8 k) {  // 01e1c8
  GetDrawInfoRes drt;
  int i;
  CollInfo ci;
  for (i = SpritePool::LastIndex(); i >= 0; --i) {
    if (Sprite(i).current_status() >= 8 && Sprite(i).spriteid() == 0x80)
      break;
  }
  if (player.riding_yoshi_flag() && yoshi.key_in_mouth_flag()) {
    Hitbox::GetMarioClipping(&ci);
  } else {
    Sprite(k).table151c() = static_cast<uint8>(i);
    if (i < 0 || Sprite(i).current_status() != 11)
      goto LABEL_15;
    Hitbox::GetSpriteClippingB(static_cast<uint8>(i), &ci);
  }
  Hitbox::GetSpriteClippingA(k, &ci);
  if (Hitbox::CheckContactLegacy(&ci) && !Sprite(k).decrementing_table154c()) {
    timers.end_level_via_keyhole() = 48;
    AudioManager::PlayMusic(16);
    ++player.freeze_player_flag();
    ++game_flags.sprites_locked();
    player.on_tilting_platform_xpos() = GetSprXPos(k);
    player.on_tilting_platform_ypos() = GetSprYPos(k);
    Sprite(k).decrementing_table154c() = 48;
  }
LABEL_15:
  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
  oam[64].xpos = drt.x;
  oam[65].xpos = drt.x;
  oam[64].ypos = drt.y;
  oam[65].ypos = drt.y + 8;
  oam[64].charnum = -21;
  oam[65].charnum = -5;
  oam[64].flags = 48;
  oam[65].flags = 48;
  FinishOAMWrite(k, 0, 1);
}

void Spr082_BonusGame_Spawn1ups() {  // 01e26a
  if ((counters.global_frames() & 0x3F) == 0 && counters.number_of_bonus_game1ups_to_spawn()) {
    --counters.number_of_bonus_game1ups_to_spawn();
    Spr082_BonusGame_01E281();
  }
  game_flags.run_cluster_sprites() = 1;
}

void Spr082_BonusGame_01E281() {  // 01e281
  uint8 v0; v0 = 7;
  while (ClusterSprite(v0).spriteid()) {
    if ((--v0 & 0x80) != 0)
      return;
  }
  ClusterSprite(v0).spriteid() = 1;
  ClusterSprite(v0).ypos_lo() = 0;
  ClusterSprite(v0).ypos_hi() = 1;
  ClusterSprite(v0).xpos_lo() = 24;
  ClusterSprite(v0).xpos_hi() = 0;
  ClusterSprite(v0).table1e66() = 1;
  ClusterSprite(v0).table1e52() = 16;
}

void Spr04E_LedgeMontyMole(uint8 k) {  // 01e2cf
  SubOffscreen_Bank01_Entry1(k);
  switch (Sprite(k).table00c2()) {
  case 0x00: SprXXX_SmallMontyMole_State00_Invisible(k); break;
  case 0x01: SprXXX_SmallMontyMole_State01_AboutToEmerge(k); break;
  case 0x02: SprXXX_SmallMontyMole_State02_PopOutOfGround(k); break;
  case 0x03: SprXXX_SmallMontyMole_State03_Walking(k); break;
  default: break;
  }
}

void SprXXX_SmallMontyMole_State00_Invisible(uint8 k) {  // 01e2e0
  if ((uint8)(player.current_xpos() - GetSprXPos(k) + 96) < 0xC0 && !Sprite(k).xoffscreen_flag()) {
    ++Sprite(k).table00c2();
    uint8 v1; v1 = 104;
    if (overworld.players_map()[player.current_character()] != 1)
      v1 = 32;
    Sprite(k).decrementing_table1540() = v1;
  }
  GetDrawInfo_Bank01_ReturnsTwice(k);
}

void SprXXX_SmallMontyMole_State01_AboutToEmerge(uint8 k) {  // 01e309
  if (!(Sprite(k).table15d0() | Sprite(k).decrementing_table1540())) {
    ++Sprite(k).table00c2();
    Sprite(k).yspeed() = -80;
    if (!CheckIfNormalSpriteOffScreen(k))
      BreakThrowBlock_MontyMoleEntry(k, 0);
    SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
    if (Sprite(k).spriteid() == 78) {
      level.xpos() = GetSprXPos(k);
      level.ypos() = GetSprYPos(k);
      level.map16_to_generate() = 8;
      GenerateTile();
    }
  }
  if (Sprite(k).spriteid() == 77) {
    bool v1; v1 = (counters.local_frames() & 0x10) != 0;
    Sprite(k).table1602() = kSprXXX_SmallMontyMole_DATA_01E35F[v1];
    GenericGFXRtDraw4Tiles8x8Square(k, kSprXXX_SmallMontyMole_DATA_01E361[v1]);
  } else {
    Sprite(k).table15f6() = (4 * counters.local_frames()) & 0xC0 | 0x31;
    Sprite(k).table1602() = 3;
    GenericGFXRtDraw1Tile16x16(k);
    Sprite(k).table15f6() &= 0x3F;
  }
}

void SprXXX_SmallMontyMole_State02_PopOutOfGround(uint8 k) {  // 01e37f
  if (SprXXX_SmallMontyMole_01E3EF_ReturnsTwice(k))
    return;
  Sprite(k).table1602() = 2;
  if (CheckNormalSpriteLevelColl_Floor(k))
    ++Sprite(k).table00c2();
}

void SprXXX_SmallMontyMole_State03_Walking(uint8 k) {  // 01e393
  if (SprXXX_SmallMontyMole_01E3EF_ReturnsTwice(k))
    return;
  if (Sprite(k).table151c()) {
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      SetNormalSpriteAnimationFrame(k);
      SetNormalSpriteAnimationFrame(k);
      Sprite(k).xspeed() = kSprXXX_SmallMontyMole_NoFollowXSpeed[Sprite(k).table157c()];
      if (!Sprite(k).decrementing_table1558()) {
        Sprite(k).decrementing_table1558() = 80;
        Sprite(k).yspeed() = -40;
      }
    } else {
      Sprite(k).table1602() = 1;
    }
  } else {
    SetNormalSpriteAnimationFrame(k);
    SetNormalSpriteAnimationFrame(k);
    if ((GetRand() & 1) == 0) {
      uint8 t; t = SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
      uint8 v3; v3 = Sprite(k).xspeed();
      if (v3 != kSprXXX_SmallMontyMole_FollowMaxXSpeed[t]) {
        Sprite(k).xspeed() = kGenericNormalSpriteAccelerationTable[t] + v3;
        int8 v4; v4 = 0;
        if (t & 1)
          v4 = 0x80;
        if (((Sprite(k).xspeed() ^ ((t >> 2) + v4)) & 0x80) != 0) {
          SpawnNormalSpriteTurnAroundSmoke(k);
          SetNormalSpriteAnimationFrame(k);
        }
      }
    }
  }
}

uint8 SprXXX_SmallMontyMole_01E3EF_ReturnsTwice(uint8 k) {  // 01e3ef
  uint8 v1; v1 = sprites.tile_priority();
  if (Sprite(k).decrementing_table1540())
    sprites.tile_priority() = 16;
  GenericGFXRtDraw1Tile16x16(k);
  sprites.tile_priority() = v1;
  if (game_flags.sprites_locked()) {
    return true;
  } else {
    CheckPlayerAndNormalSpriteCollisions(k);
    HandleNormalSpriteGravity(k);
    if (CheckNormalSpriteLevelColl_Floor(k))
      SetNormalSpriteYSpeedBasedOnSlope(k);
    if (CheckNormalSpriteLevelColl_Wall(k))
      ChangeNormalSpriteDirection(k);
    return false;
  }
}

void Spr031_BonyBeetle(uint8 k) {  // 01e42b
  if (Sprite(k).current_status() != 8) {
    Sprite(k).table15f6() *= 2;
    Sprite(k).table15f6() = (Sprite(k).table15f6() >> 1) + 0x80;
LABEL_57:
    Spr030_ThrowingDryBones_DryBonesAndBonyBeetleDraw(k);
    return;
  }
  if (!Sprite(k).table1534()) {
    if (Sprite(k).decrementing_table163e() | game_flags.sprites_locked()) {
LABEL_56:
      Spr030_ThrowingDryBones_01E5C4(k);
      CheckNormalSpriteToNormalSpriteCollision(k);
      ChangeNormalSpriteDirection_CheckIfTouchingWall(k);
      goto LABEL_57;
    }
    uint8 v8; v8 = Sprite(k).table157c();
    uint8 v9; v9 = kSpr030_ThrowingDryBones_XSpeed[v8];
    if (__CFSHL__(Sprite(k).slope_surface_its_on() ^ v9, 1))
      v9 += Sprite(k).slope_surface_its_on();
    Sprite(k).xspeed() = v9;
    if (Sprite(k).decrementing_table1540() || (Sprite(k).table1588() & (uint8)(v8 + 1) & 3) != 0)
      Sprite(k).xspeed() = 0;
    if (CheckNormalSpriteLevelColl_Ceiling(k))
      Sprite(k).yspeed() = 0;
    SubOffscreen_Bank01_Entry1(k);
    HandleNormalSpriteGravity(k);
    uint8 v10; v10 = Sprite(k).spriteid();
    if (v10 == 49) {
      uint8 v11; v11 = Sprite(k).decrementing_table1540();
      if (v11) {
        uint8 v12; v12 = 0;
        if (v11 < 0x70) {
          v12 = 2;
          if (v11 >= 8 && v11 < 0x68)
            v12 = 3;
        }
        Sprite(k).table1602() = v12;
        goto LABEL_43;
      }
    } else if (v10 == 48 || v10 == 50 && overworld.level_number_lo() == 49) {
      uint8 v13; v13 = Sprite(k).decrementing_table1540();
      if (v13) {
        if (v13 == 1)
          Spr030_ThrowingDryBones_SpawnDryBonesBone(k);
        Sprite(k).table1602() = 2;
        goto LABEL_56;
      }
    }
    if (CheckNormalSpriteLevelColl_Floor(k)) {
      SetNormalSpriteYSpeedBasedOnSlope(k);
      SetNormalSpriteAnimationFrame(k);
      if (Sprite(k).spriteid() == 50) {
        Sprite(k).table00c2() = 0;
      } else if ((Sprite(k).table1570() & 0x7F) == 0) {
        SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
      }
      goto LABEL_46;
    }
LABEL_43:
    Sprite(k).table1570() = 0;
    if (Sprite(k).spriteid() == 50 && !Sprite(k).table00c2()) {
      ++Sprite(k).table00c2();
      ChangeNormalSpriteDirection(k);
      UpdateNormalSpritePosition_X(k);
      UpdateNormalSpritePosition_X(k);
    }
LABEL_46:;
    uint8 v14; v14 = Sprite(k).spriteid();
    if (v14 == 49) {
      if (counters.global_frames() & 1)
        ++Sprite(k).table1528();
      if (!Sprite(k).table1528()) {
        ++Sprite(k).table1528();
        Sprite(k).decrementing_table1540() = -96;
      }
    } else if ((v14 == 48 || v14 == 50 && overworld.level_number_lo() == 49) && ((Sprite(k).table1570() + 64) & 0x7F) == 0) {
      Sprite(k).decrementing_table1540() = 63;
    }
    goto LABEL_56;
  }
  GenericGFXRtDraw1Tile16x16(k);
  uint8 v1; v1 = Sprite(k).decrementing_table1540();
  if (!v1) {
    Sprite(k).table1534() = 0;
    SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
    v1 = 0;
  }
  int8 v2; v2 = 72;
  if (v1 >= 0x10 && v1 < 0xF0)
    v2 = 46;
  uint8 v3; v3 = Sprite(k).oamindex();
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v3);
  oam[64].charnum = v2;
  Sprite(k).oamindex() = v3 + 4;
  oam[65].xpos = kSpr030_ThrowingDryBones_DATA_01E43C[Sprite(k).table157c()] + oam[64].xpos;
  oam[65].ypos = oam[64].ypos;
  oam[65].flags = oam[64].flags;
  oam[65].charnum = oam[64].charnum - 1;
  uint8 v5; v5 = Sprite(k).decrementing_table1540();
  if (v5 && v5 < 0x40) {
    oam[64].xpos += (v5 & 2) != 0;
    oam[65].xpos += (v5 & 2) != 0;
  }
  FinishOAMWrite(k, 2, 1);
  HandleNormalSpriteGravity(k);
  if (CheckNormalSpriteLevelColl_Floor(k)) {
    Sprite(k).xspeed() = Sprite(k).yspeed() = 0;
  }
}

void Spr030_ThrowingDryBones_01E5C4(uint8 k) {  // 01e5c4
  if (CheckPlayerToNormalSpriteCollision(k) & 1) {
    if ((int8)(player.current_ypos() + 20 - Sprite(k).ypos_lo()) >= 0 || 
      !counters.consecutive_enemies_stomped() && (player.yspeed() & 0x80) != 0 ||
        Sprite(k).spriteid() == 49 && (uint8)(Sprite(k).decrementing_table1540() - 8) < 0x60) {
      DamagePlayer_Hurt();
      if (!timers.player_hurt())
        SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
    } else {
      CheckPlayerToNormalSpriteColl_01AB46(k);
      SpawnContactEffectFromAbove(k);
      AudioManager::PlaySfx1(7);
      BoostMarioSpeed();
      ++Sprite(k).table1534();
      Sprite(k).decrementing_table1540() = -1;
    }
  }
}

void Spr02F_PortableSpringboard(uint8 k) {  // 01e623
  if (game_flags.sprites_locked())
    goto LABEL_33;
  SubOffscreen_Bank01_Entry1(k);
  HandleNormalSpriteGravity(k);
  if (CheckNormalSpriteLevelColl_Floor(k))
    MakeStunnedSpriteBounceOrSlowDownOnGround(k);
  if (CheckNormalSpriteLevelColl_Wall(k)) {
    ChangeNormalSpriteDirection(k);
    Sprite(k).xspeed() = (int8)Sprite(k).xspeed() >> 2;
  }
  if (CheckNormalSpriteLevelColl_Ceiling(k))
    Sprite(k).yspeed() = 0;
  uint8 v2; v2 = Sprite(k).decrementing_table1540();
  if (v2) {
    uint8 v3; v3 = v2 >> 1;
    uint8 v4; v4 = kSpr02F_PortableSpringboard_PlayerYDisp[v2 >> 1];
    if (player.riding_yoshi_flag())
      v4 += 18;
    uint8 r0; r0 = v4;
    Sprite(k).table1602() = kSpr02F_PortableSpringboard_AnimationFrames[v3];
    player.ypos() = GetSprYPos(k) - r0;
    player.in_air_flag() = 0;
    player.xspeed() = 0;
    misc.player_on_solid_sprite() = 2;
    if (Sprite(k).decrementing_table1540() >= 7)
      goto LABEL_33;
    misc.player_on_solid_sprite() = 0;
    uint8 v6; v6 = -80;
    if ((io.controller_hold2() & 0x80) == 0) {
      if ((io.controller_hold1() & 0x80) == 0) {
LABEL_18:
        player.yspeed() = v6;
        AudioManager::PlaySfx3(8);
LABEL_33:
        Spr02F_PortableSpringboard_01E6F0(k);
        return;
      }
    } else {
      player.spin_jump_flag() = 1;
    }
    player.in_air_flag() = 11;
    v6 = 0x80;
    camera.bounce_off_spring_flag() = 0x80;
    goto LABEL_18;
  }
  if (!(CheckPlayerToNormalSpriteColl_ProcessInteract(k) & 1))
    goto LABEL_33;
  Sprite(k).decrementing_table154c() = 0;
  if ((uint8)(Sprite(k).ypos_lo() - player.ypos() + 4) >= 0x1C) {
    if ((int8)(Sprite(k).ypos_lo() - player.ypos() - 24) >= 0) {
      if ((player.yspeed() & 0x80) == 0)
        Sprite(k).decrementing_table1540() = 17;
    } else if ((player.yspeed() & 0x80) != 0) {
      player.yspeed() = 0;
    }
    goto LABEL_33;
  }
  if ((io.controller_hold1() & 0x40) != 0 && !(player.riding_yoshi_flag() | player.carrying_something_flag1())) {
    Sprite(k).current_status() = 11;
    Sprite(k).table1602() = 0;
  }
  CheckPlayerToNormalSpriteColl_01AB31(k);
  Spr02F_PortableSpringboard_01E6F0(k);
}

void Spr02F_PortableSpringboard_01E6F0(uint8 k) {  // 01e6f0
  GenericGFXRtDraw4Tiles8x8Square_Entry1(k, 2, kSpr02F_PortableSpringboard_YDispOffset[Sprite(k).table1602()]);
}

void GenericSmushedSpriteDraw(uint8 k) {  // 01e700
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  if (!CheckIfNormalSpriteOffScreen(k)) {
    uint8 v2; v2 = drt.x;
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = drt.x;
    oam[65].xpos = v2 + 8;
    int8 v4; v4 = drt.y + 8;
    oam[64].ypos = drt.y + 8;
    oam[65].ypos = v4;
    uint8 v5; v5 = Sprite(k).spriteid();
    int8 v6; v6 = -2;
    if (v5 != 62) {
      v6 = -18;
      if (v5 != 0xBD && v5 >= 4) {
        v6 = -57;
        if (v5 < 0xF)
          v6 = 77;
      }
    }
    oam[64].charnum = v6;
    oam[65].charnum = v6;
    int8 v7; v7 = Sprite(k).table15f6() | sprites.tile_priority();
    oam[64].flags = v7;
    oam[65].flags = v7 | 0x40;
    uint8 v8; v8 = drt.idx >> 2;
    sprites.oamtile_size_buffer()[v8 + 64] = 0;
    sprites.oamtile_size_buffer()[v8 + 65] = 0;
  }
}

void Spr03E_PSwitch(uint8 k) {  // 01e75b
  if (Sprite(k).decrementing_table1564() == 1) {
    overworld.players_map()[0] = Sprite(k).decrementing_table1564();
    overworld.save_buffer()[111] = 1;
    Sprite(k).current_status() = 0;
    ++misc.display_message();
  }
}

void Spr087_LakituCloud(uint8 k) {  // 01e7a4
  if (game_flags.sprites_locked())
    goto LABEL_2;
  if (timers.despawn_lakitu_cloud() && (counters.local_frames() & 3) == 0) {
    if (timers.despawn_lakitu_cloud() && !--timers.despawn_lakitu_cloud())
      Sprite(k).decrementing_table1540() = 31;
  }
  uint8 v1; v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    if (v1 != 1) {
LABEL_2:
      Spr087_LakituCloud_Draw(k);
      return;
    }
    Sprite(k).current_status() = 0;
    timers.respawn_sprite() = -1;
    sprites.sprite_to_respawn() = 30;
  } else {
    for (int i = SpritePool::LastIndex(); i >= 0; --i) {
      if (Sprite(i).current_status() == 8 && Sprite(i).spriteid() == 30) {
        Sprite(k).table160e() = i;
        Spr087_LakituCloud_01E98D(k);
        uint8 r0; r0 = kSpr087_LakituCloud_CloudYPosOffset[(counters.local_frames() >> 3) & 7];
        SetSprXPos(i, GetSprXPos(k));
        SetSprYPos(i, GetSprYPos(k) - r0);
        Sprite(k).decrementing_table154c() = 16;
        Spr087_LakituCloud_Draw(k);
        return;
      }
    }
    if (!Sprite(k).table00c2()) {
      if (Sprite(k).table151c()) {
        UpdateNormalSpritePosition_X(k);
        UpdateNormalSpritePosition_Y(k);
      }
      if (!Sprite(k).decrementing_table154c() && CheckPlayerToNormalSpriteColl_ProcessInteract(k) & 1 && (player.yspeed() & 0x80) == 0) {
        ++Sprite(k).table00c2();
        uint8 v3; v3 = player.riding_yoshi_flag() ? 34 : 17;
        SetSprYPos(k, player.current_ypos() + v3);
        SetSprXPos(k, player.current_xpos());
        Sprite(k).yspeed() = 16;
        Sprite(k).table151c() = 16;
        Sprite(k).xspeed() = player.xspeed();
      }
      goto LABEL_2;
    }
    Spr087_LakituCloud_Draw(k);
    HandleHeldPBalloonAndInLakituCloudMovement(k);
    player.yspeed() = Sprite(k).yspeed() + 3;
    uint8 v4; v4 = (counters.local_frames() >> 3) & 7 | (player.riding_yoshi_flag() ? 8 : 0);
    SetSprYPos(k, player.current_ypos() + kSpr087_LakituCloud_CloudYPosOffset[v4]);
    SetSprXPos(k, player.current_xpos());
    player.in_air_flag() = 0;
    ++misc.player_on_solid_sprite();
    ++game_flags.player_in_lakitus_cloud();
    if ((io.controller_press1() & 0x80) != 0) {
      player.yspeed() = -64;
      Sprite(k).decrementing_table154c() = 16;
      Sprite(k).table00c2() = 0;
    }
  }
}

void Spr087_LakituCloud_Draw(uint8 k) {  // 01e8ca
  GetDrawInfoRes drt;
  if ((drt = GetDrawInfo_Bank01_ReturnsTwice(k)).idx == 0xff)
    return;
  if (!Sprite(k).yoffscreen_flag()) {
    uint8 v1; v1 = 0;
    if (!Sprite(k).table00c2())
      v1 = 48;
    misc.scratch7e18b6() = v1;
    uint8 oam_idxs[4] = { 0xf8, 0xfc, v1, v1 | 4 };

    uint8 temp14b0 = drt.x;
    uint8 temp14b2 = drt.y;
    uint8 r2; r2 = (counters.local_frames() >> 2) & 0xC;
    uint8 r3; r3 = 3;
    do {
      uint8 v2; v2 = r2 + r3;
      OamEnt *oam; oam = get_OamEnt(oam_state.buf(), oam_idxs[r3]);
      oam[64].xpos = temp14b0 + kSpr087_LakituCloud_XDisp[(uint8)(r2 + r3)];
      oam[64].ypos = temp14b2 + kSpr087_LakituCloud_YDisp[v2];
      uint8 v4; v4 = sprites.current_slotid();
      oam[64].charnum = 96;
      uint8 v5; v5 = Sprite(v4).decrementing_table1540();
      if (v5)
        oam[64].charnum = kSpr087_LakituCloud_EvaporatingCloudTiles[v5 >> 3];
      oam[64].flags = sprites.tile_priority();
    } while ((--r3 & 0x80) == 0);
    uint8 v6; v6 = sprites.current_slotid();
    Sprite(sprites.current_slotid()).oamindex() = -8;
    FinishOAMWrite(v6, 2, 1);
    Sprite(v6).oamindex() = misc.scratch7e18b6();
    FinishOAMWrite(v6, 2, 1);
    if (!Sprite(v6).xoffscreen_flag()) {
      OamEnt *v7 = get_OamEnt(oam_state.buf(), 0);
      v7[2].xpos = temp14b0 + 4;
      v7[2].ypos = temp14b2 + 7;
      v7[2].charnum = 77;
      v7[2].flags = 57;
      sprites.oamtile_size_buffer()[2] = 0;
    }
  }
}

void Spr087_LakituCloud_01E98D(uint8 k) {  // 01e98d
  if (!game_flags.sprites_locked()) {
    uint8 v1; v1 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
    Sprite(Sprite(k).table157c()).table160e() = v1;
    uint8 r0; r0 = v1;
    uint8 v2; v2 = r0;
    if (timers.disappearing_sprite()) {
      uint8 v10; v10 = r0;
      uint8 ka = k;
      uint8 v3; v3 = Sprite(k).table160e();
      SubOffscreen_Bank01_Entry1(v3);
      uint8 v4; v4 = Sprite(v3).current_status();
      k = ka;
      if (!v4)
        Sprite(ka).current_status() = 0;
      v2 = v10 ^ 1;
    }
    if ((counters.global_frames() & 1) == 0) {
      uint8 v5; v5 = Sprite(k).xspeed();
      if (v5 != kSpr087_LakituCloud_MaxLakituXSpeed[v2])
        Sprite(k).xspeed() = kGenericNormalSpriteAccelerationTable[v2] + v5;
      uint8 v6; v6 = Sprite(k).table1534() & 1;
      uint8 v7; v7 = kGenericNormalSpriteAccelerationTable[v6] + Sprite(k).yspeed();
      Sprite(k).yspeed() = v7;
      if (v7 == kSpr087_LakituCloud_MaxLakituYSpeed[v6])
        ++Sprite(k).table1534();
    }
    uint8 v11; v11 = Sprite(k).xspeed();
    if (!timers.disappearing_sprite())
      Sprite(k).xspeed() += 8 * misc.layer1_xdisp();
    UpdateNormalSpritePosition_X(k);
    Sprite(k).xspeed() = v11;
    UpdateNormalSpritePosition_Y(k);
    uint8 v8; v8 = Sprite(k).table160e();
    if (!(Sprite(v8).table151c() | counters.global_frames() & 0x7F)) {
      Sprite(v8).decrementing_table1558() = 32;
      MakeLakituThrowSpiny(k);
    }
  }
}

void MakeLakituThrowSpiny(uint8 k) {  // 01ea21
  uint8 j = FindFreeNormalSpriteSlot_HighPriority();
  if ((j & 0x80) == 0) {
    Sprite(j).current_status() = 8;
    uint8 v2; v2 = timers.silver_pswitch() ? 33 : 20;
    Sprite(j).spriteid() = v2;
    SetSprXPos(j, GetSprXPos(k));
    SetSprYPos(j, GetSprYPos(k));
    InitializeNormalSpriteRAMTables(j);
    Sprite(j).yspeed() = -40;
    Sprite(j).xspeed() = kMakeLakituThrowSpiny_InitialXSpeed[CheckPlayerPositionRelativeToSprite_Bank01_X(j)];
    if (Sprite(j).spriteid() == 33)
      Sprite(j).table15f6() = 2;
  }
}

void PlayerGFXRt_01EA70() {  // 01ea70
  if (yoshi.stray_yoshi_flag()) {
    player.relative_yposition_during_screen_shake() = 0;
    yoshi.key_in_mouth_flag() = 0;
    uint8 v0; v0 = sprites.current_slotid();
    sprites.current_slotid() = yoshi.stray_yoshi_flag() - 1;
    PlayerGFXRt_01EA8F(yoshi.stray_yoshi_flag() - 1);
    sprites.current_slotid() = v0;
  }
}

void PlayerGFXRt_01EA8F(uint8 k) {  // 01ea8f
  uint8 v1, v2;

  if (misc.currently_active_boss_end_cutscene() | extra_state.growing_yoshi_timer_ref())
    goto LABEL_35;
  yoshi.ducking_flag() = 0;
  if (Sprite(k).table00c2() < 2) {
    v2 = 0;
    v1 = player.xspeed();
    if (!player.xspeed()) {
      Sprite(k).table1570() = 0;
      goto LABEL_14;
    }
    if ((player.xspeed() & 0x80) != 0)
      v1 = -player.xspeed();
  } else {
    v1 = 48;
  }
  if (!game_flags.sprites_locked() && (--Sprite(k).table1570() & 0x80) != 0) {
    Sprite(k).table1570() = kSpr035_Yoshi_DATA_01EDF5[v1 >> 4];
    if ((--yoshi.walking_frames() & 0x80) != 0)
      yoshi.walking_frames() = 2;
  }
  v2 = kSpr035_Yoshi_YoshiWalkFrames[yoshi.walking_frames()];
  if (Sprite(k).table00c2() >= 2)
    goto LABEL_31;
LABEL_14:
  if (player.in_air_flag()) {
    v2 = 2;
    if ((player.yspeed() & 0x80) != 0)
      v2 = 5;
  }
  if (Sprite(k).decrementing_table15ac())
    v2 = 3;
  if (player.in_air_flag())
    goto LABEL_28;
  if (Sprite(k).table151c()) {
    v2 = 7;
    if ((io.controller_hold1() & 8) != 0)
      v2 = 6;
    goto LABEL_28;
  }
  if (timers.yoshi_squatting()) {
    --timers.yoshi_squatting();
LABEL_27:
    v2 = 4;
    ++yoshi.ducking_flag();
    goto LABEL_28;
  }
  if ((io.controller_hold1() & 4) != 0)
    goto LABEL_27;
LABEL_28:
  if (Sprite(k).table00c2() != 1 && !Sprite(k).table151c())
    v2 = 4;
LABEL_31:
  if (player.riding_yoshi_flag() && yoshi.in_pipe() == 1)
    v2 = ((uint8)(counters.global_frames() & 8) >> 3) + 8;
  Sprite(k).table1602() = v2;
LABEL_35:
  if (Sprite(k).table00c2() == 1) {
    uint8 v4; v4 = Sprite(k).table157c();
    SetSprXPos(k, player.xpos() + PAIR16(kSpr035_Yoshi_DATA_01EDF3[v4], kSpr035_Yoshi_YoshiPositionX[v4]));
    SetSprYPos(k, player.ypos() + 16);
    player.relative_yposition_during_screen_shake() = kSpr035_Yoshi_DATA_01EDE4[Sprite(k).table1602()];
    player.riding_yoshi_flag() = (Sprite(k).table1602() == 3) ? 2 : 1;
    yoshi.carry_over_levels_flag() = 1;
    yoshi.current_yoshi_color() = Sprite(k).table15f6();
    player.facing_direction() = Sprite(k).table157c() ^ 1;
  }
  uint8 v8; v8 = sprites.tile_priority();
  if (!player.riding_yoshi_flag() || !yoshi.in_pipe())
    goto LABEL_43;
  if (!game_flags.about_to_warp_in_pipe()) {
    sprites.tile_priority() = 16;
LABEL_43:
    Spr035_Yoshi_HandleOffYoshi(k);
  }
  sprites.tile_priority() = v8;
}

void Spr035_Yoshi(uint8 k) {  // 01ebca
  player.freeze_player_flag() = 0;
  game_flags.display_yoshis_wings() = yoshi.yoshi_has_wings();
  yoshi.yoshi_has_wings() = 0;
  yoshi.stomp_ground_flag() = 0;
  extra_state.unusedram_7e191b_ref() = 0;
  if (Sprite(k).current_status() != 8) {
    yoshi.carry_over_levels_flag() = 0;
    Spr035_Yoshi_HandleOffYoshi(k);
    return;
  }
  sprites.yoshi_slot_index() = k + 1;
  if (!player.riding_yoshi_flag()) {
    SubOffscreen_Bank01_Entry1(k);
    if (!Sprite(k).current_status()) {
      if (!extra_state.in_yoshi_wings_bonus_area_ref())
        yoshi.carry_over_levels_flag() = 0;
      return;
    }
  }
  if ((!player.riding_yoshi_flag() || !yoshi.in_pipe()) && !yoshi.egg_lay_timer()) {
    uint8 v1; v1 = extra_state.growing_yoshi_timer_ref();
    if (extra_state.growing_yoshi_timer_ref()) {
      --extra_state.growing_yoshi_timer_ref();
      game_flags.sprites_locked() = v1;
      player.freeze_player_flag() = v1;
      if (v1 == 1) {
        game_flags.sprites_locked() = 0;
        player.freeze_player_flag() = 0;
        uint8 tt = misc.intro_level_flag() | game_flags.yoshi_saved() | (overworld.players_map()[player.current_character()] - 1);
        if (!tt) {
          ++game_flags.yoshi_saved();
          misc.display_message() = 3;
        }
      }
      Sprite(k).table1602() = kSpr035_Yoshi_GrowingAniSequence[(uint8)(v1 - 1) >> 3];
      return;
    }
    if (game_flags.sprites_locked()) {
      sub_1EC50();
      return;
    }
  }
  if (player.in_air_flag())
    goto LABEL_27;
  uint8 v2; v2 = yoshi.egg_lay_timer();
  if (!yoshi.egg_lay_timer())
    goto LABEL_27;
  --yoshi.egg_lay_timer();
  if (v2 == 1) {
    game_flags.sprites_locked() = 0;
LABEL_27:
    if (Sprite(k).table00c2() != 1) {
      HandleNormalSpriteGravity(k);
      if (CheckNormalSpriteLevelColl_Floor(k)) {
        SetNormalSpriteYSpeedBasedOnSlope(k);
        if (Sprite(k).table00c2() < 2) {
          Sprite(k).xspeed() = 0;
          Sprite(k).yspeed() = -16;
        }
      }
      SetFacingDirectionBasedOnSpeed(k);
      if (CheckNormalSpriteLevelColl_Wall(k))
        ChangeNormalSpriteDirection_FlipXSpeedAndDirection(k);
      CollInfo ci;
      SetHiLo(&ci.r10, &ci.r4, GetSprXPos(k) + 4);
      SetHiLo(&ci.r11, &ci.r5, GetSprYPos(k) + 19);
      ci.r7 = 8;
      ci.r6 = 8;
      Hitbox::GetMarioClipping(&ci);
      if (Hitbox::CheckContactLegacy(&ci) && player.in_air_flag() &&
          !(player.riding_yoshi_flag() | player.carrying_something_flag1()) && (player.yspeed() & 0x80) == 0) {
        Spr035_Yoshi_01EDCE(k, 1);
        player.xspeed() = 0;
        player.yspeed() = 0;
        timers.yoshi_squatting() = 12;
        Sprite(k).table00c2() = 1;
        AudioManager::PlaySfx2(2);
        AudioManager::PlaySfx3(31);
        Spr035_Yoshi_SpawnUnusedYoshiSmoke(k);
        Sprite(k).decrementing_table163e() = 32;
        ++counters.consecutive_enemies_stomped();
      }
    }
    if (Sprite(k).table00c2() == 1) {
      Spr035_Yoshi_01F622(k);
      if ((io.controller_hold1() & 3) != 0 && (io.controller_hold1() & 3) - 1 != Sprite(k).table157c() &&
          !(yoshi.ducking_flag() | (uint8)(Sprite(k).table151c() | Sprite(k).decrementing_table15ac()))) {
        Sprite(k).decrementing_table15ac() = 16;
      }
      if (timers.inflate_from_pballoon() || (io.controller_press2() & 0x80) != 0) {
        sprites.decrementing_table1fe2()[k] = 2;
        Sprite(k).table00c2() = 0;
        AudioManager::PlaySfx2(3);
        yoshi.carry_over_levels_flag() = 0;
        Sprite(k).xspeed() = player.xspeed();
        uint8 v8; v8 = -96;
        if (!player.in_air_flag()) {
          player.xspeed() = kSpr035_Yoshi_DismountXSpeed[CheckPlayerPositionRelativeToSprite_Bank01_X(k)];
          v8 = -64;
        }
        player.yspeed() = v8;
        player.riding_yoshi_flag() = 0;
        Sprite(k).yspeed() = 0;
        Spr035_Yoshi_01EDCC(k);
      }
    }
    return;
  }
  ++player.freeze_player_flag();
  game_flags.sprites_locked() = sub_1EC50();

  if (v2 == 2) {
    uint8 slot = FindFreeNormalSpriteSlot_HighPriority();
    if ((slot & 0x80) == 0) {
      Sprite(slot).current_status() = 9;
      Sprite(slot).spriteid() = 44;
      uint8 r15; r15 = Sprite(k).table157c();
      SetSprXPos(slot, GetSprXPos(k) + PAIR16(kSpr035_Yoshi_YoshiEggInitialXOffsetHi[Sprite(k).table157c()], kSpr035_Yoshi_YoshiEggInitialXOffsetLo[Sprite(k).table157c()]));
      SetSprYPos(slot, GetSprYPos(k) + 8);
      InitializeNormalSpriteRAMTables(slot);
      Sprite(slot).xspeed() = kSpr035_Yoshi_YoshiEggInitialXSpeed[r15];
      Sprite(slot).yspeed() = -16;
      Sprite(slot).decrementing_table154c() = 16;
      Sprite(slot).table151c() = yoshi.laid_egg_contents();
    }
  }
}

uint8 sub_1EC50() {  // 01ec50
  if (!player.riding_yoshi_flag())
    return 0;
  player.relative_yposition_during_screen_shake() = 6;
  return 6;
}

void Spr035_Yoshi_01EDCC(uint8 k) {  // 01edcc
  Spr035_Yoshi_01EDCE(k, 0);
}

void Spr035_Yoshi_01EDCE(uint8 k, uint8 j) {  // 01edce
  player.ypos() = GetSprYPos(k) - kSpr035_Yoshi_DATA_01EDE2[j];
  player.current_ypos() = player.ypos();
}

void Spr035_Yoshi_HandleOffYoshi(uint8 k) {  // 01ee61
  uint8 v6; v6 = Sprite(k).table1602();
  if (Sprite(k).decrementing_table15ac() == 8 && !(game_flags.sprites_locked() | yoshi.in_pipe())) {
    player.facing_direction() = Sprite(k).table157c();
    Sprite(k).table157c() = player.facing_direction() ^ 1;
  }
  if (yoshi.in_pipe() == 2)
    Sprite(k).table1602() = 3;
  uint8 r14; r14 = Spr035_Yoshi_01EF18(k);
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), r14);
  uint16 r0w = oam[64].charnum;
  oam[64].charnum = 6;
  OamEnt *v2 = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  uint16 r2w = v2[64].charnum;
  v2[64].charnum = 8;
  *(uint16 *)&graphics.dynamic_sprite_pointers_top_lo()[6] = 32 * r0w + 0x8500;
  *(uint16 *)&graphics.dynamic_sprite_pointers_bottom_lo()[6] = *(uint16 *)&graphics.dynamic_sprite_pointers_top_lo()[6] + 512;
  *(uint16 *)&graphics.dynamic_sprite_pointers_top_lo()[8] = 32 * r2w + 0x8500;
  *(uint16 *)&graphics.dynamic_sprite_pointers_bottom_lo()[8] = *(uint16 *)&graphics.dynamic_sprite_pointers_top_lo()[8] + 512;
  Sprite(k).table1602() = v6;
  Spr035_Yoshi_01F0A2(k);
  if (game_flags.display_yoshis_wings() >= 2) {
    uint8 v3; v3 = player.riding_yoshi_flag();
    if (player.riding_yoshi_flag()) {
      if (player.in_air_flag()) {
        v3 = ((player.yspeed() & 0x80) == 0) ? counters.local_frames() >> 4 & 1 : counters.local_frames() >> 2 & 1;
        if (!v3)
          AudioManager::PlaySfx3(33);
      } else {
        uint8 v4; v4 = player.xspeed();
        if ((player.xspeed() & 0x80) != 0)
          v4 = -player.xspeed();
        v3 = v4 >= 0x28;
      }
    }
    Spr035_Yoshi_DrawYoshisWings(k, v3);
  }
}

uint8 Spr035_Yoshi_01EF18(uint8 k) {  // 01ef18
  static const uint8 kSpr035_Yoshi_YoshiThroatXDisp[40] = { 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xd, 0xd, 0xd, 0xd, 0xfc, 0xfc, 0xfc, 0xfc, 0xfc, 0xfc, 0xfb, 0xfb, 0xfb, 0xfb, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xd, 0xd, 0xd, 0xd, 0xfc, 0xfc, 0xfc, 0xfc, 0xfc, 0xfc, 0xfb, 0xfb, 0xfb, 0xfb,  };
  static const uint8 kSpr035_Yoshi_YoshiThroatYDisp[40] = { 0xe, 0xe, 0xe, 0xd, 0xd, 0xd, 0xc, 0xc, 0xb, 0xb, 0xe, 0xe, 0xe, 0xd, 0xd, 0xd, 0xc, 0xc, 0xb, 0xb, 0x12, 0x12, 0x12, 0x11, 0x11, 0x11, 0x10, 0x10, 0xf, 0xf, 0x12, 0x12, 0x12, 0x11, 0x11, 0x11, 0x10, 0x10, 0xf, 0xf,  };

  int8 v9, v11;

  uint8 v1; v1 = Sprite(k).table1602();
  misc.scratch7e185e() = v1;
  uint8 r15; r15 = Sprite(k).table1602() = kSpr035_Yoshi_YoshiHeadTiles[v1];
  uint16 old_x; old_x = GetSprXPos(k);
  uint16 old_y; old_y = GetSprYPos(k);
  AddSprYPos(k, kSpr035_Yoshi_YoshiPositionY[v1]);
  uint8 v4; v4 = v1 + (Sprite(k).table157c() ? 13 : 0);
  AddSprXPos(k, PAIR16(kSpr035_Yoshi_DATA_01EE2D[v4], kSpr035_Yoshi_YoshiHeadXDisp[v4]));
  uint8 v15; v15 = Sprite(k).oamindex();
  if (yoshi.in_pipe() | Sprite(k).decrementing_table15ac())
    Sprite(k).oamindex() = 4;
  uint8 r14; r14 = Sprite(k).oamindex();
  GenericGFXRtDraw1Tile16x16(k);
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  oam[64].ypos += kSpr035_Yoshi_YoshiHeadYDisp[misc.scratch7e185e()];
  Sprite(k).oamindex() = v15 + 4;
  SetSprXPos(k, old_x);
  Sprite(k).table1602() = kSpr035_Yoshi_YoshiBodyTiles[misc.scratch7e185e()];
  AddSprYPos(k, 16);
  GenericGFXRtDraw1Tile16x16(k);
  SetSprYPos(k, old_y);
  uint8 v7; v7 = r14;
  if ((r15 & 0x80) != 0)
    get_OamEnt(oam_state.buf(), r14)[64].ypos = -16;
  uint8 v8; v8 = Sprite(k).table00c2();
  if (!v8) {
    if ((counters.local_frames() & 0x30) == 0) {
      v9 = 42;
LABEL_23:
      get_OamEnt(oam_state.buf(), v7)[64].charnum = v9;
      goto LABEL_24;
    }
LABEL_17:
    if (Sprite(k).table1594() == 3 || Sprite(k).table151c() && get_OamEnt(oam_state.buf(), v7)[64].charnum != 36)
      get_OamEnt(oam_state.buf(), v7)[64].charnum = 42;
    if (timers.yoshi_tongue_init())
      goto LABEL_22;
    goto LABEL_24;
  }
  if (v8 != 2 || misc.currently_active_boss_end_cutscene() | Sprite(k).table151c())
    goto LABEL_17;
  if ((counters.local_frames() & 0x10) != 0) {
LABEL_22:
    v9 = 12;
    goto LABEL_23;
  }
LABEL_24:;
  uint8 v10; v10 = Sprite(k).decrementing_table1564();
  if (yoshi.swallow_timer()) {
    if (yoshi.swallow_timer() >= 0x26 || (v10 = counters.local_frames() & 0x18, (counters.local_frames() & 0x18) != 0)) {
LABEL_33:
      v11 = 4;
      goto LABEL_34;
    }
  }
  v10 = Sprite(k).decrementing_table1564();
  if (!v10)
    return r14;
  v11 = 0;
  if (v10 >= 0xF) {
    if (v10 >= 0x1C) {
      if (v10 == 28) {
        Spr035_Yoshi_ChangeBerryIntoBushTile();
        Spr035_Yoshi_HandleYoshiSwallowingSomething();
      }
      ++player.freeze_player_flag();
      v10 = 0;
      v11 = 42;
      goto LABEL_34;
    }
    goto LABEL_33;
  }
LABEL_34:
  get_OamEnt(oam_state.buf(), r14)[64].charnum = v11;
  if (v10 < 0xF && v10 >= 5) {
    uint8 v12; v12 = v10 - 5;
    if (Sprite(k).table157c())
      v12 += 10;
    if (Sprite(k).table1602() == 10)
      v12 += 20;
    uint8 r2; r2 = v12;
    if (!CheckIfNormalSpriteOffScreen(k)) {
      uint8 r0; r0 = Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
      uint8 r1; r1 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
      OamEnt *v14 = get_OamEnt(oam_state.buf(), 0);
      v14[64].xpos = kSpr035_Yoshi_YoshiThroatXDisp[r2] + r0;
      v14[64].ypos = kSpr035_Yoshi_YoshiThroatYDisp[r2] + r1;
      v14[64].charnum = 63;
      v14[64].flags = get_OamEnt(oam_state.buf(), Sprite(k).oamindex())[64].flags | 1;
      sprites.oamtile_size_buffer()[64] = 0;
    }
  }
  return r14;
}

void Spr035_Yoshi_01F0A2(uint8 k) {  // 01f0a2
  if (Sprite(k).table00c2() == 1)
    Spr035_Yoshi_CheckBerryTileCollisionWithAdultYoshiMouth(k);
  if (game_flags.display_yoshis_wings() != 1) {
    if (timers.yoshi_tongue_is_out() == 16 && !timers.yoshi_tongue_init())
      timers.yoshi_tongue_init() = 6;
    switch (Sprite(k).table1594()) {
    case 0x00: Spr035_Yoshi_MouthState00(k); break;
    case 0x01: Spr035_Yoshi_MouthState01_ExtendTongue(k); break;
    case 0x02: Spr035_Yoshi_MouthState02_RetractTongue(k); break;
    case 0x03: Spr035_Yoshi_MouthState03_Spitting(k); break;
    default: break;
    }
  }
}

void Spr035_Yoshi_HandleYoshiSwallowingSomething() {  // 01f0d3
  AudioManager::PlaySfx1(6);
  GiveCoins_OneCoin();
  uint8 v0; v0 = yoshi.berry_being_eaten();
  if (yoshi.berry_being_eaten()) {
    yoshi.berry_being_eaten() = 0;
    if (v0 == 1) {
      if (++counters.eaten_red_berries() != 10)
        return;
      counters.eaten_red_berries() = 0;
      yoshi.laid_egg_contents() = 116;
      yoshi.egg_lay_timer() = 32;
      return;
    }
    if (v0 != 3) {
      if (++counters.eaten_pink_berries() != 2)
        return;
      counters.eaten_pink_berries() = 0;
      yoshi.laid_egg_contents() = 106;
      yoshi.egg_lay_timer() = 32;
      return;
    }
    AudioManager::PlaySfx3(41);
    uint8 v2; v2 = counters.timer_tens() + 2;
    if ((uint8)(counters.timer_tens() + 2) >= 0xA) {
      v2 -= ((uint8)(counters.timer_tens() + 2) < 0xA) + 10;
      ++counters.timer_hundreds();
    }
    counters.timer_tens() = v2;
  }
}

void Spr035_Yoshi_MouthState03_Spitting(uint8 k) {  // 01f12e
  if (!Sprite(k).decrementing_table1558())
    Sprite(k).table1594() = 0;
}

void Spr035_Yoshi_MouthState00(uint8 k) {  // 01f14b
  if (extra_state.in_yoshi_wings_bonus_area_ref())
    yoshi.yoshi_has_wings() = 2;
  if (yoshi.swallow_timer()) {
    uint8 v1; v1 = Sprite(k).table160e();
    uint8 v2; v2 = Sprite(v1).spriteid();
    if (v2 == 0x80)
      ++yoshi.key_in_mouth_flag();
    if (v2 < 0xD) {
      uint8 v3; v3 = 3;
      if (!Sprite(v1).table187b()) {
        uint8 r0; r0 = 4 * kSpr035_Yoshi_YoshiAbilityIndex[(Sprite(k).table15f6() >> 1) & 7];
        v3 = kSpr035_Yoshi_YoshiShellAbility[r0 | kSpr035_Yoshi_YoshiAbilityIndex[(Sprite(v1).table15f6() >> 1) & 7]];
      }
      yoshi.yoshi_has_wings() = v3 & 2;
      yoshi.stomp_ground_flag() = v3 & 1;
    }
  }
  if ((counters.local_frames() & 3) != 0 || !yoshi.swallow_timer() || (--yoshi.swallow_timer(), yoshi.swallow_timer())) {
    if (timers.yoshi_tongue_init()) {
      if (!--timers.yoshi_tongue_init()) {
        ++Sprite(k).table1594();
        Sprite(k).table151c() = 0;
        Sprite(k).table160e() = -1;
        Sprite(k).decrementing_table1564() = 0;
      }
    } else if (Sprite(k).table00c2() == 1 && (io.controller_press1() & 0x40) != 0) {
      if (yoshi.swallow_timer()) {
        yoshi.swallow_timer() = 0;
        uint8 j = Sprite(k).table160e();
        SetSprXPos(j, GetSprXPos(k) + PAIR16(kSpr035_Yoshi_DATA_01F307[Sprite(k).table157c()], kSpr035_Yoshi_DATA_01F305[Sprite(k).table157c()]));
        SetSprYPos(j, GetSprYPos(k));
        Sprite(j).table00c2() = 0;
        Sprite(j).table15d0() = 0;
        Sprite(j).table1626() = 0;
        Sprite(j).current_status() = yoshi.ducking_flag() ? 9 : 10;
        uint8 v7; v7 = Sprite(k).table157c();
        Sprite(j).table157c() = v7;
        uint8 v8; v8 = v7 + (yoshi.ducking_flag() ? 2 : 0);
        Sprite(j).xspeed() = kSpr035_Yoshi_SpatOutSpriteXSpeed[v8];
        Sprite(j).yspeed() = 0;
        Sprite(k).decrementing_table1558() = 16;
        Sprite(k).table1594() = 3;
        Sprite(k).table160e() = -1;
        if (Sprite(j).spriteid() < 0xD && (Sprite(j).table187b() || (Sprite(j).table15f6() & 0xE) == 8 || (Sprite(k).table15f6() & 0xE) == 8)) {
          Sprite(j).current_status() = 0;
          Spr035_Yoshi_01F295(j, 2);
          Spr035_Yoshi_01F295(j, 1);
          Spr035_Yoshi_01F295(j, 0);
          AudioManager::PlaySfx3(23);
        } else {
          Spr035_Yoshi_01F2DF(j);
        }
      } else {
        Spr035_Yoshi_01F309();
      }
    }
  } else {
    Sprite(Sprite(k).current_status()).table160e() = 0;
    Sprite(k).table160e() = -1;
    Sprite(k).decrementing_table1564() = 27;
    Spr035_Yoshi_HandleYoshiSwallowingSomething();
  }
}

void Spr035_Yoshi_01F295(uint8 k, uint8 r0) {  // 01f295
  uint8 j = CheckAvailableExtendedSpriteSlot(k);
  ExtSprite(j).spriteid() = 17;
  SetHiLo(&ExtSprite(j).xpos_hi(), &ExtSprite(j).xpos_lo(), GetSprXPos(k));
  SetHiLo(&ExtSprite(j).ypos_hi(), &ExtSprite(j).ypos_lo(), GetSprYPos(k));
  ExtSprite(j).table1779() = 0;
  uint8 v2; v2 = Sprite(k).table157c() & 1;
  uint8 v3; v3 = r0;
  uint8 v4; v4 = kSpr035_Yoshi_YoshiFireballInitialXSpeed[r0];
  ExtSprite(j).xspeed() = v2 ? -v4 : v4;
  ExtSprite(j).yspeed() = kSpr035_Yoshi_YoshiFireballInitialYSpeed[v3];
  ExtSprite(j).decrementing_table176f() = -96;
}

void Spr035_Yoshi_01F2DF(uint8 j) {  // 01f2df
  AudioManager::PlaySfx1(32);
  if ((Sprite(j).property_bits1686() & 0x40) != 0) {
    Sprite(j).spriteid() = kGenericSpriteToSpawnTable[Sprite(j).spriteid()];
    InitializeNormalSpriteRAMTables_YXPPCCCTAndPropertyTables(j);
  }
}

void Spr035_Yoshi_01F309() {  // 01f309
  timers.yoshi_tongue_is_out() = 18;
  AudioManager::PlaySfx3(33);
}

void Spr035_Yoshi_MouthState01_ExtendTongue(uint8 k) {  // 01f314
  uint8 v1; v1 = Sprite(k).table151c() + 3;
  Sprite(k).table151c() = v1;
  if (v1 >= 0x20) {
    Sprite(k).decrementing_table1558() = 8;
    ++Sprite(k).table1594();
  }
  uint8 r13; r13 = Spr035_Yoshi_01F3FE(k);
  Spr035_Yoshi_01F4B2(k, r13);
}

void Spr035_Yoshi_MouthState02_RetractTongue(uint8 k) {  // 01f332
  uint8 v5;

  if (!Sprite(k).decrementing_table1558()) {
    int8 v1; v1 = Sprite(k).table151c() - 4;
    if (v1 < 0) {
      Sprite(k).table151c() = 0;
      Sprite(k).table1594() = 0;
      uint8 v2; v2 = Sprite(k).table160e();
      if ((v2 & 0x80) == 0) {
        if ((Sprite(v2).property_bits1686() & 2) != 0) {
          Sprite(v2).current_status() = 7;
          yoshi.swallow_timer() = -1;
          if (Sprite(v2).spriteid() < 0xD)
            Sprite(v2).spriteid() = kGenericSpriteToSpawnTable[Sprite(v2).spriteid()];
        } else {
          Sprite(v2).current_status() = 0;
          Sprite(k).decrementing_table1564() = 27;
          Sprite(k).table160e() = -1;
          uint8 r0; r0 = v2;
          if (Sprite(v2).spriteid() == 0x9D && Sprite(v2).table00c2() == 3) {
            Sprite(v2).spriteid() = 116;
            Sprite(v2).property_bits167a() |= 0x40;
          }
          uint8 v3; v3 = Sprite(v2).spriteid();
          if (v3 == 0x81) {
            v3 = kSprXXX_PowerUps_ChangingItemSprite[(Sprite(v2).table187b() >> 6) & 3];
            Sprite(r0).spriteid() = v3;
          }
          uint8 v4; v4 = r0;
          if (Sprite(v4).property_bits167a() & 0x40) {
            Sprite(v4).table00c2() = 0;
            SprXXX_PowerUps_01C4BF(v4);
            Sprite(k).table1602() = kSpr035_Yoshi_DATA_01F3D9[yoshi.ducking_flag()];
          } else if (v3 == 126 && (v5 = Sprite(v4).table00c2()) != 0) {
            if (v5 == 2) {
              player.current_state() = 8;
              AudioManager::PlaySfx3(3);
            }
            Spr035_Yoshi_01F6CD(v4);
          } else {
            Spr035_Yoshi_HandleYoshiSwallowingSomething();
          }
        }
      }
    } else {
      Sprite(k).table151c() = v1;
    }
  }
  uint8 r13; r13 = Spr035_Yoshi_01F3FE(k);
  Spr035_Yoshi_01F4B2(k, r13);
}

uint8 Spr035_Yoshi_01F3FE(uint8 k) {  // 01f3fe
  uint8 r13; r13 = 0;
  if (yoshi.in_pipe() | Sprite(k).yoffscreen_flag() | Sprite(k).xoffscreen_flag())
    return r13;
  uint8 v1; v1 = Sprite(k).table1602();
  misc.scratch7e185e() = kSpr035_Yoshi_DATA_01F61A[v1];
  uint8 r1; r1 = Sprite(k).ypos_lo() + misc.scratch7e185e() - mirror.current_layer1_ypos();
  if (!Sprite(k).table157c())
    v1 += 8;
  r13 = kSpr035_Yoshi_DATA_01F60A[v1];
  int t; t = (uint8)(Sprite(k).xpos_lo() - mirror.current_layer1_xpos()) + r13;
  uint8 r0; r0 = t;
  if (Sprite(k).table157c() ? !(t & 0x100) : (t & 0x100))
    return r13;
  uint8 r7; r7 = Sprite(k).table157c();
  uint8 Reg = SnesDivide(Sprite(k).table151c() << 8, 4) >> 8;
  if (r7 & 1)
    Reg = -Reg;
  uint8 r5; r5 = Reg;
  uint8 n = 4;
  uint8 v3; v3 = 12;
  do {
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v3);
    oam->xpos = r0;
    uint16 t; t = r5 + r0;
    r0 = t;
    if (sign8(r5) ? (t & 0x100) == 0 : (t & 0x100) != 0)
      break;
    oam->ypos = r1;
    int8 v6; v6 = 118;
    if (!n)
      v6 = 102;
    oam->charnum = v6;
    int8 v7; v7 = 9;
    if (!(r7 & 1))
      v7 = 73;
    oam->flags = sprites.tile_priority() | v7;
    sprites.oamtile_size_buffer()[v3 >> 2] = 0;
    v3 += 4;
    --n;
  } while ((n & 0x80) == 0);
  return r13;
}

void Spr035_Yoshi_01F4B2(uint8 k, uint8 r13) {  // 01f4b2
  int8 v8;
  CollInfo ci;

  if ((Sprite(k).table160e() & 0x80) != 0) {
    if ((r13 & 0x80) != 0)
      v8 = r13 - Sprite(k).table151c();
    else
      v8 = Sprite(k).table151c() + r13;
    SetHiLo(&ci.r8, &ci.r0, GetSprXPos(k) + (int8)v8);
    SetHiLo(&ci.r9, &ci.r1, GetSprYPos(k) + (uint8)(misc.scratch7e185e() + 2));
    ci.r2 = 8;
    ci.r3 = 4;
    for (int i = SpritePool::LastIndex(); i >= 0; --i) {
      sprites.second_tracked_sprite_index() = static_cast<uint8>(i);
      if (i != sprites.current_slotid() && (Sprite(k).table160e() & 0x80) != 0 && Sprite(i).current_status() >= 8 && !Sprite(i).table1632()) {
        Spr035_Yoshi_TryEatSprite(k, static_cast<uint8>(i), &ci);
      }
    }
    CheckBerryTileCollisionWithYoshiTongue(&ci);
  } else {
    uint8 v2;
    if ((r13 & 0x80) != 0)
      v2 = r13 - Sprite(k).table151c();
    else
      v2 = Sprite(k).table151c() + r13;
    uint8 j = Sprite(k).table160e();
    SetSprXPos(j, GetSprXPos(k) + (int8)(v2 - 4));
    uint8 r0; r0 = -4;
    if ((Sprite(j).property_bits1662() & 0x40) == 0 && (Sprite(j).property_bits190f() & 0x20) != 0)
      r0 = -8;
    uint8 v6; v6 = misc.scratch7e185e() + r0;
    SetSprYPos(j, GetSprYPos(k) + (int8)v6);
    Sprite(j).yspeed() = 0;
    Sprite(j).xspeed() = 0;
    Sprite(j).table15d0() = 1;
  }
}

void Spr035_Yoshi_TryEatSprite(uint8 k, uint8 j, CollInfo *ci) {  // 01f58e
  Hitbox::GetSpriteClippingA(j, ci);
  if (Hitbox::CheckContactLegacy(ci)) {
    if (Sprite(j).property_bits1686() & 1) {
      AudioManager::PlaySfx1(1);
      return;
    }
    if (Sprite(j).spriteid() == 112) {
      misc.scratch7e185e() = j;
      uint8 r13; r13 = Spr070_Pokey_RemovePokeySegment(j, ci->r1 - Sprite(j).ypos_lo());
      j = FindFreeNormalSpriteSlot_HighPriority();
      if ((j & 0x80) != 0)
        return;
      Sprite(j).current_status() = 8;
      Sprite(j).spriteid() = 112;
      SetSprXPos(j, PAIR16(ci->r8, ci->r0));
      SetSprYPos(j, PAIR16(ci->r9, ci->r1));
      InitializeNormalSpriteRAMTables(j);
      Sprite(j).table00c2() = r13 & Sprite(misc.scratch7e185e()).table00c2();
      Sprite(j).table1534() = 1;
    }
    Sprite(k).table160e() = j;
    Sprite(k).table1594() = 2;
    Sprite(k).decrementing_table1558() = 10;
  }
}

void Spr035_Yoshi_01F622(uint8 k) {  // 01f622
  if (!(game_flags.sprites_locked() | Sprite(k).decrementing_table163e())) {
    for (int v1 = SpritePool::LastIndex(); v1 >= 0; --v1) {
      sprites.second_tracked_sprite_index() = static_cast<uint8>(v1);
      if (((counters.global_frames() ^ v1) & 1) == 0 && v1 != Sprite(k).table160e() && v1 != sprites.current_slotid() && Sprite(v1).current_status() >= 8 &&
          Sprite(v1).current_status() != 9 && !(Sprite(v1).table1632() | Sprite(v1).table15d0() | Sprite(v1).property_bits167a() & 2)) {
        Spr035_Yoshi_01F668(k, static_cast<uint8>(v1));
      }
    }
  }
}

void Spr035_Yoshi_01F668(uint8 k, uint8 j) {  // 01f668
  CollInfo ci;
  uint8 v6;
  uint8 ka = k;
  uint8 r0;
  Hitbox::GetSpriteClippingB(j, &ci);
  Hitbox::GetSpriteClippingA(k, &ci);
  if (Hitbox::CheckContactLegacy(&ci)) {
    uint8 v2; v2 = Sprite(j).spriteid();
    if (v2 != 0x9D) {
      if (v2 == 21 || v2 == 22) {
        if (!Sprite(j).table164a()) {
LABEL_9:
          KickHelplessSprite(j);
          return;
        }
      } else if (v2 < 4 && v2 != 2 && (Sprite(j).decrementing_table163e() & 0x80) != 0) {
        goto LABEL_9;
      }
      if (Sprite(j).spriteid() != 0xBF || !sign8(player.ypos() - Sprite(j).ypos_lo() + 24)) {
        uint8 v3; v3 = Sprite(j).spriteid();
        if (v3 == 126) {
          uint8 v4; v4 = Sprite(j).table00c2();
          if (v4) {
            if (v4 == 2) {
              player.current_state() = 8;
              AudioManager::PlaySfx3(3);
            }
            Spr035_Yoshi_01F6CD(j);
          }
        } else if ((v3 != 78 && v3 != 77 || Sprite(j).table00c2() >= 2) && !sign8(ci.r5 + 13 - ci.r1)) {
          if (Sprite(j).current_status() != 10 ||
              (r0 = CheckPlayerPositionRelativeToSprite_Bank01_X(j), v6 = Sprite(j).xspeed(), k = ka, ((4 * v6 + __CFSHL__(v6, 1)) & 1) == r0)) {
            if (!timers.star_power()) {
              Sprite(k).decrementing_table163e() = 16;
              AudioManager::PlaySfx2(3);
              AudioManager::PlaySfx3(19);
              Sprite(k).table00c2() = 2;
              player.riding_yoshi_flag() = 0;
              player.yspeed() = -64;
              player.xspeed() = 0;
              Sprite(k).xspeed() = kSpr035_Yoshi_PanicXSpeed[CheckPlayerPositionRelativeToSprite_Bank01_X(k)];
              Sprite(k).table1594() = 0;
              Sprite(k).table151c() = 0;
              timers.yoshi_tongue_init() = 0;
              yoshi.carry_over_levels_flag() = 0;
              timers.player_hurt() = 48;
              Spr035_Yoshi_01EDCC(k);
            }
          }
        }
      }
    }
  }
}

void Spr035_Yoshi_01F6CD(uint8 j) {  // 01f6cd
  extra_state.unusedram_7e14aa_ref() = 64;
  yoshi.yoshi_has_wings() = 2;
  Sprite(j).current_status() = 0;
}

void PrepareToHatchNormalSpriteYoshiEgg_Entry2(uint8 k) {  // 01f74c
  Sprite(k).current_status() = 8;
  PrepareToHatchNormalSpriteYoshiEgg(k);
}

void PrepareToHatchNormalSpriteYoshiEgg(uint8 k) {  // 01f751
  Sprite(k).decrementing_table1540() = 32;
  AudioManager::PlaySfx3(10);
}

void Spr02C_YoshiEgg(uint8 k) {  // 01f764
  if (Sprite(k).table187b()) {
    if (!CheckIfNormalSpriteOffScreen(k)) {
      if ((uint8)(player.current_xpos() - GetSprXPos(k) + 32) < 0x40) {
        Sprite(k).table187b() = 0;
        PrepareToHatchNormalSpriteYoshiEgg(k);
        Sprite(k).table151c() = yoshi.stray_yoshi_flag() ? 120 : 45;
      }
    }
    GenericGFXRtDraw1Tile16x16(k);
    get_OamEnt(oam_state.buf(), Sprite(k).oamindex())[64].charnum = 0;
  } else {
    uint8 v2; v2 = Sprite(k).decrementing_table1540();
    if (v2) {
      uint8 v3; v3 = v2 >> 3;
      uint8 v8; v8 = kSpr02C_YoshiEgg_YoshiEggTiles[v3];
      uint8 v7; v7 = kSpr02C_YoshiEgg_DATA_01F75C[v3];
      GenericGFXRtDraw1Tile16x16(k);
      uint8 v4; v4 = Sprite(k).oamindex();
      OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v4);
      oam[64].flags = v7 | oam[64].flags & 0xFE;
      oam[64].charnum = v8;
    } else {
      Spr02C_YoshiEgg_01F7C8(k);
      uint8 v6; v6 = Sprite(k).table151c();
      Sprite(k).spriteid() = v6;
      if (v6 == 53) {
        InitializeNormalSpriteRAMTables(k);
        ProcessStunnedNormalSprite_StunnedBabyYoshi_01A2B5(k);
      } else if (v6 == 45) {
        Sprite(k).current_status() = 9;
        uint8 v9; v9 = Sprite(k).table15f6() & 0xE;
        InitializeNormalSpriteRAMTables(k);
        Sprite(k).table15f6() = v9 | Sprite(k).table15f6() & 0xF1;
      } else {
        InitializeNormalSpriteRAMTables(k);
      }
    }
  }
}

void Spr02C_YoshiEgg_01F7C8(uint8 k) {  // 01f7c8
  if (!CheckIfNormalSpriteOffScreen(k)) {
    uint8 r0; r0 = Sprite(k).xpos_lo();
    uint16 r2w = GetSprYPos(k);
    uint8 v1; v1 = 3;
    uint8 j = 11;
    while (1) {
      if (!MinorExtSprite(j).spriteid()) {
LABEL_8:
        MinorExtSprite(j).spriteid() = 3;
        MinorExtSprite(j).xpos_lo() = kSpr02C_YoshiEgg_EggShellInitialXPosLo[v1] + r0;
        MinorExtSprite(j).ypos_lo() = kSpr02C_YoshiEgg_EggShellInitialYPosLo[v1] + r2w;
        MinorExtSprite(j).ypos_hi() = r2w >> 8;
        MinorExtSprite(j).yspeed() = kSpr02C_YoshiEgg_EggShellInitialYSpeed[v1];
        MinorExtSprite(j).xspeed() = kSpr02C_YoshiEgg_EggShellInitialXSpeed[v1];
        MinorExtSprite(j).timer() = (v1-- << 6) | 0x28;
        if ((v1 & 0x80) != 0)
          return;
      }
      if ((--j & 0x80) != 0) {
        if ((--sprites.mextspr_slot_to_overwrite() & 0x80) != 0)
          sprites.mextspr_slot_to_overwrite() = 11;
        j = sprites.mextspr_slot_to_overwrite();
        goto LABEL_8;
      }
    }
  }
}

void Spr012_Unused_Init(uint8 k) {  // 01f875
  Sprite(k).table1534() = SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
}

void Spr012_Unused_Init_Return(uint8 k) {  // 01f87b
  ;
}

void SprXXX_Eeries_Init(uint8 k) {  // 01f87c
  Sprite(k).xspeed() = kSprXXX_Eeries_Init_XSpeed[CheckPlayerPositionRelativeToSprite_Bank01_X(k)];
  SprXXX_Eeries_Init_SetInitialFrameCounter(k);
}

void SprXXX_Eeries_Init_SetInitialFrameCounter(uint8 k) {  // 01f884
  Sprite(k).table1570() = GetRand();
}

void SprXXX_Eeries(uint8 k) {  // 01f890
  if (Sprite(k).current_status() == 8 && !game_flags.sprites_locked()) {
    UpdateNormalSpritePosition_X(k);
    if (Sprite(k).spriteid() == 57) {
      uint8 v1; v1 = Sprite(k).table00c2() & 1;
      Sprite(k).yspeed() = kGenericNormalSpriteAccelerationTable[v1] + Sprite(k).yspeed();
      if (Sprite(k).yspeed() == kSprXXX_Eeries_YSpeed[v1])
        ++Sprite(k).table00c2();
      UpdateNormalSpritePosition_Y(k);
      SubOffscreen_Bank01_Entry4(k);
    } else {
      SubOffscreen_Bank01_Entry1(k);
    }
    CheckPlayerToNormalSpriteCollision(k);
    SetNormalSpriteAnimationFrame(k);
  }
  SetFacingDirectionBasedOnSpeed(k);
  GenericGFXRtDraw1Tile16x16(k);
}

void SprXXX_NonBossBoos_BigBooEntry(uint8 k) {  // 01f8d5
  SubOffscreen_Bank01_Entry2(k);
  sub_1F8E1(k, 0x20);
}

void SprXXX_NonBossBoos_BooEntry(uint8 k) {  // 01f8dc
  SubOffscreen_Bank01_Entry1(k);
  sub_1F8E1(k, 0x10);
}

void sub_1F8E1(uint8 k, uint8 a) {  // 01f8e1
  misc.scratch7e18b6() = a;
  if (Sprite(k).current_status() == 8 && !game_flags.sprites_locked()) {
    uint8 v2; v2 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
    if (!Sprite(k).decrementing_table1540()) {
      Sprite(k).decrementing_table1540() = 32;
      if (Sprite(k).table00c2() && (uint8)(player.current_xpos() - GetSprXPos(k) + 10) < 0x14)
        goto LABEL_13;
      Sprite(k).table00c2() = (v2 == player.facing_direction());
    }
    if ((uint8)(player.current_xpos() - GetSprXPos(k) + 10) >= 0x14) {
      uint8 v3; v3 = Sprite(k).decrementing_table15ac();
      if (v3) {
LABEL_25:
        if (v3 == 16) {
          Sprite(k).table157c() ^= 1;
          v3 = 16;
        }
        Sprite(k).table1602() = kSprXXX_NonBossBoos_DATA_01F8D1[v3 >> 3];
        goto LABEL_28;
      }
      if (v2 != Sprite(k).table157c()) {
        v3 = 31;
        Sprite(k).decrementing_table15ac() = 31;
        goto LABEL_25;
      }
    }
LABEL_13:
    Sprite(k).table1602() = 0;
    if (Sprite(k).table00c2()) {
      Sprite(k).table1602() = 3;
      uint8 v5; v5 = Sprite(k).spriteid();

      int8 v4; v4 = 3;
      if (v5 != 40)
        v4 = v5 != 0xAF;
      if ((counters.global_frames() & (uint8)v4) == 0) {
        if (!++Sprite(k).table1570())
          Sprite(k).decrementing_table1558() = 32;
        if (Sprite(k).xspeed())
          Sprite(k).xspeed() += (int8)Sprite(k).xspeed() < 0 ? 1 : -1;
        if (Sprite(k).yspeed())
          Sprite(k).yspeed() += (int8)Sprite(k).yspeed() < 0 ? 1 : -1;
      }
      goto LABEL_33;
    }
LABEL_28:
    Sprite(k).table1570() = 0;
    if ((counters.global_frames() & 7) == 0) {
      uint8 v8; v8 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
      uint8 v9; v9 = Sprite(k).xspeed();
      if (v9 != kSprXXX_NonBossBoos_MaxSpeed[v8])
        Sprite(k).xspeed() = kGenericNormalSpriteAccelerationTable[v8] + v9;
      int8 v20; v20 = player.current_ypos();
      bool v10; v10 = (uint8)player.current_ypos() >= misc.scratch7e18b6();
      LOBYTE(player.current_ypos()) = player.current_ypos() - misc.scratch7e18b6();
      int8 v18; v18 = HIBYTE(player.current_ypos());
      HIBYTE(player.current_ypos()) -= !v10;
      uint8 v11; v11 = CheckPlayerPositionRelativeToSprite_Bank01_Y(k);
      HIBYTE(player.current_ypos()) = v18;
      LOBYTE(player.current_ypos()) = v20;
      uint8 v12; v12 = Sprite(k).yspeed();
      if (v12 != kSprXXX_NonBossBoos_MaxSpeed[v11])
        Sprite(k).yspeed() = kGenericNormalSpriteAccelerationTable[v11] + v12;
    }
LABEL_33:
    UpdateNormalSpritePosition_X(k);
    UpdateNormalSpritePosition_Y(k);
  }
  if (Sprite(k).spriteid() == 0xAF) {
    int8 v13; v13 = Sprite(k).xspeed();
    if (v13 < 0)
      v13 = -v13;
    uint8 v14; v14 = 0;
    if ((uint8)v13 >= 8) {
      if (Sprite(k).current_status() == 8) {
        CheckPlayerToNormalSpriteCollision(k);
        v14 = 0;
      }
    } else {
      int8 v21; v21 = v13;
      uint8 v19; v19 = Sprite(k).property_bits1662();
      uint8 v17; v17 = Sprite(k).property_bits167a();
      Sprite(k).property_bits167a() = v17 | 0x80;
      Sprite(k).property_bits1662() = 12;
      SolidSpriteBlock(k);
      Sprite(k).property_bits167a() = v17;
      Sprite(k).property_bits1662() = v19;
      v14 = 1;
      if ((uint8)v21 < 4)
        v14 = 2;
    }
    Sprite(k).table1602() = v14;
    GenericGFXRtDraw1Tile16x16(k);
    uint8 v15; v15 = Sprite(k).table1602();
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    oam[64].charnum = kSprXXX_NonBossBoos_BooBlockTiles[v15];
    oam[64].flags = kSprXXX_NonBossBoos_BooBlockProp[v15] | oam[64].flags & 0xF1;
  } else {
    if (Sprite(k).current_status() == 8)
      CheckPlayerToNormalSpriteCollision(k);
    NormalSpriteBooDraw(k);
  }
}

void Spr0A7_IggyBall(uint8 k) {  // 01fa58
  GenericGFXRtDraw1Tile16x16(k);
  uint8 r0; r0 = kSpr0A7_IggyBall_XFlip[Sprite(k).table157c()];
  uint8 v1; v1 = Sprite(k).oamindex();
  uint8 v2; v2 = (counters.local_frames() >> 2) & 3;
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v1);
  oam[64].charnum = kSpr0A7_IggyBall_Tiles[v2];
  oam[64].flags = r0 ^ kSpr0A7_IggyBall_Prop[v2];
  if (!game_flags.sprites_locked()) {
    Sprite(k).xspeed() = kSpr0A7_IggyBall_XSpeed[Sprite(k).table157c()];
    UpdateNormalSpritePosition_X(k);
    UpdateNormalSpritePosition_Y(k);
    if (sign8(Sprite(k).yspeed() - 64))
      Sprite(k).yspeed() += 4;
    if (Spr0A7_IggyBall_CheckTiltingPlatformCollision(k).retval)
      Sprite(k).yspeed() = -16;
    CheckPlayerToNormalSpriteCollision(k);
    if (Sprite(k).ypos_lo() >= 0x44 && Sprite(k).ypos_lo() < 0x50)
      SprStatus02_Dead_SetNorSprStatus04(k);
  }
}

void Spr029_KoopaKids(uint8 k) {  // 01fac1
  switch (Sprite(k).table00c2()) {
  case 0x00:
  case 0x01:
  case 0x02: Spr029_KoopaKid_MortonRoyLudwig(k); break;
  case 0x03:
  case 0x04: Spr029_KoopaKid_IggyLarry(k); break;
  case 0x05:
  case 0x06: Spr029_KoopaKid_WendyLemmy(k); break;
  default: break;
  }
}

void Spr029_KoopaKid_IggyLarry(uint8 k) {  // 01faf5
  PointU16 pt;
  if (!(Sprite(k).decrementing_table154c() | game_flags.sprites_locked())) {
    uint8 r0; r0 = CheckPlayerPositionRelativeToSprite_Bank01_X(k);
    if (((4 * (uint8)misc.m7_rotation() + __CFSHL__(misc.m7_rotation(), 1)) & 1) == r0 && (++Sprite(k).table1534() & 0x7F) == 0)
      Sprite(k).decrementing_table1564() = 127;
  }
  Sprite(k).xoffscreen_flag() = 0;
  uint8 v1; v1 = Sprite(k).decrementing_table163e();
  if (v1) {
    if (v1 == 1) {
      ++misc.currently_active_boss_end_cutscene();
      timers.end_level() = -1;
      AudioManager::PlayMusic(11);
      Sprite(k).current_status() = 0;
    }
    return;
  }
  InitializeNormalSpriteRAMTables_PropertyTables(k);
  if (!game_flags.sprites_locked()) {
    if (Sprite(k).table160e()) {
      UpdateNormalSpritePosition_X(k);
      UpdateNormalSpritePosition_Y(k);
      if (sign8(Sprite(k).yspeed() - 64))
        Sprite(k).yspeed() += 2;
      if ((int8)Sprite(k).ypos_lo() >= 88) {
        AudioManager::PlaySfx3(32);
        Sprite(k).decrementing_table163e() = 80;
        DespawnNonBossSprites();
      }
      pt = PointU16{ .x = Sprite(k).xpos_lo() , .y = Sprite(k).ypos_lo() };
      goto LABEL_35;
    }
    UpdateNormalSpritePosition_X(k);
    if (!(Sprite(k).decrementing_table1564() | counters.global_frames() & 0x1F)) {
      uint8 v8; v8 = Sprite(k).table157c();
      SprXXX_Generic_Init_MakeSpriteFacePlayer(k);
      if (v8 != Sprite(k).table157c())
        Sprite(k).decrementing_table15ac() = 16;
    }
    Sprite(k).yspeed() = 0;
    Sprite(k).xspeed() = 0;
    uint8 r0; r0 = (uint8)(misc.m7_rotation() + ((misc.m7_rotation() & 0x80) != 0 ? 8 : 0)) >> 4;
    uint8 r1; r1 = -r0 & 0xF;
    uint8 v2;
    if (Sprite(k).decrementing_table154c()) {
      uint8 v3;
      if (HIBYTE(misc.m7_rotation()))
        v3 = kSpr029_KoopaKid_IggyLarry_HurtXSpeed[r1 + 8];
      else
        v3 = -kSpr029_KoopaKid_IggyLarry_HurtXSpeed[r0 + 8];
      v2 = 4 * v3;
    } else if (HIBYTE(misc.m7_rotation())) {
      if (Sprite(k).xpos_lo() >= 0x78)
        v2 = -1;
      else
        v2 = 1;
    } else if (Sprite(k).xpos_lo() < 0x78) {
      v2 = 1;
    } else {
      v2 = -1;
    }
    Sprite(k).xspeed() = v2;
    ++Sprite(k).table1570();
    if (Sprite(k).xspeed())
      ++Sprite(k).table1570();
    Sprite(k).table1602() = kSpr029_KoopaKid_IggyLarry_WalkingAnimationFrames[(Sprite(k).table1570() >> 2) & 0xF];
  }
  pt = Spr029_KoopaKid_IggyLarry_01FD50(k);

  Spr029_KoopaKid_IggyLarry_01FC62(k, pt);
LABEL_35:;
  uint8 v4; v4 = Sprite(k).decrementing_table154c();
  if (v4) {
    if (v4 >= 0x10 || v4 < 8) {
      Sprite(k).table1602() = 3;
      Spr029_KoopaKid_IggyLarry_Draw(k, pt);
    } else {
      Spr029_KoopaKid_IggyLarry_InShellDraw(k, pt);
    }
  } else {
    uint8 v9; v9 = Sprite(k).table157c();
    uint8 v5; v5 = Sprite(k).decrementing_table15ac();
    if (v5) {
      if (v5 >= 8)
        Sprite(k).table157c() ^= 1;
      Sprite(k).table1602() = 6;
    }
    uint8 v6; v6 = Sprite(k).decrementing_table1564();
    if (v6) {
      uint8 v7; v7 = Sprite(k).decrementing_table1564();
      Sprite(k).table1602() = kSpr029_KoopaKid_IggyLarry_ThrowingAnimationFrames[v6 >> 3];
      if (v7 == 40 && !game_flags.sprites_locked())
        Spr029_KoopaKid_IggyLarry_ThrowBall(k, pt);
    }
    Spr029_KoopaKid_IggyLarry_Draw(k, pt);
    Sprite(k).table157c() = v9;
  }
}

void Spr029_KoopaKid_IggyLarry_01FC62(uint8 k, PointU16 pt) {  // 01fc62
  if (!player.current_state() && !Sprite(k).table160e()) {
    if (Sprite(k).xpos_lo() < 0x20 || Sprite(k).xpos_lo() >= 0xD8) {
      Sprite(k).xpos_lo() = pt.x;
      Sprite(k).ypos_lo() = pt.y;
      ++Sprite(k).table160e();
    }
    CollInfo ci = { 
      .r0 = (uint8)(pt.x - 8),
      .r1 = (uint8)(pt.y + 96),
      .r2 = 15,
      .r3 = 12,
      .r4 = (uint8)(player.on_screen_pos_x() + 2),
      .r5 = (uint8)(player.on_screen_pos_y() + 16),
      .r6 = 12, .r7 = 14, .r8 = 0, .r9 = 0, .r10 = 0, .r11 = 0 };
    if (Hitbox::CheckContactLegacy(&ci)) {
      if (!Sprite(k).decrementing_table1558()) {
        Sprite(k).decrementing_table1558() = 8;
        if (player.in_air_flag()) {
          AudioManager::PlaySfx3(40);
          BoostMarioSpeed();
          uint8 v3; v3 = Sprite(k).xpos_lo();
          uint8 v2; v2 = Sprite(k).ypos_lo();
          Sprite(k).xpos_lo() = pt.x - 8;
          Sprite(k).ypos_lo() = pt.y - 16;
          Sprite(k).xoffscreen_flag() = 0;
          SpawnContactEffectFromAbove(k);
          Sprite(k).ypos_lo() = v2;
          Sprite(k).xpos_lo() = v3;
          if (!Sprite(k).decrementing_table154c())
            Sprite(k).decrementing_table154c() = 24;
        } else {
          DamagePlayer_Hurt();
        }
      }
    } else {
      for (uint8 i = 10; i != 7; --i) {
        sprites.second_tracked_sprite_index() = i;
        if (ExtSprite(i).spriteid() == 5) {
          uint8 r4; r4 = ExtSprite(i).xpos_lo() - mirror.current_layer1_xpos();
          uint8 r5; r5 = ExtSprite(i).ypos_lo() - mirror.current_layer1_ypos();
          ci = CollInfo{ 
            .r0 = (uint8)(pt.x - 8),
            .r1 = (uint8)(pt.y + 96),
            .r2 = 15,
            .r3 = 12,
            .r4 = r4, .r5 = r5, .r6 = 8, .r7 = 8, .r8 = 0, .r9 = 0, .r10 = 0, .r11 = 0 };
          if (Hitbox::CheckContactLegacy(&ci)) {
            ExtSprite(i).spriteid() = 1;
            ExtSprite(i).decrementing_table176f() = 15;
            AudioManager::PlaySfx1(1);
            Sprite(k).decrementing_table154c() = 16;
          }
        }
      }
    }
  }
}

PointU16 Spr029_KoopaKid_IggyLarry_01FD50(uint8 k) {  // 01fd50
  uint16 temp14b4 = GetSprXPos(k) + 8;
  uint16 temp14b6 = GetSprYPos(k) + 47;
  misc.m7_rotation() = ((misc.m7_rotation() ^ 0x1FF) + 1) & 0x1FF;
  CheckPlatformCollRet cpcr = CheckTiltingPlatformCollision(temp14b4, temp14b6);
  misc.m7_rotation() = ((misc.m7_rotation() ^ 0x1FF) + 1) & 0x1FF;
  if (cpcr.out_of_bounds) {
    cpcr.pt = PointU16{ .x = Sprite(k).xpos_lo() , .y = Sprite(k).ypos_lo() };
  }
  return cpcr.pt;
}

void Spr029_KoopaKid_IggyLarry_ThrowBall(uint8 k, PointU16 pt) {  // 01fda7
  uint8 j = 5;
  while (Sprite(j).current_status()) {
    if ((--j & 0x80) != 0) {
      j = FindFreeNormalSpriteSlot_HighPriority();
      if ((j & 0x80) != 0)
        return;
      break;
    }
  }
  AudioManager::PlaySfx1(32);
  Sprite(j).current_status() = 8;
  Sprite(j).spriteid() = -89;
  InitializeNormalSpriteRAMTables(j);
  uint8 v2; v2 = Sprite(k).table157c();
  Sprite(j).table157c() = v2;
  SetSprXPos(j, (uint8)(kSpr029_KoopaKid_IggyLarry_BallXDisp[v2] + (uint8)pt.x - 8));
  SetSprYPos(j, (uint8)pt.y - 24);
}

void Spr029_KoopaKid_IggyLarry_Draw(uint8 k, PointU16 pt) {  // 01febc
  uint8 v1; v1 = Sprite(k).table00c2();
  uint8 r13; r13 = *((uint8 *)kSpr029_KoopaKid_IggyLarry_TileSize + v1 + 1);
  uint8 r5; r5 = v1;
  uint8 v2; v2 = Sprite(k).oamindex();
  uint8 v3; v3 = Sprite(k).table157c();
  int8 v4; v4 = v3 & 1;
  uint8 v5; v5 = v3 >> 1;
  int8 v6; v6 = 0;
  if (v4)
    v6 = 0x80;
  uint8 r2; r2 = ((uint8)((v5 >> 1) + v6) >> 1) & 0x40 ^ 0x40;
  uint8 r3; r3 = 4 * Sprite(k).table1602();
  int8 v7; v7 = 3;
  int8 v13;
  do {
    v13 = v7;
    uint8 v8; v8 = r3 + v7;
    uint8 v12; v12 = v8;
    if (r2)
      v8 += 48;
    OamEnt *oam; oam = get_OamEnt(oam_state.buf(), v2);
    oam[64].xpos = kSpr029_KoopaKid_IggyLarry_XDisp[v8] + pt.x - 8;
    oam[64].ypos = kSpr029_KoopaKid_IggyLarry_YDisp[v12] + pt.y + 96;
    uint8 v10; v10 = kSpr029_KoopaKid_IggyLarry_Tiles[v12];
    oam[64].charnum = v10;
    if (r5 == 3 && v10 < 5)
      oam[64].charnum = kSpr029_KoopaKid_IggyLarry_IggyTiles[v10 >> 1];
    uint8 v11; v11 = r13;
    if (oam[64].charnum >= 0x4A)
      v11 = 53;
    oam[64].flags = r2 | v11;
    sprites.oamtile_size_buffer()[(v2 >> 2) + 64] = *((uint8 *)kSpr029_KoopaKid_IggyLarry_TileSize + (v12 & 3));
    v2 += 4;
    v7 = v13 - 1;
  } while (v7 >= 0);
  FinishOAMWrite(k, 0xFF, 3);
}

void Spr029_KoopaKid_IggyLarry_InShellDraw(uint8 k, PointU16 pt) {  // 01ff5b
  uint8 r13; r13 = *((uint8 *)kSpr029_KoopaKid_IggyLarry_TileSize + Sprite(k).table00c2() + 1);
  OamEnt *oam; oam = get_OamEnt(oam_state.buf(), 0x70);
  oam[64].xpos = pt.x - 8;
  oam[64].ypos = pt.y + 96;
  uint8 v2; v2 = (counters.local_frames() >> 1) & 3;
  oam[64].charnum = kSpr029_KoopaKid_IggyLarry_InShellTiles[v2];
  oam[64].flags = r13 | kSpr029_KoopaKid_IggyLarry_InShellProp[v2] | 0x30;
  sprites.oamtile_size_buffer()[92] = 2;
}

CheckPlatformCollRet Spr0A7_IggyBall_CheckTiltingPlatformCollision(uint8 k) {  // 01ff98
  uint16 temp14b4 = GetSprXPos(k) + 8;
  uint16 temp14b6 = GetSprYPos(k) + 15;
  return CheckTiltingPlatformCollision(temp14b4, temp14b6);
}

