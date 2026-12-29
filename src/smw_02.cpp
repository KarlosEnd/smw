#include "audio_manager.h"
#include "block_coin_sprite.h"
#include "boo_ring.h"
#include "bounce_sprite.h"
#include "camera.h"
#include "cluster_sprite.h"
#include "collision.h"
#include "consts.h"
#include "counters.h"
#include "ext_sprite.h"
#include "extra_state.h"
#include "funcs.h"
#include "game_flags.h"
#include "graphics.h"
#include "io.h"
#include "level.h"
#include "lunar_magic.h"
#include "minor_ext_sprite.h"
#include "mirror.h"
#include "misc_state.h"
#include "oam_buffer.h"
#include "overworld.h"
#include "pc_sprite_renderer.h"
#include "player.h"
#include "score_sprite.h"
#include "scroll_sprites.h"
#include "shooter_sprite.h"
#include "smoke_sprite.h"
#include "smw_rtl.h"
#include "sprite.h"
#include "sprite_state.h"
#include "timers.h"
#include "variables.h"
#include "yoshi.h"

static const uint8 kBobOmbExplosion_BombExplosionX[10] = {
    0x0, 0x8, 0x6, 0xfa, 0xf8, 0x6, 0x8, 0x0, 0xf8, 0xfa,
};
static const uint8 kBobOmbExplosion_BombExplosionY[10] = {
    0xf8, 0xfe, 0x6, 0x6, 0xfe, 0xfa, 0x2, 0x8, 0x2, 0xfa,
};
static const uint8 kGameMode14_InLevel_DATA_028178[87] = {
    0xf8, 0x38, 0x78, 0xb8, 0x0,  0x10, 0x20, 0xd0, 0xe0, 0x10, 0x40,
    0x80, 0xc0, 0x10, 0x10, 0x20, 0xb0, 0x20, 0x50, 0x60, 0xc0, 0xf0,
    0x80, 0xb0, 0x20, 0x60, 0xa0, 0xe0, 0x70, 0xf0, 0x70, 0xb0, 0xf0,
    0x10, 0x20, 0x50, 0x60, 0x90, 0xa0, 0xd0, 0xe0, 0x10, 0x20, 0x50,
    0x60, 0x90, 0xa0, 0xd0, 0xe0, 0x10, 0x20, 0x50, 0x60, 0x90, 0xa0,
    0xd0, 0xe0, 0x50, 0x60, 0xc0, 0xd0, 0x30, 0x40, 0x70, 0x80, 0xb0,
    0xc0, 0x30, 0x40, 0x70, 0x80, 0xb0, 0xc0, 0x40, 0x50, 0x80, 0x90,
    0xc8, 0xd8, 0x30, 0x40, 0xa0, 0xb0, 0x58, 0x68, 0xb0, 0xc0,
};
static const uint8 kGameMode14_InLevel_DATA_0281CF[87] = {
    0x70, 0x70, 0x70, 0x70, 0x20, 0x20, 0x20, 0x20, 0x20, 0x30, 0x30,
    0x30, 0x30, 0x70, 0x80, 0x80, 0x80, 0x90, 0x90, 0x90, 0xa0, 0x50,
    0x60, 0x60, 0x70, 0x70, 0x70, 0x70, 0x60, 0x60, 0x70, 0x70, 0x70,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x50, 0x50, 0x50,
    0x50, 0x50, 0x50, 0x50, 0x50, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x30, 0x30, 0x30, 0x30, 0x48, 0x48, 0x48, 0x48, 0x48,
    0x48, 0x58, 0x58, 0x58, 0x58, 0x58, 0x58, 0x70, 0x70, 0x78, 0x78,
    0x70, 0x70, 0x80, 0x80, 0x88, 0x88, 0xa0, 0xa0, 0xa0, 0xa0,
};
static const uint8 kGameMode14_InLevel_DATA_028226[87] = {
    0xe8, 0xe8, 0xe8, 0xe8, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4,
    0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4,
    0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xe4, 0xee, 0xee, 0xee, 0xee, 0xee,
    0xc0, 0xc2, 0xc0, 0xc2, 0xc0, 0xc2, 0xc0, 0xc2, 0xe0, 0xe2, 0xe0,
    0xe2, 0xe0, 0xe2, 0xe0, 0xe2, 0xc4, 0xa4, 0xc4, 0xa4, 0xc4, 0xa4,
    0xc4, 0xa4, 0xcc, 0xce, 0xcc, 0xce, 0xc8, 0xca, 0xc8, 0xca, 0xc8,
    0xca, 0xca, 0xc8, 0xca, 0xc8, 0xca, 0xc8, 0xcc, 0xce, 0xcc, 0xce,
    0xcc, 0xce, 0xcc, 0xce, 0xcc, 0xce, 0xcc, 0xce, 0xcc, 0xce,
};
static const uint8 kGameMode14_InLevel_DATA_0283C8[4] = {
    0x0,
    0x4,
    0x8,
    0xc,
};
static const uint8 kGameMode14_InLevel_DATA_0283CC[2] = {
    0xc,
    0x30,
};
static const uint8 kSpawnLavaSplash_InitialXSpeed[8] = {
    0x4, 0xfc, 0x6, 0xfa, 0x8, 0xf8, 0xa, 0xf6,
};
static const uint8 kSpawnLavaSplash_InitialYSpeed[8] = {
    0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe6, 0xe8, 0xea,
};
static const uint8 kSpawnLavaSplash_InitialAnimationFrameCounter[8] = {
    0x1f, 0x13, 0x10, 0x1c, 0x17, 0x1a, 0xf, 0x1e,
};
static const uint8 kSpawnBounceSprite_BlockBounceYSpeed[4] = {
    0xc0,
    0x0,
    0x0,
    0x40,
};
static const uint8 kSpawnBounceSprite_BlockBounceXSpeed[4] = {
    0x0,
    0x40,
    0xc0,
    0x0,
};
static const uint8 kSpawnBrickPieces_ylo[4] = {
    0x0,
    0x0,
    0x8,
    0x8,
};
static const uint8 kSpawnBrickPieces_xlo[4] = {
    0x0,
    0x8,
    0x0,
    0x8,
};
static const uint8 kSpawnBrickPieces_InitialYSpeed[4] = {
    0xfb,
    0xfb,
    0xfd,
    0xfd,
};
static const uint8 kSpawnBrickPieces_InitialXSpeed[4] = {
    0xff,
    0x1,
    0xff,
    0x1,
};
static const uint8 kSpawnBounceSprite_BlockBounce[9] = {
    0x0, 0x3, 0x0, 0x0, 0x1, 0x7, 0x0, 0x4, 0xa,
};
static const uint8 kSpawnBounceSprite_DATA_0288A1[2] = {
    0x35,
    0x78,
};
static const uint8 kSpawnBounceSprite_SpriteInBlock[34] = {
    0x0,  0x74, 0x75, 0x76, 0x77, 0x78, 0x0,  0x0,  0x79, 0x0,  0x3e, 0x7d,
    0x2c, 0x4,  0x81, 0x45, 0x80, 0x0,  0x74, 0x75, 0x76, 0x77, 0x78, 0x0,
    0x0,  0x79, 0x0,  0x3e, 0x7d, 0x2c, 0x4,  0x81, 0x45, 0x80,
};
static const uint8 kSpawnBounceSprite_StatusOfSprInBlk[17] = {
    0x0, 0x8, 0x8, 0x8, 0x8, 0x8, 0x0, 0x0, 0x8,
    0x0, 0x9, 0x8, 0x9, 0x9, 0x8, 0x8, 0x9,
};
static const uint8 kSpawnBounceSprite_DATA_0288D6[3] = {
    0x80,
    0x7e,
    0x7d,
};
static const uint8 kSpawnBounceSprite_DATA_0288D9[3] = {
    0x9,
    0x8,
    0x8,
};
static const uint8 kSpawnBounceSprite_DATA_028A42[2] = {
    0x6,
    0x2,
};
static const uint8 kGameMode14_InLevel_DATA_028AA9[8] = {
    0x7, 0x3, 0x3, 0x1, 0x1, 0x1, 0x1, 0x1,
};
static const uint8 kMinorExtendedSpriteOAMIndexes[12] = {
    0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x70, 0x74, 0x78, 0x7c,
};
static const uint8 kMExtSpr01_BrickPiece_Tiles[8] = {
    0x3c, 0x3d, 0x3d, 0x3c, 0x3c, 0x3d, 0x3d, 0x3c,
};
static const uint8 kMExtSpr01_BrickPiece_Flip[8] = {
    0x0, 0x0, 0x80, 0x80, 0x80, 0xc0, 0x40, 0x0,
};
static const uint8 kSpr035_Yoshi_DATA_028C09[2] = {
    0x40,
    0xc0,
};
static const uint8 kSpr035_Yoshi_DATA_028C0B[2] = {
    0xc,
    0xfc,
};
static const uint8 kSpr035_Yoshi_DATA_028C0D[2] = {
    0x0,
    0xff,
};
static const uint8 kMExtSpr0B_UnusedYoshiSmoke_Tiles[4] = {
    0x66,
    0x66,
    0x64,
    0x62,
};
static const uint8 kMExtSpr0A_BooStream_Tiles[12] = {
    0x88, 0xa8, 0xaa, 0x8c, 0x8e, 0xae, 0x88, 0xa8, 0xaa, 0x8c, 0x8e, 0xae,
};
static const uint8 kMExtSpr07_WaterSplash_Tiles[13] = {
    0x68, 0x68, 0x6a, 0x6a, 0x6a, 0x62, 0x62,
    0x62, 0x64, 0x64, 0x64, 0x64, 0x66,
};
static const uint8 kMExtSpr06_RipVanFishZ_Tiles[4] = {
    0xf1,
    0xf0,
    0xe1,
    0xe0,
};
static const uint8 kMExtSpr02_SmallStar_Tiles[6] = {
    0x66, 0x6e, 0xff, 0x6d, 0x6c, 0x5c,
};
static const uint8 kMExtSpr04_PodobooFire_Tiles[4] = {
    0xd7,
    0xc7,
    0xd6,
    0xc6,
};
static const uint8 kBounceSpr07_SpinningTurnBlock_YAcceleration[4] = {
    0x13,
    0x0,
    0x0,
    0xed,
};
static const uint8 kBounceSpr01_TurnBlock_YAcceleration[4] = {
    0x10,
    0x0,
    0x0,
    0xf0,
};
static const uint8 kBounceSpr01_TurnBlock_XAcceleration[4] = {
    0x0,
    0xf0,
    0x10,
    0x0,
};
static const uint8 kBounceSpr01_TurnBlock_DATA_0290D6[4] = {
    0x80,
    0x80,
    0x80,
    0x0,
};
static const uint8 kBounceSpr01_TurnBlock_DATA_0290DA[4] = {
    0x80,
    0xe0,
    0x20,
    0x80,
};
static const uint8 kBounceSpriteGFXRt_OAMIndex[4] = {
    0x10,
    0x14,
    0x18,
    0x1c,
};
static const uint8 kBounceSpriteGFXRt_Tiles[7] = {
    0x40, 0x6b, 0x2a, 0x42, 0xea, 0x8a, 0x40,
};
static const uint8 kCheckPlayerAttackToNormalSpriteColl_DATA_029392[2] = {
    0xf8,
    0x8,
};
static const uint8 kHandleCapeLevelColl_DATA_02953C[2] = {
    0x8,
    0x8,
};
static const uint8 kHandleCapeLevelColl_DATA_02953E[2] = {
    0x2,
    0xe,
};
static const uint8 kCheckPlayerAttackToNormalSpriteColl_DATA_029657[2] = {
    0xfc,
    0xe0,
};
static const uint8 kCheckPlayerAttackToNormalSpriteColl_DATA_029658[2] = {
    0xff,
    0xff,
};
static const uint8 kCheckPlayerAttackToNormalSpriteColl_DATA_02965A[2] = {
    0x18,
    0x50,
};
static const uint8 kCheckPlayerAttackToNormalSpriteColl_DATA_02965C[2] = {
    0xfc,
    0xf8,
};
static const uint8 kCheckPlayerAttackToNormalSpriteColl_DATA_02965E[2] = {
    0xff,
    0xff,
};
static const uint8 kCheckPlayerAttackToNormalSpriteColl_DATA_029660[2] = {
    0x18,
    0x10,
};
static const uint8 kSmokeSpriteOAMIndexes_One[4] = {
    0x20,
    0x24,
    0x28,
    0x2c,
};
static const uint8 kSmokeSpriteOAMIndexes_Two[4] = {
    0x90,
    0x94,
    0x98,
    0x9c,
};
static const uint8 kSmokeSpr01_PuffOfSmoke_Tiles[7] = {
    0x66, 0x66, 0x64, 0x62, 0x60, 0x62, 0x60,
};
static const uint8 kSmokeSpr05_Glitter_DATA_0298C2[4] = {
    0x4,
    0x8,
    0x4,
    0x0,
};
static const uint8 kSmokeSpr05_Glitter_DATA_0298C6[4] = {
    0xfc,
    0x4,
    0xc,
    0x4,
};
static const uint8 kSmokeSpr03_TurnAroundSmoke_Tiles[5] = {
    0x66, 0x66, 0x64, 0x62, 0x62,
};
static const uint8 kProcessSpinningCoinSprites_DATA_0299E9[8] = {
    0x30, 0x38, 0x40, 0x48, 0xec, 0xea, 0xe8, 0xec,
};
static const uint8 kProcessSpinningCoinSprites_RollingCoinTiles[3] = {
    0xea,
    0xfa,
    0xea,
};
static const uint8 kSpawnYoshiStompSmoke_InitialXLo[2] = {
    0x8,
    0xf8,
};
static const uint8 kSpawnYoshiStompSmoke_InitialXHi[2] = {
    0x0,
    0xff,
};
static const uint8 kSpawnYoshiStompSmoke_InitialXSpeed[2] = {
    0x18,
    0xe8,
};
static const uint8 kExtSpr0F_SmokeTrail_Tiles[11] = {
    0x66, 0x64, 0x62, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
};
// todo: oob read
static const uint8 kExtSpr10_SpinJumpStars_DATA_029CB0[6] = {0xff, 0x7, 0x1,
                                                             0x0,  0x0, 0xa5};
static const uint8 kExtSpr09_Unused_DATA_029D5E[16] = {
    0x0, 0x1, 0x2, 0x3, 0x2, 0x3, 0x2, 0x3,
    0x3, 0x2, 0x3, 0x2, 0x3, 0x2, 0x1, 0x0,
};
static const uint8 kExtSpr09_Unused_XDisp[12] = {
    0x10, 0xf8, 0x3, 0x10, 0xf8, 0x3, 0x10, 0xf0, 0xff, 0x10, 0xf0, 0xff,
};
static const uint8 kExtSpr09_Unused_YDisp[12] = {
    0x2, 0x2, 0xee, 0x2, 0x2, 0xee, 0xfe, 0xfe, 0xe6, 0xfe, 0xfe, 0xe6,
};
static const uint8 kExtSpr09_Unused_Tiles[12] = {
    0xb3, 0xb3, 0xb1, 0xb2, 0xb2, 0xb0, 0x8e, 0x8e, 0xa8, 0x8c, 0x8c, 0x88,
};
static const uint8 kExtSpr09_Unused_Prop[3] = {
    0x69,
    0x29,
    0x29,
};
static const uint8 kExtSpr09_Unused_TileSize[4] = {
    0x0,
    0x0,
    0x2,
    0x2,
};
static const uint8 kExtSpr08_LauncherArm_YSpeed[3] = {
    0x8,
    0x0,
    0xf8,
};
static const uint8 kExtSpr07_LavaSplash_Tiles[4] = {
    0xd7,
    0xc7,
    0xd6,
    0xc6,
};
static const uint8 kExtSpr12_BreathBubble_XDisp[4] = {
    0x0,
    0x1,
    0x0,
    0xff,
};
static const uint8 kExtSpr05_MarioFireball_DATA_029F99[9] = {
    0x0, 0xb8, 0xc0, 0xc8, 0xd0, 0xd8, 0xe0, 0xe8, 0xf0,
};
static const uint8 kExtSpr05_MarioFireball_DATA_029FA2[13] = {
    0x0, 0x5, 0x3, 0x2, 0x2, 0x2, 0x2, 0x2, 0x2, 0xF8, 0xFC, 0xA0, 0xA4};
static const uint8 kCheckPlayerFireballToNormalSpriteColl_FireKillXSpeed[2] = {
    0xf0,
    0x10,
};
static const uint8 kExtendedSpriteOAMIndexes[8] = {
    0x90, 0x94, 0x98, 0x9c, 0xa0, 0xa4, 0xa8, 0xac,
};
static const uint8 kGenericExtendedSpriteGFXRt_FireballTiles[4] = {
    0x2c,
    0x2d,
    0x2c,
    0x2d,
};
static const uint8 kGenericExtendedSpriteGFXRt_DATA_02A15F[4] = {
    0x4,
    0x4,
    0xc4,
    0xc4,
};
static const uint8 kExtSpr02_ReznorFireball_Tiles[4] = {
    0x26,
    0x2a,
    0x26,
    0x2a,
};
static const uint8 kExtSpr02_ReznorFireball_Prop[4] = {
    0x35,
    0x35,
    0xf5,
    0xf5,
};
static const uint8 kExtSpr03_FlameRemnant_Tiles[2] = {
    0xac,
    0xad,
};
static const uint8 kExtSpr04_Hammer_Tiles[8] = {
    0x8, 0x6d, 0x6d, 0x8, 0x8, 0x6d, 0x6d, 0x8,
};
static const uint8 kExtSpr04_Hammer_Prop[8] = {
    0x47, 0x47, 0x7, 0x7, 0x87, 0x87, 0xc7, 0xc7,
};
static const uint8 kExtSpr01_SmokePuff_Tiles[4] = {
    0x66,
    0x64,
    0x60,
    0x62,
};
static const uint8 kExtSpr01_SmokePuff_Prop[4] = {
    0x0,
    0x40,
    0xc0,
    0x80,
};
static const uint8 kCheckMarioToExtendedSpriteColl_YoshiXSpeed[2] = {
    0x10,
    0xf0,
};
static const uint8 kGetExtendedSpriteClipping_DATA_02A4E9[12] = {
    0x3, 0x3, 0x4, 0x3, 0x4, 0x0, 0x0, 0x0, 0x4, 0x3, 0x3, 0x3,
};
static const uint8 kGetExtendedSpriteClipping_DATA_02A4F5[12] = {
    0x3, 0x3, 0x4, 0x3, 0x4, 0x0, 0x0, 0x0, 0x2, 0x3, 0x3, 0x3,
};
static const uint8 kGetExtendedSpriteClipping_DATA_02A501[12] = {
    0x1, 0x1, 0x8, 0x1, 0x8, 0x0, 0x0, 0xf, 0x8, 0x1, 0x1, 0x1,
};
static const uint8 kGetExtendedSpriteClipping_DATA_02A50D[12] = {
    0x1, 0x1, 0x8, 0x1, 0x8, 0x0, 0x0, 0xf, 0xc, 0x1, 0x1, 0x1,
};
static const uint8 kParseLevelSpriteList_SpriteSlotMax[19] = {
    0x9, 0x5, 0x7, 0x7, 0x7, 0x6, 0x7, 0x6, 0x6, 0x9,
    0x8, 0x4, 0x7, 0x7, 0x7, 0x8, 0x9, 0x5, 0x5,
};
static const uint8 kParseLevelSpriteList_SpriteSlotMax1[19] = {
    0x9, 0x7, 0x7, 0x1, 0x0, 0x1, 0x7, 0x6, 0x6, 0x0,
    0x2, 0x0, 0x7, 0x1, 0x7, 0x8, 0x9, 0x7, 0x5,
};
static const uint8 kParseLevelSpriteList_SpriteSlotMax2[19] = {
    0x9, 0x7, 0x7, 0x1, 0x0, 0x6, 0x7, 0x6, 0x6, 0x0,
    0x2, 0x0, 0x7, 0x1, 0x7, 0x8, 0x9, 0x7, 0x5,
};
static const uint8 kParseLevelSpriteList_SpriteSlotStart[19] = {
    0xff, 0xff, 0x0,  0x1, 0x0,  0x1,  0xff, 0x1,  0xff, 0x0,
    0xff, 0x0,  0xff, 0x1, 0xff, 0xff, 0xff, 0xff, 0xff,
};
static const uint8 kParseLevelSpriteList_SpriteSlotStart1[19] = {
    0xff, 0x5,  0xff, 0xff, 0xff, 0xff, 0xff, 0x1, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x5, 0xff,
};
static const uint8 kParseLevelSpriteList_ReservedSprite1[18] = {
    0xff, 0x5f, 0x54, 0x5e, 0x60, 0x28, 0x88, 0xff, 0xff,
    0xc5, 0x86, 0x28, 0xff, 0x90, 0xff, 0xff, 0xff, 0xae,
};
static const uint8 kParseLevelSpriteList_ReservedSprite2[18] = {
    0xff, 0x64, 0xff, 0xff, 0x9f, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0x9f, 0xff, 0xff, 0xff, 0xff,
};
static const uint8 kParseLevelSpriteList_DATA_02A7F6[3] = {
    0xd0,
    0x0,
    0x20,
};
static const uint8 kParseLevelSpriteList_DATA_02A7F9[3] = {
    0xff,
    0x0,
    0x1,
};
static const uint8 kSpr0E5_LoadReappearingBoo_DATA_02AA0B[20] = {
    0x31, 0x71, 0xa1, 0x43, 0x93, 0xc3, 0x14, 0x65, 0xe5, 0x36,
    0xa7, 0x39, 0x99, 0xf9, 0x1a, 0x7a, 0xda, 0x4c, 0xad, 0xed,
};
static const uint8 kSpr0E5_LoadReappearingBoo_DATA_02AA1F[20] = {
    0x1,  0x51, 0x91, 0xd1, 0x22, 0x62, 0xa2, 0x73, 0xe3, 0xc7,
    0x88, 0x29, 0x5a, 0xaa, 0xeb, 0x2c, 0x8c, 0xcc, 0xfc, 0x5d,
};
static const uint8 kSpr0E6_LoadCandleFlames_xlo[4] = {
    0x50,
    0x90,
    0xd0,
    0x10,
};
static const uint8 kProcessScoreSprites_LeftTiles[22] = {
    0x0,  0x83, 0x83, 0x83, 0x83, 0x44, 0x54, 0x46, 0x47, 0x44, 0x54,
    0x46, 0x47, 0x56, 0x29, 0x39, 0x38, 0x5e, 0x5e, 0x5e, 0x5e, 0x5e,
};
static const uint8 kProcessScoreSprites_RightTiles[22] = {
    0x0,  0x44, 0x54, 0x46, 0x47, 0x45, 0x45, 0x45, 0x45, 0x55, 0x55,
    0x55, 0x55, 0x57, 0x57, 0x57, 0x57, 0x4e, 0x44, 0x4f, 0x54, 0x5d,
};
static const uint8 kProcessScoreSprites_PointMultiplierLo[17] = {
    0x0,  0x1,  0x2,  0x4,  0x8, 0xa, 0x14, 0x28, 0x50,
    0x64, 0xc8, 0x90, 0x20, 0x0, 0x0, 0x0,  0x0,
};
static const uint8 kProcessScoreSprites_PointMultiplierHi[17] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x1, 0x3, 0x0, 0x0, 0x0, 0x0,
};
static const uint8 kProcessScoreSprites_UpdateSpeedFrameIndex[4] = {
    0x3,
    0x1,
    0x0,
    0x0,
};
static const uint8 kProcessScoreSprites_OAMIndex[6] = {
    0xb0, 0xb8, 0xc0, 0xc8, 0xd0, 0xd8,
};
static const uint8 kProcessScoreSprites_StuffToGive[11] = {
    1, 2, 3, 5, 5, 0xA, 0xF, 0x14, 0x19, 4, 6,
};
static const uint8 kSpr0E0_Load3Platforms_InitialAngleLo[3] = {
    0x0,
    0xaa,
    0x54,
};
static const uint8 kSpr0E0_Load3Platforms_InitialAngleHi[3] = {
    0x0,
    0x0,
    0x1,
};
static const uint8 kSpr0DE_Load5Eeries_xlo[5] = {
    0xe0, 0xf0, 0x0, 0x10, 0x20,
};
static const uint8 kSpr0DE_Load5Eeries_xhi[5] = {
    0xff, 0xff, 0x0, 0x0, 0x0,
};
static const uint8 kSpr0DE_Load5Eeries_InitialYSpeed[5] = {
    0x17, 0xe9, 0x17, 0xe9, 0x17,
};
static const uint8 kSpr0DE_Load5Eeries_InitialVerticalDirection[5] = {
    0x0, 0x1, 0x0, 0x1, 0x0,
};
static const uint8 kSpr0DE_Load5Eeries_InitialXSpeed[2] = {
    0x10,
    0xf0,
};
static const uint8 kGenSpr0C_GenerateSurroundingBullets_DATA_02B0C9[2] = {
    0x4,
    0x8,
};
static const uint8 kGenSpr0C_GenerateSurroundingBullets_DATA_02B0CB[2] = {
    0x4,
    0x3,
};
static const uint8 kGenSpr0C_GenerateSurroundingBullets_InitialXLo[9] = {
    0x0, 0x0, 0x40, 0xc0, 0xf0, 0x0, 0x0, 0xf0, 0xf0,
};
static const uint8 kGenSpr0C_GenerateSurroundingBullets_InitialYLo[9] = {
    0x50, 0xb0, 0xe0, 0xe0, 0x80, 0x0, 0xe0, 0xe0, 0x0,
};
static const uint8
    kGenSpr0C_GenerateSurroundingBullets_InitialFiringDirection[9] = {
        0x0, 0x0, 0x2, 0x2, 0x1, 0x5, 0x4, 0x7, 0x6,
};
static const uint8 kGenSpr07_GenerateFish_DATA_02B153[4] = {
    0x10,
    0x18,
    0x20,
    0x28,
};
static const uint8 kGenSpr07_GenerateFish_DATA_02B157[4] = {
    0x18,
    0x1a,
    0x1c,
    0x1e,
};
static const uint8 kGenSpr09_GenerateSuperKoopa_InitialXLo[2] = {
    0xe0,
    0x10,
};
static const uint8 kGenSpr09_GenerateSuperKoopa_InitialXHi[2] = {
    0xff,
    0x1,
};
static const uint8 kGenSpr0A_GenerateBubbles_DATA_02B25A[4] = {
    0x0,
    0x1,
    0x2,
    0x0,
};
static const uint8 kGenSprXX_GenerateDolphins_InitialXLo[2] = {
    0x10,
    0xe0,
};
static const uint8 kGenSprXX_GenerateDolphins_InitialXHi[2] = {
    1,
    -1,
};
static const uint8 kGenSprXX_GenerateDolphins_InitialXSpeed[2] = {-24, 24};
static const uint8 kGenSprXX_GenerateDolphins_InitialYSpeed[4] = {
    0xf0,
    0xe0,
    0x0,
    0x10,
};
static const uint8 kGenSprXX_GenerateDolphins_DATA_02B268[2] = {4, 9};
static const uint8 kGenSprXX_GenerateDolphins_DATA_02B26A[2] = {-1, 4};
static const uint8 kGenSpr01_GenerateEerie_InitialXLo[2] = {
    0xf0,
    0xff,
};
static const uint8 kGenSpr01_GenerateEerie_InitialXHi[2] = {
    0xff,
    0x0,
};
static const uint8 kGenSpr01_GenerateEerie_InitialXSpeed[2] = {
    0x10,
    0xf0,
};
static const uint8 kGenSprXX_GenerateParachuteEnemies_SpriteToSpawn[6] = {
    0x3f, 0x40, 0x3f, 0x3f, 0x40, 0x40,
};
static const uint8 kGenSprXX_GenerateParachuteEnemies_InitialXSpeed[4] = {
    0xfa,
    0xfb,
    0xfc,
    0xfd,
};
static const uint8 kShooterSpr02_TorpedoShooter_InitialXSpeed[2] = {
    0x1,
    0xff,
};
static const uint8 kShooterSpr01_BulletBillShooter_ShooterSmokeDispX[2] = {
    0xf4,
    0xc,
};
static const uint8 kSpr070_Pokey_PokeyClipIndex[6] = {
    0x1b, 0x1b, 0x1a, 0x19, 0x18, 0x17,
};
static const uint8 kSpr070_Pokey_DATA_02B653[4] = {
    0x1,
    0x2,
    0x4,
    0x8,
};
static const uint8 kSpr070_Pokey_DATA_02B657[4] = {
    0x0,
    0x1,
    0x3,
    0x7,
};
static const uint8 kSpr070_Pokey_DATA_02B65B[4] = {
    0xff,
    0xfe,
    0xfc,
    0xf8,
};
static const uint8 kSpr070_Pokey_XDisp[4] = {
    0x0,
    0x1,
    0x0,
    0xff,
};
static const uint8 kSpr070_Pokey_XSpeed[2] = {
    0x2,
    0xfe,
};
static const uint8 kSpr070_Pokey_DATA_02B665[13] = {
    0x0, 0x5, 0x9, 0xc, 0xe, 0xf, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
};
static const uint8 kSpr070_Pokey_PokeyUnsetBit[5] = {
    0xef, 0xf7, 0xfb, 0xfd, 0xfe,
};
static const uint8 kSpr070_Pokey_DATA_02B829[5] = {
    0xe0, 0xf0, 0xf8, 0xfc, 0xfe,
};
static const uint8 kSpr044_TorpedoTed_MaxSpeed[2] = {
    0x20,
    0xf0,
};
static const uint8 kSpr044_TorpedoTed_Acceleration[2] = {
    0x1,
    0xff,
};
static const uint8 kSpr044_TorpedoTed_XDisp[3] = {
    0x10,
    0x0,
    0x10,
};
static const uint8 kSpr044_TorpedoTed_Prop[2] = {
    0x40,
    0x0,
};
static const uint8 kSpr044_TorpedoTed_DATA_02B94E[2] = {
    0xf4,
    0x1c,
};
static const uint8 kSpr044_TorpedoTed_DATA_02B950[2] = {
    0xff,
    0x0,
};
static const uint8 kSpr035_Yoshi_DATA_02BB0B[4] = {
    0x2,
    0xfa,
    0x6,
    0x6,
};
static const uint8 kSpr035_Yoshi_DATA_02BB0F[4] = {
    0x0,
    0xff,
    0x0,
    0x0,
};
static const uint8 kSpr035_Yoshi_DATA_02BB13[4] = {
    0x10,
    0x8,
    0x10,
    0x8,
};
static const uint8 kSpr035_Yoshi_Tiles[4] = {
    0x5d,
    0xc6,
    0x5d,
    0xc6,
};
static const uint8 kSpr035_Yoshi_Prop[4] = {
    0x46,
    0x46,
    0x6,
    0x6,
};
static const uint8 kSpr035_Yoshi_TileSize[4] = {
    0x0,
    0x2,
    0x0,
    0x2,
};
static const uint8 kSprXXX_Dolphins_XAcceleration[6] = {
    0xff, 0x1, 0xff, 0x1, 0x0, 0x0,
};
static const uint8 kSprXXX_Dolphins_MaxXSpeed[6] = {
    0xe8, 0x18, 0xf8, 0x8, 0x0, 0x0,
};
static const uint8 kSprXXX_Dolphins_Tiles1[2] = {
    0xe2,
    0x88,
};
static const uint8 kSprXXX_Dolphins_Tiles2[2] = {
    0xe7,
    0xa8,
};
static const uint8 kSprXXX_Dolphins_Tiles3[2] = {
    0xe8,
    0xa9,
};
static const uint8 kSprXXX_WallFollowers_XSpeed[8] = {
    0x8, 0x0, 0xf8, 0x0, 0xf8, 0x0, 0x8, 0x0,
};
static const uint8 kSprXXX_WallFollowers_YSpeed[8] = {
    0x0, 0x8, 0x0, 0xf8, 0x0, 0x8, 0x0, 0xf8,
};
static const uint8 kSprXXX_WallFollowers_DATA_02BC9F[8] = {
    0x1, 0xff, 0xff, 0x1, 0xff, 0x1, 0x1, 0xff,
};
static const uint8 kSprXXX_WallFollowers_DATA_02BCA7[8] = {
    0x1, 0x1, 0xff, 0xff, 0x1, 0x1, 0xff, 0xff,
};
static const uint8 kSprXXX_WallFollowers_DATA_02BCAF[8] = {
    0x1, 0x4, 0x2, 0x8, 0x2, 0x4, 0x1, 0x8,
};
static const uint8 kSprXXX_WallFollowers_SpikeTopAnimationFramesOffset[16] = {
    0x0, 0x2, 0x0, 0x2, 0x0, 0x2, 0x0, 0x2,
    0x5, 0x4, 0x5, 0x4, 0x5, 0x4, 0x5, 0x4,
};
static const uint8 kSprXXX_WallFollowers_SpikeTopDirection[16] = {
    0x0,  0xc0, 0xc0, 0x0, 0x40, 0x80, 0x80, 0x40,
    0x80, 0xc0, 0x40, 0x0, 0xc0, 0x80, 0x0,  0x40,
};
static const uint8 kSprXXX_WallFollowers_UrchinAnimationFrames[4] = {
    0x0,
    0x1,
    0x2,
    0x1,
};
static const uint8 kSprXXX_WallFollowers_FuzzyProp[2] = {
    0x5,
    0x45,
};
static const uint8 kSprXXX_WallFollowers_HotheadXDisp[4] = {
    0xf8,
    0x8,
    0xf8,
    0x8,
};
static const uint8 kSprXXX_WallFollowers_HotheadYDisp[4] = {
    0xf8,
    0xf8,
    0x8,
    0x8,
};
static const uint8 kSprXXX_WallFollowers_HotheadTiles[8] = {
    0xc, 0xe, 0xe, 0xc, 0xe, 0xc, 0xc, 0xe,
};
static const uint8 kSprXXX_WallFollowers_HotheadProp[8] = {
    0x5, 0x5, 0xc5, 0xc5, 0x45, 0x45, 0x85, 0x85,
};
static const uint8 kSprXXX_WallFollowers_HotheadEyesXDisp[8] = {
    0x7, 0x7, 0x1, 0x1, 0x1, 0x1, 0x7, 0x7,
};
static const uint8 kSprXXX_WallFollowers_HotheadEyesYDisp[8] = {
    0x0, 0x8, 0x8, 0x0, 0x0, 0x8, 0x8, 0x0,
};
static const uint8 kSprXXX_WallFollowers_UrchinXDisp[5] = {
    0x8, 0x0, 0x10, 0x0, 0x10,
};
static const uint8 kSprXXX_WallFollowers_UrchinYDisp[5] = {
    0x8, 0x0, 0x0, 0x10, 0x10,
};
static const uint8 kSprXXX_WallFollowers_UrchinProp[5] = {
    0x37, 0x37, 0x77, 0xb7, 0xf7,
};
static const uint8 kSprXXX_WallFollowers_UrchinTiles[4] = {
    0xc4,
    0xc6,
    0xc8,
    0xc6,
};
static const uint8 kSpr03D_RipVanFish_MaxSpeed[2] = {
    0x10,
    0xf0,
};
static const uint8 kSpr03D_RipVanFish_Acceleration[2] = {
    0x1,
    0xff,
};
static const uint8 kSpr091_CharginChuck_DATA_02C132[4] = {
    0x30,
    0x20,
    0xa,
    0x30,
};
static const uint8 kSpr091_CharginChuck_DATA_02C136[4] = {
    0x5,
    0xe,
    0xf,
    0x10,
};
static const uint8 kSpr091_CharginChuck_DigginChuckRockInitialXPosLo[2] = {
    0x14,
    0xec,
};
static const uint8 kSpr091_CharginChuck_DigginChuckRockInitialXPosHi[2] = {
    0x0,
    0xff,
};
static const uint8 kSpr091_CharginChuck_DigginChuckRockInitialXSpeed[2] = {
    0x8,
    0xf8,
};
static const uint8 kSpr091_CharginChuck_DATA_02C1F3[2] = {
    0x1,
    0x3,
};
static const uint8 kSpr091_CharginChuck_DATA_02C213[4] = {
    0x1,
    0x2,
    0x3,
    0x2,
};
static const uint8 kSpr091_CharginChuck_MaxYSpeed[2] = {
    0x40,
    0x10,
};
static const uint8 kSpr091_CharginChuck_YAcceleration[2] = {
    0x3,
    0x1,
};
static const uint8 kSpr091_CharginChuck_DATA_02C373[8] = {
    0x5, 0x5, 0x5, 0x2, 0x2, 0x6, 0x6, 0x6,
};
static const uint8 kSpr091_CharginChuck_DATA_02C3B3[4] = {
    0x7f,
    0xbf,
    0xff,
    0xdf,
};
static const uint8 kSpr091_CharginChuck_DATA_02C3B7[4] = {
    0x18,
    0x19,
    0x14,
    0x14,
};
static const uint8 kSpr091_CharginChuck_DATA_02C3BB[16] = {
    0x18, 0x18, 0x18, 0x18, 0x17, 0x17, 0x17, 0x17,
    0x17, 0x17, 0x16, 0x15, 0x15, 0x16, 0x16, 0x16,
};
static const uint8 kSpr091_CharginChuck_BaseballInitialXPosLo[2] = {
    0x10,
    0xf8,
};
static const uint8 kSpr091_CharginChuck_BaseballInitialXPosHi[2] = {
    0x0,
    0xff,
};
static const uint8 kSpr091_CharginChuck_BaseballInitialXSpeed[2] = {
    0x18,
    0xe8,
};
static const uint8 kSpr091_CharginChuck_DATA_02C4B5[8] = {
    0x0, 0x0, 0x11, 0x11, 0x11, 0x11, 0x0, 0x0,
};
static const uint8 kSpr091_CharginChuck_SplittingInitialXSpeed[2] = {
    0x10,
    0xf0,
};
static const uint8 kSpr091_CharginChuck_JumpingInitialXSpeed[2] = {
    0x20,
    0xe0,
};
static const uint8 kSpr091_CharginChuck_DATA_02C62E[11] = {
    0x0, 0x0, 0x0, 0x0, 0x1, 0x2, 0x3, 0x4, 0x4, 0x4, 0x4,
};
static const uint8 kSpr091_CharginChuck_DATA_02C639[2] = {
    0x0,
    0x4,
};
static const uint8 kSpr091_CharginChuck_DATA_02C666[2] = {
    0x1,
    0xff,
};
static const uint8 kSpr091_CharginChuck_ChargingXSpeed[4] = {
    0x10,
    0xf0,
    0x18,
    0xe8,
};
static const uint8 kSpr091_CharginChuck_DATA_02C6A3[4] = {
    0x12,
    0x13,
    0x12,
    0x13,
};
static const uint8 kSpr091_CharginChuck_DATA_02C73D[7] = {0xa, 0xb, 0xa, 0xc,
                                                          0xd, 0xc, 0xc};
static const uint8 kSpr091_CharginChuck_HurtAnimationFrameCounter[6] = {
    0x10, 0x10, 0x4, 0x8, 0x10, 0x18,
};
static const uint8 kSpr091_CharginChuck_StompKnockbackXSpeed[2] = {
    0x20,
    0xe0,
};
static const uint8 kSpr091_CharginChuck_HeadXDisp[26] = {
    0xf8, 0xf8, 0xf8, 0x0,  0x0,  0xfe, 0x0,  0x0,  0xfa,
    0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0xfd, 0xfd, 0xf9,
    0xf6, 0xf6, 0xf8, 0xfe, 0xfc, 0xfa, 0xf8, 0xfa,
};
static const uint8 kSpr091_CharginChuck_HeadYDisp[26] = {
    0xf8, 0xf9, 0xf7, 0xf8, 0xfc, 0xf8, 0xf4, 0xf5, 0xf5,
    0xfc, 0xfd, 0x0,  0xf9, 0xf5, 0xf8, 0xfa, 0xf6, 0xf6,
    0xf4, 0xf4, 0xf8, 0xf6, 0xf6, 0xf8, 0xf8, 0xf5,
};
static const uint8 kSpr091_CharginChuck_HeadOAMIndexOffset[26] = {
    0x8, 0x8, 0x8, 0x0, 0x0, 0x0,  0x8,  0x8, 0x8, 0x0, 0x8, 0x8, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x8, 0x10, 0x10, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc,
};
static const uint8 kSpr091_CharginChuck_HeadTiles[7] = {
    0x6, 0xa, 0xe, 0xa, 0x6, 0x4b, 0x4b,
};
static const uint8 kSpr091_CharginChuck_HeadProp[7] = {
    0x40, 0x40, 0x0, 0x0, 0x0, 0x0, 0x40,
};
static const uint8 kSpr091_CharginChuck_BodyXDisp1[52] = {
    0xf8, 0xf8, 0xf8, 0xfc, 0xfc, 0xfc, 0xfc, 0xf8, 0x1, 0xfc, 0xfc, 0xfc, 0xfc,
    0xfc, 0xfc, 0xfc, 0xfc, 0xf8, 0xf8, 0xf8, 0xf8, 0x8, 0x6,  0xf8, 0xf8, 0x1,
    0x10, 0x10, 0x10, 0x4,  0x4,  0x4,  0x4,  0x8,  0x7, 0x4,  0x4,  0x4,  0x4,
    0x4,  0x4,  0x4,  0x4,  0x10, 0x8,  0x8,  0x10, 0x0, 0x2,  0x10, 0x10, 0x7,
};
static const uint8 kSpr091_CharginChuck_BodyXDisp2[52] = {
    0x0,  0x0,  0x0,  0x4,  0x4,  0x4,  0x4,  0x8,  0x0, 0x4,  0x4,  0x4,  0x4,
    0x4,  0x4,  0x4,  0x4,  0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0,  0x0,  0x0,
    0x0,  0x0,  0x0,  0xfc, 0xfc, 0xfc, 0xfc, 0xf8, 0x0, 0xfc, 0xfc, 0xfc, 0xfc,
    0xfc, 0xfc, 0xfc, 0xfc, 0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0,  0x0,  0x0,
};
static const uint8 kSpr091_CharginChuck_BodyYDisp1[26] = {
    0x6, 0x6, 0x6, 0x0, 0x0, 0x0, 0x0, 0x0, 0xf8, 0x0,  0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x3, 0x0, 0x0, 0x6, 0xf8, 0xf8, 0x0, 0x0, 0xf8,
};
static const uint8 kSpr091_CharginChuck_BodyTiles1[26] = {
    0xd,  0x34, 0x35, 0x26, 0x2d, 0x28, 0x40, 0x42, 0x5d,
    0x2d, 0x64, 0x64, 0x64, 0x64, 0xe7, 0x28, 0x82, 0xcb,
    0x23, 0x20, 0xd,  0xc,  0x5d, 0xbd, 0xbd, 0x5d,
};
static const uint8 kSpr091_CharginChuck_BodyTiles2[26] = {
    0x4e, 0xc,  0x22, 0x26, 0x2d, 0x29, 0x40, 0x42, 0xae,
    0x2d, 0x64, 0x64, 0x64, 0x64, 0xe8, 0x29, 0x83, 0xcc,
    0x24, 0x21, 0x4e, 0xa0, 0xa0, 0xa2, 0xa4, 0xae,
};
static const uint8 kSpr091_CharginChuck_BodyProp1[26] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,  0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x40, 0x0, 0x0, 0x0, 0x0,
};
static const uint8 kSpr091_CharginChuck_BodyProp2[26] = {
    0x0,  0x0, 0x0, 0x40, 0x40, 0x0, 0x40, 0x40, 0x0, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x0, 0x0, 0x0,  0x0,  0x0, 0x0,  0x0,  0x0, 0x0,  0x0,  0x0,  0x0,
};
static const uint8 kSpr091_CharginChuck_BodyTileSize1[26] = {
    0x0, 0x0, 0x0, 0x2, 0x2, 0x2, 0x2, 0x2, 0x0, 0x2, 0x2, 0x2, 0x2,
    0x2, 0x2, 0x2, 0x2, 0x0, 0x2, 0x2, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
};
static const uint8 kSpr091_CharginChuck_BodyOAMIndexOffset[26] = {
    0x0, 0x0, 0x0, 0x4, 0x4, 0x4, 0xc, 0xc, 0x0, 0x8, 0x0, 0x0, 0x4,
    0x4, 0x4, 0x4, 0x4, 0x0, 0x8, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
};
static const uint8 kSpr091_CharginChuck_JumpinChuckLeftHandXDisp[2] = {
    0xfa,
    0x0,
};
static const uint8 kSpr091_CharginChuck_JumpinChuckRightHandXDisp[2] = {
    0xe,
    0x0,
};
static const uint8 kSpr091_CharginChuck_JumpinChuckHandTiles[2] = {
    0xc,
    0x44,
};
static const uint8 kSpr091_CharginChuck_JumpinChuckHandsYDisp[2] = {
    0xf8,
    0xf0,
};
static const uint8 kSpr091_CharginChuck_JumpinChuckHandTileSize[2] = {
    0x0,
    0x2,
};
static const uint8 kSpr091_CharginChuck_CharginShoulderProp[2] = {
    0x47,
    0x7,
};
static const uint8 kSpr091_CharginChuck_BaseballXDisp[12] = {
    0xfa, 0xa, 0x6, 0x0, 0x0, 0x1, 0xe, 0xfe, 0x2, 0x0, 0x0, 0x9,
};
static const uint8 kSpr091_CharginChuck_BaseballYDisp[6] = {
    0x8, 0xf4, 0xf4, 0x0, 0x0, 0xf4,
};
static const uint8 kSpr091_CharginChuck_DigginChuckXDisp[6] = {
    0xfc, 0x4, 0x10, 0xf0, 0x12, 0xee,
};
static const uint8 kSpr091_CharginChuck_DigginChuckProp[2] = {
    0x47,
    0x7,
};
static const uint8 kSpr091_CharginChuck_DigginChuckYDisp[3] = {
    0xf8,
    0x0,
    0xf8,
};
static const uint8 kSpr091_CharginChuck_DigginChuckTiles[3] = {
    0xca,
    0xe2,
    0xa0,
};
static const uint8 kSpr091_CharginChuck_DigginChuckTileSize[3] = {
    0x0,
    0x2,
    0x2,
};
static const uint8 kSpr088_WingedCage_XDisp[4] = {
    0x0,
    0x30,
    0x60,
    0x90,
};
static const uint8 kSpr088_WingedCage_YDisp[4] = {
    0xf8,
    0x0,
    0xf8,
    0x0,
};
static const uint8 kSpr060_FlatPalaceSwitch_XDisp[8] = {
    0x0, 0x8, 0x10, 0x18, 0x0, 0x8, 0x10, 0x18,
};
static const uint8 kSpr060_FlatPalaceSwitch_YDisp[8] = {
    0x0, 0x0, 0x0, 0x0, 0x8, 0x8, 0x8, 0x8,
};
static const uint8 kSpr060_FlatPalaceSwitch_Tile[8] = {
    0x0, 0x1, 0x1, 0x0, 0x10, 0x11, 0x11, 0x10,
};
static const uint8 kSpr060_FlatPalaceSwitch_Prop[8] = {
    0x31, 0x31, 0x71, 0x71, 0x31, 0x31, 0x71, 0x71,
};
static const uint8 kSpr060_FlatPalaceSwitch_Palette[4] = {
    0xa,
    0x4,
    0x6,
    0x8,
};
static const uint8 kSprXXX_WallSpringboard_HighBouncePlayerYSpeed[8] = {
    0xb6, 0xb4, 0xb0, 0xa8, 0xa0, 0x98, 0x90, 0x88,
};
static const uint8 kSprXXX_WallSpringboard_AutoBouncePlayerYSpeed[8] = {
    0x0, 0x0, 0xe8, 0xe0, 0xd0, 0xc8, 0xc0, 0xb8,
};
static const uint8 kSprXXX_WallSpringboard_XDisp[40] = {
    0x0, 0x8, 0x10, 0x18, 0x20, 0x0, 0x8, 0x10, 0x18, 0x20,
    0x0, 0x8, 0x10, 0x18, 0x20, 0x0, 0x8, 0x10, 0x18, 0x1f,
    0x0, 0x8, 0x10, 0x17, 0x1e, 0x0, 0x8, 0xf,  0x16, 0x1d,
    0x0, 0x7, 0xf,  0x16, 0x1c, 0x0, 0x7, 0xe,  0x15, 0x1b,
};
static const uint8 kSprXXX_WallSpringboard_YDisp[40] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x1, 0x2, 0x0, 0x0, 0x1, 0x2,
    0x4, 0x0, 0x1, 0x2, 0x4, 0x6, 0x0, 0x1, 0x3, 0x6, 0x8, 0x0, 0x2, 0x4,
    0x8, 0xa, 0x0, 0x2, 0x5, 0x7, 0xc, 0x0, 0x2, 0x5, 0x9, 0xe,
};
static const uint8 kSprXXX_WallSpringboard_MaxAngle[5] = {
    0x1, 0x1, 0x3, 0x5, 0x7,
};
static const uint8 kSubOffscreen_Bank02[2] = {
    0x40,
    0xb0,
};
static const uint8 kSubOffscreen_Bank02_DATA_02D005[2] = {
    0x1,
    0xff,
};
static const uint8 kSubOffscreen_Bank02_DATA_02D007[8] = {
    0x30, 0xc0, 0xa0, 0xc0, 0xa0, 0x70, 0x60, 0xb0,
};
static const uint8 kSubOffscreen_Bank02_DATA_02D00F[8] = {
    0x1, 0xff, 0x1, 0xff, 0x1, 0xff, 0x1, 0xff,
};
static const uint8 kSpr035_Yoshi_DATA_02D0D0[2] = {
    0x14,
    0xfc,
};
static const uint8 kSpr035_Yoshi_DATA_02D0D2[2] = {
    0x0,
    0xff,
};
static const uint8 kSpr035_Yoshi_DATA_02D1F1[2] = {
    0x0,
    0x4,
};
static const uint8
    kHandleHeldPBalloonAndInLakituCloudMovement_XAcceleration[2] = {
        0x1,
        0xff,
};
static const uint8 kHandleHeldPBalloonAndInLakituCloudMovement_MaxXSpeed[2] = {
    0x10,
    0xf0,
};
static const uint8 kGetDrawInfo_DATA_02D374[2] = {
    0xc,
    0x1c,
};
static const uint8 kGetDrawInfo_DATA_02D376[2] = {
    0x1,
    0x2,
};
static const uint8 kSpr086_Wiggler_StompSounds[7] = {
    0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,
};
static const uint8 kSpr09F_BanzaiBill_XDisp[16] = {
    0x0, 0x10, 0x20, 0x30, 0x0, 0x10, 0x20, 0x30,
    0x0, 0x10, 0x20, 0x30, 0x0, 0x10, 0x20, 0x30,
};
static const uint8 kSpr09F_BanzaiBill_YDisp[16] = {
    0x0,  0x0,  0x0,  0x0,  0x10, 0x10, 0x10, 0x10,
    0x20, 0x20, 0x20, 0x20, 0x30, 0x30, 0x30, 0x30,
};
static const uint8 kSpr09F_BanzaiBill_Tiles[16] = {
    0x80, 0x82, 0x84, 0x86, 0xa0, 0x88, 0xce, 0xee,
    0xc0, 0xc2, 0xce, 0xee, 0x8e, 0xae, 0x84, 0x86,
};
static const uint8 kSpr09F_BanzaiBill_Prop[16] = {
    0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,
    0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0xb3, 0xb3,
};
static const uint8 kSpr0A3_GreyChainedPlatform_DATA_02D807[4] = {
    0xf8,
    0x8,
    0xf8,
    0x8,
};
static const uint8 kSpr0A3_GreyChainedPlatform_DATA_02D80B[4] = {
    0xf8,
    0xf8,
    0x8,
    0x8,
};
static const uint8 kSpr0A3_GreyChainedPlatform_DATA_02D80F[4] = {
    0x33,
    0x73,
    0xb3,
    0xf3,
};
static const uint8 kSpr0A3_GreyChainedPlatform_DATA_02D840[4] = {
    0x0,
    0xf0,
    0x0,
    0x10,
};
static const uint8 kSpr0A3_GreyChainedPlatform_WoodPlatformTiles[4] = {
    0xa2,
    0x60,
    0x61,
    0x62,
};
static const uint8 kSpr09D_BubbleWithSprite_BubbleSprTiles1[4] = {
    0xa8,
    0xca,
    0x67,
    0x24,
};
static const uint8 kSpr09D_BubbleWithSprite_BubbleSprTiles2[4] = {
    0xaa,
    0xcc,
    0x69,
    0x24,
};
static const uint8 kSpr09D_BubbleWithSprite_BubbleSprGfxProp1[4] = {
    0x84,
    0x85,
    0x5,
    0x8,
};
static const uint8 kSpr09D_BubbleWithSprite_BubbleSprGfxProp2[2] = {
    0x8,
    0xf8,
};
static const uint8 kSpr09D_BubbleWithSprite_BubbleSprGfxProp3[2] = {
    0x1,
    0xff,
};
static const uint8 kSpr09D_BubbleWithSprite_BubbleSprGfxProp4[2] = {
    0xc,
    0xf4,
};
static const uint8 kSpr09D_BubbleWithSprite_BubbleSprites[4] = {
    0xf,
    0xd,
    0x15,
    0x74,
};
static const uint8 kSpr09D_BubbleWithSprite_XDisp[15] = {
    0xf8, 0x8, 0xf8, 0x8, 0xff, 0xf9, 0x7, 0xf9,
    0x7,  0x0, 0xfa, 0x6, 0xfa, 0x6,  0x0,
};
static const uint8 kSpr09D_BubbleWithSprite_YDisp[15] = {
    0xf6, 0xf6, 0x2,  0x2,  0xfc, 0xf5, 0xf5, 0x3,
    0x3,  0xfc, 0xf4, 0xf4, 0x4,  0x4,  0xfb,
};
static const uint8 kSpr09D_BubbleWithSprite_Tiles[5] = {
    0xa0, 0xa0, 0xa0, 0xa0, 0x99,
};
static const uint8 kSpr09D_BubbleWithSprite_Prop[5] = {
    0x7, 0x47, 0x87, 0xc7, 0x3,
};
static const uint8 kSpr09D_BubbleWithSprite_TileSize[5] = {
    0x2, 0x2, 0x2, 0x2, 0x0,
};
static const uint8 kSpr09D_BubbleWithSprite_DATA_02D9D2[4] = {
    0x0,
    0x5,
    0xa,
    0x5,
};
static const uint8 kSpr09B_HammerBro_HammerFreq[7] = {
    0x1f, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf,
};
static const uint8 kSpr09B_HammerBro_XDisp[4] = {
    0x8,
    0x10,
    0x0,
    0x10,
};
static const uint8 kSpr09B_HammerBro_YDisp[4] = {
    0xf8,
    0xf8,
    0x0,
    0x0,
};
static const uint8 kSpr09B_HammerBro_Tiles[8] = {
    0x5a, 0x4a, 0x46, 0x48, 0x4a, 0x5a, 0x48, 0x46,
};
static const uint8 kSpr09B_HammerBro_TileSize[4] = {
    0x0,
    0x0,
    0x2,
    0x2,
};
static const uint8 kSpr09C_HammerBroPlatform_XAcceleration[2] = {
    0x1,
    0xff,
};
static const uint8 kSpr09C_HammerBroPlatform_MaxXSpeed[2] = {
    0x20,
    0xe0,
};
static const uint8 kSpr09C_HammerBroPlatform_YAcceleration[2] = {
    0x2,
    0xfe,
};
static const uint8 kSpr09C_HammerBroPlatform_MaxYSpeed[2] = {
    0x20,
    0xe0,
};
static const uint8 kSpr09C_HammerBroPlatform_XDisp[8] = {
    0x0, 0x10, 0xf2, 0x1e, 0x0, 0x10, 0xfa, 0x1e,
};
static const uint8 kSpr09C_HammerBroPlatform_YDisp[8] = {
    0x0, 0x0, 0xf6, 0xf6, 0x0, 0x0, 0xfe, 0xfe,
};
static const uint8 kSpr09C_HammerBroPlatform_Tiles[8] = {
    0x40, 0x40, 0xc6, 0xc6, 0x40, 0x40, 0x5d, 0x5d,
};
static const uint8 kSpr09C_HammerBroPlatform_Prop[8] = {
    0x32, 0x32, 0x72, 0x32, 0x32, 0x32, 0x72, 0x32,
};
static const uint8 kSpr09C_HammerBroPlatform_TileSize[8] = {
    0x2, 0x2, 0x2, 0x2, 0x2, 0x2, 0x0, 0x0,
};
static const uint8 kSpr09C_HammerBroPlatform_BounceYDisp[8] = {
    0x0, 0x4, 0x6, 0x8, 0x8, 0x6, 0x4, 0x0,
};
static const uint8 kSpr09A_SumoBro_XSpeed[2] = {
    0x20,
    0xe0,
};
static const uint8 kSpr09A_SumoBro_XDisp[48] = {
    0xff, 0x7,  0xfc, 0x4,  0xff, 0x7,  0xfc, 0x4,  0xff, 0xff, 0xfc, 0x4,
    0xff, 0xff, 0xfc, 0x4,  0x2,  0x2,  0xf4, 0x4,  0x2,  0x2,  0xf4, 0x4,
    0x9,  0x1,  0x4,  0xfc, 0x9,  0x1,  0x4,  0xfc, 0x1,  0x1,  0x4,  0xfc,
    0x1,  0x1,  0x4,  0xfc, 0xff, 0xff, 0xc,  0xfc, 0xff, 0xff, 0xc,  0xfc,
};
static const uint8 kSpr09A_SumoBro_YDisp[24] = {
    0xf8, 0xf8, 0x0, 0x0, 0xf8, 0xf8, 0x0, 0x0, 0xf8, 0xf0, 0x0,  0x0,
    0xf8, 0xf8, 0x0, 0x0, 0xf8, 0xf8, 0x1, 0x0, 0xf8, 0xf8, 0xff, 0x0,
};
static const uint8 kSpr09A_SumoBro_Tiles[24] = {
    0x98, 0x99, 0xa7, 0xa8, 0x98, 0x99, 0xaa, 0xab, 0x8a, 0x66, 0xaa, 0xab,
    0xee, 0xee, 0xc5, 0xc6, 0x80, 0x80, 0xc1, 0xc3, 0x80, 0x80, 0xc1, 0xc3,
};
static const uint8 kSpr09A_SumoBro_TileSize[24] = {
    0x0, 0x0, 0x2, 0x2, 0x0, 0x0, 0x2, 0x2, 0x2, 0x2, 0x2, 0x2,
    0x2, 0x2, 0x2, 0x2, 0x2, 0x2, 0x2, 0x2, 0x2, 0x2, 0x2, 0x2,
};
static const uint8 kSpr02B_SumoLightning_FireInitialXPosLo[5] = {
    0xfc, 0xc, 0xec, 0x1c, 0xdc,
};
static const uint8 kSpr02B_SumoLightning_FireInitialXPosHi[5] = {
    0xff, 0x0, 0xff, 0x0, 0xff,
};
static const uint8 kSpr099_VolcanoLotus_Tiles[3] = {
    0x8e,
    0x9e,
    0xe2,
};
static const uint8 kSpr099_VolcanoLotus_FireInitialXSpeed[4] = {
    0x10,
    0xf0,
    0x6,
    0xfa,
};
static const uint8 kSpr099_VolcanoLotus_FireInitialYSpeed[4] = {
    0xec,
    0xec,
    0xe8,
    0xe8,
};
static const uint8 kSpr045_DirectionalCoins_XSpeed[4] = {
    0x0,
    0x0,
    0xf0,
    0x10,
};
static const uint8 kSpr045_DirectionalCoins_YSpeed[4] = {
    0xf0,
    0x10,
    0x0,
    0x0,
};
static const uint8 kSpr045_DirectionalCoins_DATA_02E201[16] = {
    0x0, 0x3, 0x2, 0x0, 0x1, 0x3, 0x2, 0x0,
    0x0, 0x3, 0x2, 0x0, 0x0, 0x0, 0x0, 0x0,
};
static const uint8 kSpr045_DirectionalCoins_DATA_02E211[4] = {
    0x1,
    0x0,
    0x3,
    0x2,
};
static const uint8 kSpr090_GreenGasBubble_XSpeed[2] = {
    0x10,
    0xf0,
};
static const uint8 kSpr090_GreenGasBubble_Acceleration[2] = {
    0x1,
    0xff,
};
static const uint8 kSpr090_GreenGasBubble_MaxYSpeed[2] = {
    0x10,
    0xf0,
};
static const uint8 kSpr090_GreenGasBubble_DATA_02E352[16] = {
    0x0, 0x10, 0x20, 0x30, 0x0, 0x10, 0x20, 0x30,
    0x0, 0x10, 0x20, 0x30, 0x0, 0x10, 0x20, 0x30,
};
static const uint8 kSpr090_GreenGasBubble_DATA_02E362[16] = {
    0x0,  0x0,  0x0,  0x0,  0x10, 0x10, 0x10, 0x10,
    0x20, 0x20, 0x20, 0x20, 0x30, 0x30, 0x30, 0x30,
};
static const uint8 kSpr090_GreenGasBubble_Tiles[16] = {
    0x80, 0x82, 0x84, 0x86, 0xa0, 0xa2, 0xa4, 0xa6,
    0xa0, 0xa2, 0xa4, 0xa6, 0x80, 0x82, 0x84, 0x86,
};
static const uint8 kSpr090_GreenGasBubble_Prop[16] = {
    0x3b, 0x3b, 0x3b, 0x3b, 0x3b, 0x3b, 0x3b, 0x3b,
    0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb,
};
static const uint8 kSpr090_GreenGasBubble_DATA_02E392[16] = {
    0x0, 0x0, 0x2, 0x2, 0x0, 0x0, 0x2, 0x2,
    0x1, 0x1, 0x3, 0x3, 0x1, 0x1, 0x3, 0x3,
};
static const uint8 kSpr090_GreenGasBubble_DATA_02E3A2[4] = {
    0x0,
    0x1,
    0x2,
    0x1,
};
static const uint8 kSpr090_GreenGasBubble_DATA_02E3A6[4] = {
    0x2,
    0x1,
    0x0,
    0x1,
};
static const uint8 kSpr08F_ScalePlatform_MushrmScaleTiles[4] = {
    0x2,
    0x7,
    0x7,
    0x2,
};
static const uint8 kSpr052_MovingLedgeHole_XDisp[4] = {
    0x0,
    0x8,
    0x18,
    0x20,
};
static const uint8 kSpr052_MovingLedgeHole_Tiles[4] = {
    0xeb,
    0xea,
    0xea,
    0xeb,
};
static const uint8 kSpr052_MovingLedgeHole_Prop[4] = {
    0x71,
    0x31,
    0x31,
    0x31,
};
static const uint8 kSpr047_SwimmingAndJumpingCheepCheep_XSpeed[2] = {
    0x14,
    0xec,
};
static const uint8 kSpr049_ShiftingPipe_YSpeed[4] = {
    0x0,
    0xf0,
    0x0,
    0x10,
};
static const uint8 kSpr049_ShiftingPipe_DATA_02E839[4] = {
    0x20,
    0x40,
    0x20,
    0x40,
};
static const uint8 kSpr049_ShiftingPipe_LeftTileToSpawn[4] = {
    0x0,
    0x14,
    0x0,
    0x2,
};
static const uint8 kSpr049_ShiftingPipe_RightTileToSpawn[4] = {
    0x0,
    0x15,
    0x0,
    0x2,
};
static const uint8 kSpr04B_PipeLakitu_HeadTiles[3] = {
    0xec,
    0xa8,
    0xce,
};
static const uint8 kSpr04B_PipeLakitu_BodyTiles[3] = {
    0xee,
    0xee,
    0xee,
};
static const uint8 kSprXXX_SuperKoopas_NonGroundedKoopaXSpeed[2] = {
    0x18,
    0xe8,
};
static const uint8 kSprXXX_SuperKoopas_MaxXSpeed[2] = {
    0x18,
    0xe8,
};
static const uint8 kSprXXX_SuperKoopas_XAcceleration[2] = {
    0x1,
    0xff,
};
static const uint8 kSprXXX_SuperKoopas_XDisp[72] = {
    0x8, 0x8,  0x10, 0x0, 0x8,  0x8,  0x10, 0x0, 0x8,  0x10, 0x10, 0x0,
    0x8, 0x10, 0x10, 0x0, 0x9,  0x9,  0x0,  0x0, 0x9,  0x9,  0x0,  0x0,
    0x8, 0x10, 0x0,  0x0, 0x8,  0x10, 0x0,  0x0, 0x8,  0x10, 0x0,  0x0,
    0x0, 0x0,  0xf8, 0x0, 0x0,  0x0,  0xf8, 0x0, 0x0,  0xf8, 0xf8, 0x0,
    0x0, 0xf8, 0xf8, 0x0, 0xff, 0xff, 0x0,  0x0, 0xff, 0xff, 0x0,  0x0,
    0x0, 0xf8, 0x0,  0x0, 0x0,  0xf8, 0x0,  0x0, 0x0,  0xf8, 0x0,  0x0,
};
static const uint8 kSprXXX_SuperKoopas_YDisp[36] = {
    0x0,  0x8,  0x8, 0x0, 0x0,  0x8,  0x8, 0x0, 0x3,  0x3,  0x8, 0x0,
    0x3,  0x3,  0x8, 0x0, 0xff, 0x7,  0x0, 0x0, 0xff, 0x7,  0x0, 0x0,
    0xfd, 0xfd, 0x0, 0x0, 0xfd, 0xfd, 0x0, 0x0, 0xfd, 0xfd, 0x0, 0x0,
};
static const uint8 kSprXXX_SuperKoopas_Tiles[36] = {
    0xc8, 0xd8, 0xd0, 0xe0, 0xc9, 0xd9, 0xc0, 0xe2, 0xe4, 0xe5, 0xf2, 0xe0,
    0xf4, 0xf5, 0xf2, 0xe0, 0xda, 0xca, 0xe0, 0xcf, 0xdb, 0xcb, 0xe0, 0xcf,
    0xe4, 0xe5, 0xe0, 0xcf, 0xf4, 0xf5, 0xe2, 0xcf, 0xe4, 0xe5, 0xe2, 0xcf,
};
static const uint8 kSprXXX_SuperKoopas_Prop[36] = {
    0x3, 0x3, 0x3, 0x0, 0x3,  0x3,  0x3,  0x0, 0x3,  0x3,  0x1,  0x1,
    0x3, 0x3, 0x1, 0x1, 0x83, 0x83, 0x80, 0x0, 0x83, 0x83, 0x80, 0x0,
    0x3, 0x3, 0x0, 0x1, 0x3,  0x3,  0x0,  0x1, 0x3,  0x3,  0x0,  0x1,
};
static const uint8 kSprXXX_SuperKoopas_TileSize[36] = {
    0x0, 0x0, 0x0, 0x2, 0x0, 0x0, 0x0, 0x2, 0x0, 0x0, 0x0, 0x2,
    0x0, 0x0, 0x0, 0x2, 0x0, 0x0, 0x2, 0x0, 0x0, 0x0, 0x2, 0x0,
    0x0, 0x0, 0x2, 0x0, 0x0, 0x0, 0x2, 0x0, 0x0, 0x0, 0x2, 0x0,
};
static const uint8 kSprXXX_SuperKoopas_DATA_02ED39[2] = {
    0x10,
    0xa,
};
static const uint8 kSpr061_SkullRaft_Init_XPosOffset[3] = {
    0x10,
    0x20,
    0x30,
};
static const uint8 kSpr06A_CoinGameCloud_Acceleration[2] = {
    0x1,
    0xff,
};
static const uint8 kSpr06A_CoinGameCloud_MaxYSpeed[2] = {
    0x10,
    0xf0,
};
static const uint8 kSpr086_Wiggler_Init_WigglerSegmentTablePointerLo[4] = {
    0x0,
    0x80,
    0x0,
    0x80,
};
static const uint8 kSpr086_Wiggler_Init_WigglerSegmentTablePointerHi[4] = {
    0x0,
    0x0,
    0x1,
    0x1,
};
static const uint8 kSpr086_Wiggler_XSpeed[4] = {
    0x8,
    0xf8,
    0x10,
    0xf0,
};
static const uint8 kSpr086_Wiggler_DATA_02F103[5] = {
    0x0, 0x1e, 0x3e, 0x5e, 0x7e,
};
static const uint8 kSpr086_Wiggler_WigglerYDisp[4] = {
    0x0,
    0x1,
    0x2,
    0x1,
};
static const uint8 kSpr086_Wiggler_WigglerTiles[4] = {
    0xc4,
    0xc6,
    0xc8,
    0xc6,
};
static const uint8 kSpr086_Wiggler_FlowerXDisp[2] = {
    0x0,
    0x8,
};
static const uint8 kSpr086_Wiggler_EyeXDisp[2] = {
    0x4,
    0x4,
};
static const uint8 kSpr08A_Bird_DATA_02F33C[4] = {
    0x2,
    0x3,
    0x5,
    0x1,
};
static const uint8 kSpr08A_Bird_XSpeed[2] = {
    0x8,
    0xf8,
};
static const uint8 kSpr08A_Bird_Tiles[5] = {
    0xd2, 0xd3, 0xd0, 0xd1, 0x9b,
};
static const uint8 kSpr08A_Bird_Direction[2] = {
    0x71,
    0x31,
};
static const uint8 kSpr08A_Bird_Palette[4] = {
    0x8,
    0x4,
    0x6,
    0xa,
};
static const uint8 kSpr08A_Bird_BirdOAMIndex[4] = {
    0x30,
    0x34,
    0x48,
    0x3c,
};
static const uint8 kSpr08B_FireplaceSmoke_DATA_02F463[25] = {
    0x3, 0x4, 0x5, 0x4, 0x5, 0x6, 0x5, 0x6, 0x7, 0x6, 0x7, 0x8, 0x7,
    0x8, 0x7, 0x8, 0x7, 0x8, 0x7, 0x8, 0x7, 0x8, 0x7, 0x8, 0x7,
};
static const uint8 kSpr08C_SideExitAndFireplace_TopTile[2] = {
    0xd4,
    0xab,
};
static const uint8 kSpr08C_SideExitAndFireplace_BottomTile[2] = {
    0xbb,
    0x9a,
};
static const uint8 kSpr08D_GhostHouseDoor_DATA_02F59E[10] = {
    0x8, 0x18, 0xf8, 0xf8, 0xf8, 0xf8, 0x28, 0x28, 0x28, 0x28,
};
static const uint8 kSpr08D_GhostHouseDoor_DATA_02F5A8[10] = {
    0x0, 0x0, 0xff, 0xff, 0xff, 0xff, 0x0, 0x0, 0x0, 0x0,
};
static const uint8 kSpr08D_GhostHouseDoor_YDisp[10] = {
    0x5f, 0x5f, 0x8f, 0x97, 0xa7, 0xaf, 0x8f, 0x97, 0xa7, 0xaf,
};
static const uint8 kSpr08D_GhostHouseDoor_Tile[10] = {
    0x9c, 0x9e, 0xa0, 0xb0, 0xb0, 0xa0, 0xa0, 0xb0, 0xb0, 0xa0,
};
static const uint8 kSpr08D_GhostHouseDoor_Prop[10] = {
    0x23, 0x23, 0x2d, 0x2d, 0xad, 0xad, 0x6d, 0x6d, 0xed, 0xed,
};
static const uint8 kDrawNoYoshiSign_XDisp[8] = {
    0xf8, 0x8, 0xf8, 0x8, 0x0, 0x0, 0x0, 0x0,
};
static const uint8 kDrawNoYoshiSign_YDisp[8] = {
    0x0, 0x0, 0x10, 0x10, 0x20, 0x30, 0x40, 0x8,
};
static const uint8 kDrawNoYoshiSign_Tiles[8] = {
    0xc7, 0xa7, 0xa7, 0xc7, 0xa9, 0xc9, 0xc9, 0xe0,
};
static const uint8 kDrawNoYoshiSign_Prop[8] = {
    0xa9, 0x69, 0xa9, 0x69, 0x29, 0x29, 0x29, 0x6b,
};
static const uint8 kDrawBigCastleGate_XDisp[12] = {
    0x0, 0x10, 0x20, 0x0, 0x10, 0x20, 0x0, 0x10, 0x20, 0x0, 0x10, 0x20,
};
static const uint8 kDrawBigCastleGate_YDisp[12] = {
    0x0, 0x0, 0x0, 0x10, 0x10, 0x10, 0x20, 0x20, 0x20, 0x30, 0x30, 0x30,
};
static const uint8 kDrawGhostHouseEntranceDoor_XDisp[32] = {
    0x0,  0x0,  0x0,  0x0,  0x10, 0x10, 0x10, 0x10, 0x0,  0x0,  0x0,
    0x0,  0x10, 0x10, 0x10, 0x10, 0x0,  0x0,  0x0,  0x0,  0x10, 0x10,
    0x10, 0x10, 0xf2, 0xf2, 0xf2, 0xf2, 0x1e, 0x1e, 0x1e, 0x1e,
};
static const uint8 kDrawGhostHouseEntranceDoor_YDisp[8] = {
    0x0, 0x8, 0x18, 0x20, 0x0, 0x8, 0x18, 0x20,
};
static const uint8 kDrawGhostHouseEntranceDoor_Prop[8] = {
    0x7d, 0x7d, 0xfd, 0xfd, 0x3d, 0x3d, 0xbd, 0xbd,
};
static const uint8 kDrawGhostHouseEntranceDoor_Tiles[32] = {
    0xa0, 0xb0, 0xb0, 0xa0, 0xa0, 0xb0, 0xb0, 0xa0, 0xa3, 0xb3, 0xb3,
    0xa3, 0xa3, 0xb3, 0xb3, 0xa3, 0xa2, 0xb2, 0xb2, 0xa2, 0xa2, 0xb2,
    0xb2, 0xa2, 0xa3, 0xb3, 0xb3, 0xa3, 0xa3, 0xb3, 0xb3, 0xa3,
};
static const uint8 kDrawGhostHouseEntranceDoor_OAMIndexes[8] = {
    0x40, 0x44, 0x48, 0x4c, 0xf0, 0xf4, 0xf8, 0xfc,
};
static const uint8 kDrawGhostHouseEntranceDoor_AnimationFrame[16] = {
    0x0, 0x1, 0x2, 0x3, 0x3, 0x3, 0x3, 0x3,
    0x3, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1, 0x0,
};
static const uint8 kClusterSpr07_ReappearingBoo_DATA_02F837[2] = {
    0x1,
    0xff,
};
static const uint8 kClusterSpr07_ReappearingBoo_DATA_02F839[4] = {
    0x0,
    0xff,
    0x2,
    0xe,
};
static const uint8 kClusterSpr06_SumoBroFlame_DATA_02F8FC[8] = {
    0x0, 0x10, 0x0, 0x10, 0x8, 0x10, 0xff, 0x10,
};
static const uint8 kClusterSpr06_SumoBroFlame_Tiles[8] = {
    0xdc, 0xec, 0xcc, 0xec, 0xcc, 0xdc, 0x0, 0xcc,
};
static const uint8 kClusterSpr06_SumoBroFlame_DATA_02F90C[16] = {
    0x3, 0x3, 0x3, 0x3, 0x2, 0x1, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x1, 0x2, 0x3, 0x3,
};
// todo: oob
static const uint8 kClusterSpr06_SumoBroFlame_DATA_02F9AA[7] = {
    0x2, 0xa, 0x12, 0x1a, 0x8a, 0x45, 0x13};
static const uint8 kClusterSpr05_CandleFlame_DATA_02FA02[8] = {
    0x3, 0x7, 0x7, 0x7, 0xf, 0x7, 0x7, 0xf,
};
static const uint8 kClusterSpr05_CandleFlame_OAMIndex[4] = {
    0xf0,
    0xf4,
    0xf8,
    0xfc,
};
static const uint8 kClusterSpr05_CandleFlame_Tiles[4] = {
    0xe2,
    0xe4,
    0xe2,
    0xe4,
};
static const uint8 kClusterSpr05_CandleFlame_Prop[4] = {
    0x9,
    0x9,
    0x49,
    0x49,
};
static const uint16 kClusterSpr04_BooRing_DATA_02FA84[10] = {
    0x0, 0x28, 0x50, 0x78, 0xa0, 0xc8, 0xf0, 0x118, 0x140, 0x168,
};
static const uint8 kClusterSpr03_BooCeiling_DATA_02FBBB[2] = {
    0x1,
    0xff,
};
static const uint8 kClusterSpr03_BooCeiling_DATA_02FBBD[2] = {
    0x8,
    0xf8,
};
static const uint8 kClusterSpr03_BooCeiling_BooCeilingTiles[8] = {
    0x88, 0x8c, 0xa8, 0x8e, 0xaa, 0xae, 0x88, 0x8c,
};
static const uint8 kClusterSpr03_BooCeiling_BatCeilingTiles[4] = {
    0xae,
    0xae,
    0xc0,
    0xeb,
};
static const uint8 kClusterSpriteOAMIndexes[20] = {
    0xe0, 0xe4, 0xe8, 0xec, 0xf0, 0xf4, 0xf8, 0xfc, 0x5c, 0x58,
    0x54, 0x50, 0x4c, 0x48, 0x44, 0x40, 0x3c, 0x38, 0x34, 0x30,
};
static const uint8 kClusterSpr01_1up_OAMIndex[8] = {
    0x90, 0x94, 0x98, 0x9c, 0xa0, 0xa4, 0xa8, 0xac,
};

void DropReservedItem() { // 028008
  uint8 v0;
  v0 = player.current_item_box();
  if (player.current_item_box()) {
    player.current_item_box() = 0;
    AudioManager::PlaySfx3(12);
    int32 k = SpritePool::AllocateSlot(true);
    if (k < 0) {
      if ((--sprites.slot_to_overwrite() & 0x80) != 0)
        sprites.slot_to_overwrite() = 1;
      k = sprites.slot_to_overwrite() + 10;
      if (Sprite((uint8)(sprites.slot_to_overwrite() + 10)).spriteid() == 125 &&
          Sprite(k).current_status() == 11) {
        timers.inflate_from_pballoon() = 0;
      }
    }
    Sprite(k).current_status() = 8;
    Sprite(k).spriteid() = v0 + 115;
    InitializeNormalSpriteRAMTables(k);
    SetSprXPos(k, mirror.current_layer1_xpos() + 120);
    SetSprYPos(k, mirror.current_layer1_ypos() + 32);
    ++Sprite(k).table1534();
  }
}

void BobOmbExplosion(int32 k) { // 02808a
  GetDrawInfoRes drt;
  Sprite(k).property_bits1656() = 0;
  Sprite(k).property_bits1662() = 17;
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  if (!game_flags.sprites_locked())
    ++Sprite(k).table1570();
  if (Sprite(k).decrementing_table1540()) {
    if (((Sprite(k).decrementing_table1540() >> 1) & 3) == 3) {
      BobOmbExplosion_ExplodeSprites(k);
      if ((uint8)(Sprite(k).decrementing_table1540() - 16) < 0x20)
        CheckPlayerToNormalSpriteCollision(k);
    }
    uint8 r15;
    r15 = 4;
    do {
      int8 v4;
      v4 = Sprite(k).decrementing_table1540() >> 1;
      uint8 r2;
      r2 = v4 & 3;
      uint8 r0;
      r0 = Sprite(k).xpos_lo() - mirror.current_layer1_xpos() + 4;
      uint8 r1;
      r1 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos() + 4;
      uint8 v1;
      v1 = r15;
      if ((v4 & 4) != 0)
        v1 = r15 + 5;
      do {
        r0 += kBobOmbExplosion_BombExplosionX[v1];
        r1 += kBobOmbExplosion_BombExplosionY[v1];
      } while ((--r2 & 0x80) == 0);
      uint8 v2;
      v2 = Sprite(k).oamindex() + 4 * r15;
      OamEnt *oam;
      oam = get_OamEnt(oam_state.buf(), v2);
      oam[64].xpos = r0;
      oam[64].ypos = r1;
      oam[64].charnum = -68;
      oam[64].flags = sprites.tile_priority() |
                      (2 * ((counters.global_frames() >> 2) & 3) + 1);
      sprites.oamtile_size_buffer()[(v2 >> 2) + 64] = 0;
    } while ((--r15 & 0x80) == 0);
    Spr070_Pokey_Bank02SpriteEntry(k, 0, 4);
  } else {
    Sprite(k).current_status() = 0;
  }
}

void BobOmbExplosion_ExplodeSprites(uint8 k) { // 028139
  for (int i = SpritePool::LastIndex(); i >= 0; --i) {
    if (i != sprites.current_slotid() && Sprite(i).current_status() >= 8)
      BobOmbExplosion_ExplodeKillSpr(k, i);
  }
}

void BobOmbExplosion_ExplodeKillSpr(uint8 k, int32 j) { // 028150
  CollInfo ci;
  Hitbox::GetSpriteClippingB(j, &ci);
  Hitbox::GetSpriteClippingA(k, &ci);
  if (Hitbox::CheckContactLegacy(&ci)) {
    if ((Sprite(j).property_bits167a() & 2) == 0) {
      Sprite(j).current_status() = 2;
      Sprite(j).yspeed() = -64;
      Sprite(j).xspeed() = 0;
    }
  }
}

void GameMode14_InLevel_02827D() { // 02827d
  misc.morton_roy_ludwig_background_xoffset() = mirror.current_layer1_xpos();
  // r5 = -(int8)mirror.current_layer1_xpos();
  int8 v0;
  v0 = 0;
  if (mirror.current_layer1_xpos() & 0x100)
    v0 = 0x80;
  misc.morton_roy_ludwig_background_xoffset() =
      (misc.morton_roy_ludwig_background_xoffset() >> 1) + v0;
  uint8 r8;
  r8 = -misc.morton_roy_ludwig_background_xoffset();
  int8 v1;
  v1 = 0;
  if ((mirror.current_layer1_xpos() & 0x200) != 0)
    v1 = 0x80;
  misc.morton_roy_ludwig_background_xoffset() =
      -(int8)((misc.morton_roy_ludwig_background_xoffset() >> 1) + v1);
  uint16 v2;
  v2 = 356;
  uint16 r3w = 356;
  do {
    get_OamEnt(oam_state.buf(), v2)[3].ypos = -16;
    v2 += 4;
  } while (v2 < 0x18C);
  uint16 r12w = 0;
  uint16 v3;
  v3 = 56;
  uint16 v4;
  v4 = 224;
  if (Sprite(9).table187b() == 1) {
    r12w = 57;
    v3 = 29;
    v4 = 252;
  }
  do {
    uint16 r0w = v3;
    uint16 r10w = r12w + v3;
    uint16 v5;
    v5 = r12w + v3;
    uint8 v6;
    v6 = kGameMode14_InLevel_DATA_028178[v5] + r8;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v4);
    oam[3].xpos = v6;
    uint8 r2;
    r2 = v6;
    uint8 r7;
    r7 = extra_state.shaking_layer1_disp_y_ref();
    int8 v8;
    v8 = 0;
    if (__CFSHL__(extra_state.shaking_layer1_disp_y_ref(), 1))
      v8 = 0x80;
    r7 = (r7 >> 1) + v8;
    oam[3].ypos = kGameMode14_InLevel_DATA_0281CF[v5] - 1 - r7;
    if (!game_flags.update_background_sprites_in_koopa_kid_rooms()) {
      oam[3].charnum = kGameMode14_InLevel_DATA_028226[r10w];
      oam[3].flags = 13;
    }
    sprites.oamtile_size_buffer()[(v4 >> 2) + 3] = 2;
    if (r2 >= 0xF0 && Sprite(9).table187b() != 1) {
      uint16 v9;
      v9 = r3w;
      OamEnt *v10 = get_OamEnt(oam_state.buf(), v4);
      get_OamEnt(oam_state.buf(), r3w)[3] = v10[3];
      sprites.oamtile_size_buffer()[(v9 >> 2) + 3] = 3;
      r3w += 4;
    }
    v4 -= 4;
    v3 = r0w - 1;
  } while ((int16)v3 >= 0);
  game_flags.update_background_sprites_in_koopa_kid_rooms() = 1;
  if (Sprite(9).table187b() == 1) {
    OamEnt *v12 = get_OamEnt(oam_state.buf(), 0);
    v12[47].flags = -51;
    v12[48].flags = -51;
    v12[49].flags = -51;
    v12[50].flags = -51;
    v12[51].flags = -51;
    v12[52].flags = -51;
  } else if ((counters.local_frames() & 3) == 0) {
    uint8 r0;
    r0 = 0;
    do {
      uint8 v13;
      v13 = kGameMode14_InLevel_DATA_0283C8[r0];
      if ((GetRand() & 1) == 0) {
        OamEnt *v14 = get_OamEnt(oam_state.buf(), v13);
        v14[3].charnum ^= 2;
      }
      get_OamEnt(oam_state.buf(), v13)[3].flags = 9;
      ++r0;
    } while (r0 != 4);
  }
  GameMode14_InLevel_0283CE();
}

void GameMode14_InLevel_0283CE() { // 0283ce
  uint8 xposes[2] = {Sprite(9).table1534() - 30, Sprite(9).table160e() + 16};
  for (uint8 i = 1; (i & 0x80) == 0; --i) {
    int8 v1;
    v1 = *(&sprites.morton_and_roy_left_pillar_status() + i);
    if (v1) {
      if (v1 >= 0) {
        player.freeze_player_flag() =
            *(&sprites.morton_and_roy_left_pillar_status() + i);
        game_flags.sprites_locked() = v1;
        GameMode14_InLevel_0283F8(i);
      }
      GameMode14_InLevel_028439(i, xposes[i]);
    }
  }
}

void GameMode14_InLevel_0283F8(uint8 k) { // 0283f8
  uint8 v1;
  v1 = *(&sprites.morton_and_roy_left_pillar_yposition() + k) +
       (*(&sprites.morton_and_roy_left_pillar_yposition() + k) >> 5) + 1;
  if (v1 >= 0xB0) {
    *(&sprites.morton_and_roy_left_pillar_status() + k) *= 2;
    *(&sprites.morton_and_roy_left_pillar_status() + k) =
        (*(&sprites.morton_and_roy_left_pillar_status() + k) >> 1) + 0x80;
    timers.shake_layer1() = 48;
    AudioManager::PlaySfx3(9);
    if (k || sprites.morton_and_roy_right_pillar_status()) {
      if (k == 1) {
        game_flags.sprites_locked() = 0;
        player.freeze_player_flag() = 0;
      }
    } else {
      ++sprites.morton_and_roy_right_pillar_status();
      sprites.morton_and_roy_right_pillar_yposition() = 0;
    }
    v1 = -80;
  }
  *(&sprites.morton_and_roy_left_pillar_yposition() + k) = v1;
}

void GameMode14_InLevel_028439(uint8 k, uint8 xpos) { // 028439
  uint8 v1;
  v1 = kGameMode14_InLevel_DATA_0283CC[k];
  uint8 r0;
  r0 = 0;
  do {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v1);
    oam->ypos = -16;
    int8 v3;
    v3 = *(&sprites.morton_and_roy_left_pillar_yposition() + k) -
         mirror.current_layer1_ypos() -
         extra_state.shaking_layer1_disp_y_ref() - r0;
    if ((uint8)v3 < 0x20)
      break;
    if ((uint8)v3 < 0xA4)
      oam->ypos = v3;
    oam->xpos = xpos;
    int8 v4;
    v4 = -26;
    if (r0)
      v4 = 8;
    oam->charnum = v4;
    oam->flags = 13;
    sprites.oamtile_size_buffer()[v1 >> 2] = 2;
    v1 += 4;
    r0 += 16;
  } while (r0 < 0x90);
}

void sub_284A6(int32 k, uint8 a, uint8 r0, uint8 r2) { // 0284a6
  uint8 r3;
  r3 = a;
  uint8 r1;
  r1 = 2;
  do {
    SpawnWaterSplash_0284D8(k, r0, r2);
    r2 += r3;
  } while ((--r1 & 0x80) == 0);
}

void SpawnWaterSplash_VerticalCheepCheepEntry(int32 k) { // 0284bc
  SpawnWaterSplash_0284C2(k, 0x12);
}

void SpawnWaterSplash(int32 k) { // 0284c0
  SpawnWaterSplash_0284C2(k, 0);
}

void SpawnWaterSplash_0284C2(int32 k, uint8 a) { // 0284c2
  uint8 r0;
  r0 = a;
  uint8 r2;
  r2 = 0;
  if (Sprite(k).spriteid() == 65 || Sprite(k).spriteid() == 66) {
    if ((Sprite(k).yspeed() & 0x80) != 0)
      sub_284A6(k, 0xA, r0, r2);
  } else {
    SpawnWaterSplash_0284D8(k, r0, r2);
  }
}

void SpawnWaterSplash_0284D8(int32 k, uint8 r0, uint8 r2) { // 0284d8
  if (!CheckIfNormalSpriteOffScreen(k)) {
    uint8 j = 11;
    while (MinorExtSprite(j).spriteid()) {
      if ((--j & 0x80) != 0)
        return;
    }
    MinorExtSprite(j).ypos_lo() = (Sprite(k).ypos_lo() & 0xF0) + 3;
    SetHiLo(&MinorExtSprite(j).xpos_hi(), &MinorExtSprite(j).xpos_lo(),
            GetSprXPos(k) + r2);
    MinorExtSprite(j).spriteid() = 7;
    MinorExtSprite(j).timer() = r0;
  }
}

void SpawnLavaSplash(int32 k) { // 028528
  CheckIfNormalSpriteOffScreen(k);
  if (!Sprite(k).yoffscreen_flag()) {
    uint8 r0;
    r0 = 4;
    uint8 j = 7;
    do {
      while (ExtSprite(j).spriteid()) {
        if ((--j & 0x80) != 0)
          return;
      }
      ExtSprite(j).spriteid() = 7;
      SetHiLo(&ExtSprite(j).ypos_hi(), &ExtSprite(j).ypos_lo(), GetSprYPos(k));
      SetHiLo(&ExtSprite(j).xpos_hi(), &ExtSprite(j).xpos_lo(),
              GetSprXPos(k) + 4);
      ExtSprite(j).xspeed() = kSpawnLavaSplash_InitialXSpeed[GetRand() & 7];
      ExtSprite(j).yspeed() =
          kSpawnLavaSplash_InitialYSpeed[misc.random_byte2() & 7];
      ExtSprite(j).decrementing_table176f() =
          kSpawnLavaSplash_InitialAnimationFrameCounter[GetRand() & 7];
      --r0;
    } while ((r0 & 0x80) == 0);
  }
}

void SpawnSparkles_PlayerEntry() { // 02858f
  int8 v0;
  v0 = 31;
  uint8 v1;
  v1 = 0;
  if (!player.current_power_up()) {
    v0 = 15;
    v1 = 16;
  }
  uint8 r1;
  r1 = v1;
  GetRand();
  uint8 r0;
  r0 = player.ypos() + r1 + (misc.random_byte1() & v0);
  uint8 r2;
  r2 = player.xpos() + (misc.random_byte2() & 0xF) - 2;
  SpawnSparkles(r0, r2);
}

void SpawnSparkles(uint8 r0, uint8 r2) { // 0285ba
  uint8 v0;
  v0 = 11;
  while (MinorExtSprite(v0).spriteid()) {
    if ((--v0 & 0x80) != 0)
      return;
  }
  MinorExtSprite(v0).spriteid() = 5;
  MinorExtSprite(v0).yspeed() = 0;
  MinorExtSprite(v0).ypos_lo() = r0;
  MinorExtSprite(v0).xpos_lo() = r2;
  MinorExtSprite(v0).timer() = 23;
}

void Spr033_Podoboo_SpawnPodobooFire(int32 k) { // 0285df
  if (!CheckIfNormalSpriteOffScreen(k)) {
    uint8 j = 11;
    while (MinorExtSprite(j).spriteid()) {
      if ((--j & 0x80) != 0)
        return;
    }
    GetRand();
    MinorExtSprite(j).spriteid() = 4;
    MinorExtSprite(j).yspeed() = 0;
    SetHiLo(&MinorExtSprite(j).xpos_hi(), &MinorExtSprite(j).xpos_lo(),
            GetSprXPos(k) + (uint8)((misc.random_byte1() & 0xF) - 3));
    SetHiLo(&MinorExtSprite(j).ypos_hi(), &MinorExtSprite(j).ypos_lo(),
            GetSprYPos(k) + (uint8)((misc.random_byte2() & 7) + 7));
    MinorExtSprite(j).timer() = 23;
  }
}

uint8 GrabThrowBlockBlock() { // 02862f
  int32 j = FindFreeNormalSpriteSlot_HighPriority();
  if (j < 0)
    return j;
  Sprite(j).current_status() = 11;
  SetSprYPos(j, player.ypos());
  Sprite(j).xpos_lo() = player.xpos();
  Sprite(j).xpos_hi() = *((uint8 *)&player.xpos() + j + 1); // wtf?
  Sprite(j).spriteid() = 83;
  InitializeNormalSpriteRAMTables(j);
  Sprite(j).decrementing_table1540() = -1;
  timers.display_player_pick_up_pose() = 8;
  player.carrying_something_flag2() = 8;
  return 0;
}

void SpawnBrickPieces(uint8 a) { // 028663
  uint8 r0;
  r0 = a;
  uint8 v1;
  v1 = 3;
  uint8 j = 11;
LABEL_2:
  if (!MinorExtSprite(j).spriteid())
    goto LABEL_7;
  do {
    if ((--j & 0x80) == 0)
      goto LABEL_2;
    if ((--sprites.mextspr_slot_to_overwrite() & 0x80) != 0)
      sprites.mextspr_slot_to_overwrite() = 11;
    j = sprites.mextspr_slot_to_overwrite();
  LABEL_7:
    AudioManager::PlaySfx3(7);
    MinorExtSprite(j).spriteid() = 1;
    SetHiLo(&MinorExtSprite(j).xpos_hi(), &MinorExtSprite(j).xpos_lo(),
            level.xpos() + kSpawnBrickPieces_xlo[v1]);
    SetHiLo(&MinorExtSprite(j).ypos_hi(), &MinorExtSprite(j).ypos_lo(),
            level.ypos() + kSpawnBrickPieces_ylo[v1]);
    MinorExtSprite(j).yspeed() = kSpawnBrickPieces_InitialYSpeed[v1];
    MinorExtSprite(j).xspeed() = kSpawnBrickPieces_InitialXSpeed[v1];
    MinorExtSprite(j).timer() = r0;
    --v1;
  } while ((v1 & 0x80) == 0);
}

void YoshiStompRoutine() { // 0286bf
  if (!counters.consecutive_enemies_stomped()) {
    uint8 j = InitializeBlockPunchAttack();
    BounceSprite(j).type() = 2;
    SetHiLo(&BounceSprite(j).hitbox_y_hi(), &BounceSprite(j).hitbox_x_lo(),
            player.xpos()); // snes bug
    SetHiLo(&BounceSprite(j).hitbox_y_hi(), &BounceSprite(j).hitbox_y_lo(),
            player.ypos() + 32);
    SpawnYoshiStompSmoke();
  }
}

uint8 InitializeBlockPunchAttack() { // 0286ed
  uint8 j = 3;
  while (BounceSprite(j).type()) {
    if ((--j & 0x80) != 0) {
      ++j;
      break;
    }
  }
  SetHiLo(&BounceSprite(j).hitbox_x_hi(), &BounceSprite(j).hitbox_x_lo(),
          level.xpos());
  SetHiLo(&BounceSprite(j).hitbox_y_hi(), &BounceSprite(j).hitbox_y_lo(),
          level.ypos());
  if ((uint8)misc.current_layer_being_processed()) {
    SetHiLo(&BounceSprite(j).hitbox_x_hi(), &BounceSprite(j).hitbox_x_lo(),
            level.xpos() - misc.second_level_layer_xpos());
    SetHiLo(&BounceSprite(j).hitbox_y_hi(), &BounceSprite(j).hitbox_y_lo(),
            level.ypos() - misc.second_level_layer_ypos());
  }
  BounceSprite(j).type() = 1;
  BounceSprite(j).interact_timer() = 6;
  return j;
}

void SpawnBounceSprite(uint8 r4, uint8 r5, uint8 r6, uint8 r7) { // 028752
  if (r4 == 7) {
    uint8 v0;
    v0 = player.current_character() + __CFSHL__(player.current_character(), 1) +
         2 * player.current_character();
    uint8 v1;
    v1 = *(&player.mario_score_lo() + v0);
    *(&player.mario_score_lo() + v0) = v1 + 5;
    if (v1 >= 0xFB && (*(&player.mario_score_mid() + v0))++ == 0xFF)
      ++*(&player.mario_score_hi() + v0);
    player.yspeed() = -48;
    SpawnBrickPieces(0);
    InitializeBlockPunchAttack();
    level.map16_to_generate() = 2;
    GenerateTile();
  } else {
    uint8 v3;
    v3 = 3;
    while (BounceSprite(v3).spriteid()) {
      if ((--v3 & 0x80) != 0) {
        if ((--sprites.bounce_spr_slot_to_overwrite() & 0x80) != 0)
          sprites.bounce_spr_slot_to_overwrite() = 3;
        uint8 j = sprites.bounce_spr_slot_to_overwrite();
        if (BounceSprite(j).spriteid() == 7) {
          uint16 v4;
          v4 = level.xpos();
          uint16 v5;
          v5 = level.ypos();
          level.xpos() =
              PAIR16(BounceSprite(j).xpos_hi(), BounceSprite(j).xpos_lo());
          uint16 t;
          t = PAIR16(BounceSprite(j).ypos_hi(), BounceSprite(j).ypos_lo()) + 12;
          level.ypos() = t & ~0xF;
          level.map16_to_generate() = BounceSprite(j).map16_tile_to_spawn();
          // uint8 v12 = r4;
          // uint8 v11 = r5;
          // uint8 v10 = r6;
          // uint8 v9 = r7;
          GenerateTile();
          // r7 = v9;
          // r6 = v10;
          // r5 = v11;
          // r4 = v12;
          level.ypos() = v5;
          level.xpos() = v4;
        }
        v3 = sprites.bounce_spr_slot_to_overwrite();
        break;
      }
    }
    uint8 v6;
    v6 = r4;
    if (r4 < 0x10) {
      if (r4 == 5)
        AudioManager::PlaySfx1(11);
      BounceSprite(v3).yxppccct() = kSpawnBounceSprite_BlockBounce[r4];
    } else {
      r4 = 0;
      BounceSprite(v3).yxppccct() = kSpawnBounceSprite_BlockBounce[v6 - 9];
    }
    BounceSprite(v3).spriteid() = r4 + 1;
    BounceSprite(v3).current_status() = 0;
    BounceSprite(v3).xpos_lo() = level.xpos();
    BounceSprite(v3).xpos_hi() = HIBYTE(level.xpos());
    BounceSprite(v3).ypos_lo() = level.ypos();
    BounceSprite(v3).ypos_hi() = HIBYTE(level.ypos());
    int8 v7;
    v7 = 0;
    if (misc.current_layer_being_processed() & 1)
      v7 = 0x80;
    uint8 r8;
    r8 = ((uint8)misc.current_layer_being_processed() >> 2) + v7;
    BounceSprite(v3).yspeed() = kSpawnBounceSprite_BlockBounceYSpeed[r6];
    BounceSprite(v3).xspeed() = kSpawnBounceSprite_BlockBounceXSpeed[r6];
    BounceSprite(v3).properties() = r8 | r6;
    BounceSprite(v3).map16_tile_to_spawn() = r7;
    BounceSprite(v3).timer() = 8;
    if (BounceSprite(v3).spriteid() == 7)
      extra_state.bounce_spr07_spinning_turn_block_despawn_timer_ref()[v3] = -1;
    InitializeBlockPunchAttack();
    SpawnBounceSprite_02887D(r5);
  }
}

void SpawnBounceSprite_02887D(uint8 r5) { // 02887d
  uint8 j;

  if (!r5)
    return;
  if (r5 < 8 && r5 >= 6) {
    if (r5 == 7 && !level.multi_coin_block_timer())
      level.multi_coin_block_timer() = -1;
    goto LABEL_7;
  }
  if (r5 != 11 || (level.xpos() & 0x30) != 32) {
    switch (r5) {
    case 0x10:
      goto LABEL_16;
    case 8:
      if (sprites.sprite_memory_setting()) {
      LABEL_16:
        j = FindFreeNormalSpriteSlot_HighPriority();
        if ((j & 0x80) != 0)
          return;
        goto LABEL_24;
      }
      break;
    case 0xC:
      goto LABEL_16;
    }
  }
  j = SpritePool::AllocateSlot(true);
  if (j == 0xFF) {
    if ((--sprites.slot_to_overwrite() & 0x80) != 0)
      sprites.slot_to_overwrite() = 1;
    j = sprites.slot_to_overwrite() + 10;
  }
LABEL_24:
  misc.scratch7e185e() = j;
  uint8 v1;
  v1 = r5;
  Sprite(j).current_status() = kSpawnBounceSprite_StatusOfSprInBlk[r5];
  if (yoshi.stray_yoshi_flag())
    v1 += 17;
  sprites.second_tracked_sprite_index() = v1;
  uint8 v2;
  v2 = kSpawnBounceSprite_SpriteInBlock[v1];
  Sprite(j).spriteid() = v2;
  // r14 = v2;
  uint8 v3;
  v3 = 2;
  if (v2 < 0x81 && v2 >= 0x79)
    v3 = 3;
  AudioManager::PlaySfx3(v3);
  InitializeNormalSpriteRAMTables(j);
  ++Sprite(j).xoffscreen_flag();
  if (Sprite(j).spriteid() == 69) {
    if (extra_state.spr45_directional_coins_no_respawn_flag_ref()) {
      Sprite(j).current_status() = 0;
    LABEL_7:
      SpawnBounceSprite_SpawnSpinningCoins();
      return;
    }
    AudioManager::PlayMusic(14);
    ++extra_state.spr45_directional_coins_no_respawn_flag_ref();
    extra_state.spr45_directional_coins_despawn_timer_ref() = 0;
  }
  SetSprXYPos(j, level.xpos(), level.ypos());
  if ((uint8)misc.current_layer_being_processed()) {
    SetSprXYPos(j, level.xpos() - misc.second_level_layer_xpos(),
                level.ypos() - misc.second_level_layer_ypos());
  }
  uint8 v5;
  v5 = Sprite(j).spriteid();
  switch (v5) {
  case 0x7D:;
    uint8 v6;
    v6 = (uint8)(Sprite(j).xpos_lo() & 0x30) >> 4;
    Sprite(j).current_status() = kSpawnBounceSprite_DATA_0288D9[v6];
    uint8 v7;
    v7 = kSpawnBounceSprite_DATA_0288D6[v6];
    Sprite(j).spriteid() = v7;
    uint8 v11;
    v11 = v7;
    InitializeNormalSpriteRAMTables(j);
    if (v11 == 125) {
      ++Sprite(j).table157c();
      return;
    }
    if (v11 == 126) {
      Sprite(j).table00c2() += 2;
      return;
    }
    break;
  case 4:
    Sprite(j).decrementing_table1540() = -1;
    break;
  case 0x3E: {
    bool v10;
    v10 = (Sprite(j).xpos_lo() & 0x10) != 0;
    Sprite(j).table151c() = v10;
    Sprite(j).table15f6() = kSpawnBounceSprite_DATA_028A42[v10];
    SpawnSmokePuff();
    break;
  }
  case 0x2C: {
    for (int i = SpritePool::LastIndex(); i >= 0; --i) {
      if (Sprite(i).current_status() >= 8 && Sprite(i).spriteid() == 45)
        goto LABEL_46;
    }
    uint8 v9;
    v9 = yoshi.stray_yoshi_flag();
    if (yoshi.stray_yoshi_flag())
    LABEL_46:
      v9 = 1;
    Sprite(j).table151c() = kSpawnBounceSprite_DATA_0288A1[v9];
    break;
  }
  default:
    Sprite(j).decrementing_table1540() = 62;
    break;
  }
  Sprite(j).yspeed() = -48;
  Sprite(j).decrementing_table154c() = 44;
  if ((Sprite(j).property_bits190f() & 0x80) != 0)
    Sprite(j).decrementing_table15ac() = 16;
}

void SpawnSmokePuff() { // 028a44
  uint8 v0;
  v0 = 3;
  while (SmokeSprite(v0).spriteid()) {
    if ((--v0 & 0x80) != 0) {
      ++v0;
      break;
    }
  }
  SmokeSprite(v0).spriteid() = 1;
  SmokeSprite(v0).ypos_lo() = level.ypos();
  SmokeSprite(v0).xpos_lo() = level.xpos();
  SmokeSprite(v0).timer() = 27;
}

void SpawnBounceSprite_SpawnSpinningCoins() { // 028a66
  uint8 v0;
  v0 = 3;
  while (BlockCoinSprite(v0).slotid()) {
    if ((--v0 & 0x80) != 0) {
      if ((--sprites.block_coin_spr_slot_to_overwrite() & 0x80) != 0)
        sprites.block_coin_spr_slot_to_overwrite() = 3;
      v0 = sprites.block_coin_spr_slot_to_overwrite();
      break;
    }
  }
  GiveCoins_OneCoin();
  ++BlockCoinSprite(v0).slotid();
  SetHiLo(&BlockCoinSprite(v0).xpos_hi(), &BlockCoinSprite(v0).xpos_lo(),
          level.xpos());
  SetHiLo(&BlockCoinSprite(v0).ypos_hi(), &BlockCoinSprite(v0).ypos_lo(),
          level.ypos() - 16);
  BlockCoinSprite(v0).layer_index() = misc.current_layer_being_processed();
  BlockCoinSprite(v0).yspeed() = -48;
}

void GameMode14_InLevel_Bank02() { // 028ab1
  int8 v0;

  if (misc._1up_handler()) {
    if (timers.give1up()) {
      --timers.give1up();
    } else {
      if (--misc._1up_handler())
        timers.give1up() = 35;
      AudioManager::PlaySfx3(5);
      ++player.current_life_count();
    }
  }
  if (timers.star_power() < 8) {
    uint8 v1;
    v1 = timers.unused_player_sparkle();
    if (!timers.unused_player_sparkle())
      goto LABEL_14;
    --timers.unused_player_sparkle();
    v0 = v1 & 1;
  } else {
    v0 = kGameMode14_InLevel_DATA_028AA9[timers.star_power() >> 5] &
         counters.global_frames();
  }
  if (!(HIBYTE(player.on_screen_pos_y()) |
        (uint8)(HIBYTE(player.on_screen_pos_x()) | v0)) &&
      (uint8)player.on_screen_pos_y() < 0xD0) {
    SpawnSparkles_PlayerEntry();
  }
LABEL_14:
  ProcessMinorExtendedSprites();
  ProcessBounceAndSmokeSprites();
  ProcessScoreSprites();
  ProcessExtendedSprites();
  ProcessSpinningCoinSprites();
  ProcessShooterSprites();
  ProcessGeneratorSprite();
  HandleCapeInteraction();
  ParseLevelSpriteList();
  if (timers.respawn_sprite()) {
    if (!(timers.disappearing_sprite() | game_flags.sprites_locked() |
          counters.global_frames() & 1) &&
        !--timers.respawn_sprite()) {
      int32 j = FindFreeNormalSpriteSlot_HighPriority();
      if (j >= 0) {
        Sprite(j).current_status() = 1;
        Sprite(j).spriteid() = sprites.sprite_to_respawn();
        SetSprXYPos(j, (mirror.current_layer1_xpos() - 32) & ~0x10,
                    sprites.ypos_of_respawning_sprite());
        InitializeNormalSpriteRAMTables(j);
      }
    }
  }
}

void ProcessMinorExtendedSprites() { // 028b67
  for (uint8 i = 11; (i & 0x80) == 0; --i) {
    uint8 v1;
    v1 = MinorExtSprite(i).spriteid();
    if (v1) {
      sprites.currently_processed_misc_sprite() = i;
      ProcessMinorExtendedSprites_028B94(i, v1);
    }
  }
}

void ProcessMinorExtendedSprites_Return(uint8 k) { // 028b77
  ;
}

void MinorExtSprite::Update(uint8 id) {
  switch (id) {
  case 0x00:
    ProcessMinorExtendedSprites_Return(index);
    break;
  case 0x01:
    MExtSpr01_BrickPiece(index);
    break;
  case 0x02:
  case 0x05:
    MExtSpr02_SmallStar(index);
    break;
  case 0x03:
    MExtSpr03_EggShell(index);
    break;
  case 0x04:
    MExtSpr04_PodobooFire(index);
    break;
  case 0x06:
  case 0x08:
  case 0x09:
    MExtSpr06_RipVanFishZ(index);
    break;
  case 0x07:
    MExtSpr07_WaterSplash(index);
    break;
  case 0x0A:
    MExtSpr0A_BooStream(index);
    break;
  case 0x0B:
    MExtSpr0B_UnusedYoshiSmoke(index);
    break;
  default:
    break;
  }
}

void ProcessMinorExtendedSprites_028B94(uint8 k, uint8 a) { // 028b94
  MinorExtSprite(k).Update(a);
}

void Spr035_Yoshi_SpawnUnusedYoshiSmoke(uint8 k) { // 028bb0
}

void Spr035_Yoshi_Sub(int32 k) { // 028bb9
  Spr035_Yoshi_028BC0(k, 0);
  Spr035_Yoshi_028BC0(k, 1);
}

void Spr035_Yoshi_028BC0(int32 k, uint8 r0) { // 028bc0
  uint8 j = 11;
  while (MinorExtSprite(j).spriteid()) {
    if ((--j & 0x80) != 0)
      return;
  }
  MinorExtSprite(j).spriteid() = 11;
  MinorExtSprite(j).timer() = 0;
  SetHiLo(&MinorExtSprite(j).ypos_hi(), &MinorExtSprite(j).ypos_lo(),
          GetSprYPos(k) + 28);
  MinorExtSprite(j).xspeed() = kSpr035_Yoshi_DATA_028C09[r0];
  SetHiLo(&MinorExtSprite(j).xpos_hi(), &MinorExtSprite(j).xpos_lo(),
          player.xpos() + PAIR16(kSpr035_Yoshi_DATA_028C0D[r0],
                                 kSpr035_Yoshi_DATA_028C0B[r0]));
}

void MExtSpr0B_UnusedYoshiSmoke(uint8 k) { // 028c0f
  if (MinorExtSprite(k).timer()) {
    if (MinorExtSprite(k).timer()-- != 1) {
      uint8 v5;
      v5 = kMinorExtendedSpriteOAMIndexes[k];
      uint8 v6;
      v6 = MinorExtSprite(k).xpos_lo();
      uint8 r0;
      r0 = v6 - mirror.current_layer1_xpos();
      if (MinorExtSprite(k).xpos_hi() ==
          (uint8)((v6 < (uint8)mirror.current_layer1_xpos()) +
                  HIBYTE(mirror.current_layer1_xpos()))) {
        uint8 v7;
        v7 = MinorExtSprite(k).ypos_lo();
        uint8 r1;
        r1 = v7 - mirror.current_layer1_ypos();
        if (MinorExtSprite(k).ypos_hi() ==
            (uint8)((v7 < (uint8)mirror.current_layer1_ypos()) +
                    HIBYTE(mirror.current_layer1_ypos()))) {
          OamEnt *oam;
          oam = get_OamEnt(oam_state.buf(), v5);
          oam->xpos = r0;
          oam->ypos = r1;
          oam->charnum =
              kMExtSpr0B_UnusedYoshiSmoke_Tiles[MinorExtSprite(k).timer() >> 2];
          oam->flags = sprites.tile_priority() | 8;
          sprites.oamtile_size_buffer()[v5 >> 2] = 0;
          return;
        }
      }
    }
  LABEL_14:
    MinorExtSprite(k).spriteid() = 0;
    return;
  }
  int8 v1;
  v1 = MinorExtSprite(k).xspeed();
  if (!v1)
    goto LABEL_14;
  uint8 v2;
  if (v1 >= 0)
    v2 = v1 - 8;
  else
    v2 = v1 + 8;
  MinorExtSprite(k).xspeed() = v2;
  UpdateMinorExtendedSpritePosition_X(k);
  if (((counters.global_frames() ^ k) & 3) == 0) {
    uint8 v3;
    v3 = 11;
    while (MinorExtSprite(v3).spriteid()) {
      if ((--v3 & 0x80) != 0)
        return;
    }
    MinorExtSprite(v3).spriteid() = 11;
    MinorExtSprite(v3).yspeed() = 11;
    MinorExtSprite(v3).xpos_lo() = MinorExtSprite(k).xpos_lo();
    MinorExtSprite(v3).xpos_hi() = MinorExtSprite(k).xpos_hi();
    MinorExtSprite(v3).ypos_lo() = MinorExtSprite(k).ypos_lo();
    MinorExtSprite(v3).ypos_hi() = MinorExtSprite(k).ypos_hi();
    MinorExtSprite(v3).timer() = 16;
  }
}

void MExtSpr0A_BooStream(uint8 k) { // 028cc4
  if (!game_flags.sprites_locked()) {
    CollInfo ci;
    SetHiLo(&ci.r10, &ci.r4,
            PAIR16(MinorExtSprite(k).xpos_hi(), MinorExtSprite(k).xpos_lo()) +
                4);
    SetHiLo(&ci.r11, &ci.r5,
            PAIR16(MinorExtSprite(k).ypos_hi(), MinorExtSprite(k).ypos_lo()) +
                4);
    ci.r6 = 8;
    ci.r7 = 8;
    Hitbox::GetMarioClipping(&ci);
    if (Hitbox::CheckContactLegacy(&ci))
      DamagePlayer_Hurt();
    if (MinorExtSprite(k).timer()-- == 1)
      goto LABEL_9;
  }
  uint8 v4;
  v4 = kMinorExtendedSpriteOAMIndexes[k];
  uint8 v5;
  v5 = MinorExtSprite(k).xpos_lo();
  uint8 r0;
  r0 = v5 - mirror.current_layer1_xpos();
  if (MinorExtSprite(k).xpos_hi() !=
      (uint8)((v5 < (uint8)mirror.current_layer1_xpos()) +
              HIBYTE(mirror.current_layer1_xpos())))
    return;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v4);
  oam->xpos = r0;
  if ((uint8)(MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) >=
      0xF0) {
  LABEL_9:
    MinorExtSprite(k).spriteid() = 0;
    return;
  }
  oam->ypos = MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos();
  oam->charnum = kMExtSpr0A_BooStream_Tiles[k];
  oam->flags = sprites.tile_priority() |
               (MinorExtSprite(k).xspeed() >> 1) & 0x40 ^ 0x40 | 0xF;
  sprites.oamtile_size_buffer()[v4 >> 2] = 2;
}

void MExtSpr07_WaterSplash(uint8 k) { // 028d4f
  OamEnt *oam;

  if (MinorExtSprite(k).xpos_hi() !=
      (uint8)(
          (MinorExtSprite(k).xpos_lo() < (uint8)mirror.current_layer1_xpos()) +
          HIBYTE(mirror.current_layer1_xpos())))
    goto LABEL_3;
  uint8 v1;
  v1 = MinorExtSprite(k).timer();
  if (v1 == 32)
    goto LABEL_3;
  uint8 r0;
  r0 = 0;
  if (v1 >= 0x10) {
    if (!(game_flags.sprites_locked() | v1 & 1))
      ++MinorExtSprite(k).ypos_lo();
    uint8 r2;
    r2 = (uint8)(MinorExtSprite(k).timer() - 16) >> 2;
    r0 = (counters.global_frames() & 1) ? -r2 : r2;
  }
  uint8 v3;
  v3 = kMinorExtendedSpriteOAMIndexes[k];
  if ((uint8)(r0 + MinorExtSprite(k).xpos_lo() -
              mirror.current_layer1_xpos()) >= 0xF0 ||
      (oam = get_OamEnt(oam_state.buf(), v3),
       oam->xpos =
           r0 + MinorExtSprite(k).xpos_lo() - mirror.current_layer1_xpos(),
       (uint8)(MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) >=
           0xE8)) {
  LABEL_3:
    MinorExtSprite(k).spriteid() = 0;
  } else {
    oam->ypos = MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos();
    uint8 v5;
    v5 = MinorExtSprite(k).timer() >> 1;
    oam->charnum = kMExtSpr07_WaterSplash_Tiles[(v5 >= 12) ? 12 : v5];
    oam->flags = sprites.tile_priority() | 2;
    sprites.oamtile_size_buffer()[v3 >> 2] = 2;
    if (!game_flags.sprites_locked())
      ++MinorExtSprite(k).timer();
  }
}

void MExtSpr06_RipVanFishZ(uint8 k) { // 028ddb
  OamEnt *oam;

  if (!game_flags.sprites_locked()) {
    if (MinorExtSprite(k).timer())
      --MinorExtSprite(k).timer();
    uint8 v1;
    v1 = MinorExtSprite(k).timer();
    ++MinorExtSprite(k).xspeed();
    if ((v1 & 0x10) == 0) {
      --MinorExtSprite(k).xspeed();
      --MinorExtSprite(k).xspeed();
    }
    uint8 v6;
    v6 = MinorExtSprite(k).xspeed();
    if (MinorExtSprite(k).spriteid() == 9)
      MinorExtSprite(k).xspeed() = -MinorExtSprite(k).xspeed();
    UpdateMinorExtendedSpritePosition_X(k);
    MinorExtSprite(k).xspeed() = v6;
    if ((MinorExtSprite(k).timer() & 3) == 0)
      --MinorExtSprite(k).ypos_lo();
  }
  uint8 v2;
  v2 = kMinorExtendedSpriteOAMIndexes[k];
  int8 v3;
  v3 = MinorExtSprite(k).xpos_lo() - mirror.current_layer1_xpos();
  if ((uint8)v3 < 8 || (uint8)v3 >= 0xFC ||
      (oam = get_OamEnt(oam_state.buf(), v2), oam->xpos = v3,
       (uint8)(MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) >=
           0xF0) ||
      (oam->ypos = MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos(),
       oam->flags = sprites.tile_priority() | 3,
       MinorExtSprite(k).timer() == 20)) {
    MinorExtSprite(k).spriteid() = 0;
  } else {
    uint8 v5;
    v5 = 127;
    if (MinorExtSprite(k).spriteid() < 8)
      v5 = kMExtSpr06_RipVanFishZ_Tiles[(MinorExtSprite(k).timer() >> 5) & 3];
    oam->charnum = v5;
    sprites.oamtile_size_buffer()[v2 >> 2] = 0;
  }
}

void MExtSpr03_EggShell(uint8 k) { // 028e7e
  OamEnt *oam;
  uint8 v1;
  if ((--MinorExtSprite(k).timer() & 0x3F) != 0 &&
      (UpdateMinorExtendedSpritePosition_X(k),
       UpdateMinorExtendedSpritePosition_Y(k), ++MinorExtSprite(k).yspeed(),
       ++MinorExtSprite(k).yspeed(), v1 = kMinorExtendedSpriteOAMIndexes[k],
       (uint8)(MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) <
           0xF0) &&
      (oam = get_OamEnt(oam_state.buf(), v1),
       oam->ypos = MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos(),
       (uint8)(MinorExtSprite(k).xpos_lo() - mirror.current_layer1_xpos()) <
           0xF8)) {
    oam->xpos = MinorExtSprite(k).xpos_lo() - mirror.current_layer1_xpos();
    oam->charnum = 111;
    oam->flags = sprites.tile_priority() | MinorExtSprite(k).timer() & 0xC0 | 3;
    sprites.oamtile_size_buffer()[v1 >> 2] = 0;
  } else {
    MExtSpr_Delete(k);
  }
}

void MExtSpr02_SmallStar(uint8 k) { // 028ed2
  OamEnt *oam;

  if (!MinorExtSprite(k).timer())
    goto LABEL_2;
  if (!game_flags.sprites_locked())
    --MinorExtSprite(k).timer();
  uint8 v1;
  v1 = kMinorExtendedSpriteOAMIndexes[k];
  if ((uint8)(MinorExtSprite(k).xpos_lo() - mirror.current_layer1_xpos()) <
          0xF0 &&
      (oam = get_OamEnt(oam_state.buf(), v1),
       oam->xpos = MinorExtSprite(k).xpos_lo() - mirror.current_layer1_xpos(),
       (uint8)(MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) <
           0xF0)) {
    oam->ypos = MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos();
    uint8 v4;
    v4 = MinorExtSprite(k).spriteid();
    uint8 v3;
    v3 = MinorExtSprite(k).timer() >> 3;
    if (v4 == 5)
      v3 += 3;
    oam->charnum = kMExtSpr02_SmallStar_Tiles[v3];
    oam->flags = sprites.tile_priority() | 6;
    sprites.oamtile_size_buffer()[v1 >> 2] = 0;
  } else {
  LABEL_2:
    MExtSpr_Delete(k);
  }
}

void MExtSpr04_PodobooFire(uint8 k) { // 028f2f
  if (MinorExtSprite(k).xpos_hi() !=
          (uint8)((MinorExtSprite(k).xpos_lo() <
                   (uint8)mirror.current_layer1_xpos()) +
                  HIBYTE(mirror.current_layer1_xpos())) ||
      !MinorExtSprite(k).timer()) {
    goto LABEL_7;
  }
  if (!game_flags.sprites_locked()) {
    --MinorExtSprite(k).timer();
    UpdateMinorExtendedSpritePosition_Y(k);
    ++MinorExtSprite(k).yspeed();
  }
  uint8 v1;
  v1 = kMinorExtendedSpriteOAMIndexes[k];
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v1);
  oam->xpos = MinorExtSprite(k).xpos_lo() - mirror.current_layer1_xpos();
  if (MinorExtSprite(k).ypos_lo() < 0xF0) {
    oam->ypos = MinorExtSprite(k).ypos_lo() - mirror.current_layer1_ypos();
    oam->charnum = kMExtSpr04_PodobooFire_Tiles[MinorExtSprite(k).timer() >> 3];
    oam->flags = sprites.tile_priority() | 5;
    sprites.oamtile_size_buffer()[v1 >> 2] = 0;
  } else {
  LABEL_7:
    MExtSpr_Delete(k);
  }
}

void MExtSpr_Delete(uint8 k) { // 028f87
  MinorExtSprite(k).spriteid() = 0;
}

void MExtSpr01_BrickPiece(uint8 k) { // 028f8b
  OamEnt *oam;

  if (!game_flags.sprites_locked()) {
    if ((counters.global_frames() & 3) != 0)
      AddHiLo(&MinorExtSprite(k).xpos_hi(), &MinorExtSprite(k).xpos_lo(),
              (int8)MinorExtSprite(k).xspeed());
    AddHiLo(&MinorExtSprite(k).ypos_hi(), &MinorExtSprite(k).ypos_lo(),
            (int8)MinorExtSprite(k).yspeed());
    if ((counters.global_frames() & 3) == 0)
      ++MinorExtSprite(k).yspeed();
  }
  uint16 t;
  t = PAIR16(MinorExtSprite(k).ypos_hi(), MinorExtSprite(k).ypos_lo()) -
      mirror.current_layer1_ypos();
  uint8 r0;
  r0 = t;
  if ((t >> 8)) {
    if ((int8)(t >> 8) < 0)
      return;
    goto LABEL_15;
  }
  uint8 v8;
  v8 = kMinorExtendedSpriteOAMIndexes[k];

  uint16 tx;
  tx = PAIR16(MinorExtSprite(k).xpos_hi(), MinorExtSprite(k).xpos_lo()) -
       mirror.current_layer1_xpos();
  uint8 r1;
  r1 = tx;
  if ((tx >> 8) ||
      (oam = get_OamEnt(oam_state.buf(), v8), oam->xpos = tx, r0 >= 0xF0)) {
  LABEL_15:
    MExtSpr_Delete(k);
    return;
  }
  oam->ypos = r0;
  uint8 v13;
  v13 = MinorExtSprite(k).timer();
  uint8 v11;
  v11 = (sprites.currently_processed_misc_sprite() +
         (counters.local_frames() >> 1)) &
        7;
  oam->charnum = kMExtSpr01_BrickPiece_Tiles[v11];
  uint8 v12;
  v12 = v13;
  if (v13)
    v12 = counters.global_frames() & 0xE;
  oam->flags = sprites.tile_priority() | kMExtSpr01_BrickPiece_Flip[v11] ^ v12;
  sprites.oamtile_size_buffer()[v8 >> 2] = 0;
}

void ProcessBounceAndSmokeSprites() { // 02902d
  if (level.multi_coin_block_timer() >= 2 && !game_flags.sprites_locked())
    --level.multi_coin_block_timer();
  for (int8 i = 3; i >= 0; --i) {
    sprites.currently_processed_misc_sprite() = i;
    ProcessBounceAndSmokeSprites_BounceSprites(i);
    CheckPlayerAttackToNormalSpriteCollision(i);
    ProcessBounceAndSmokeSprites_SmokeSprites(i);
  }
}

void ProcessBounceAndSmokeSprites_Return02904C(uint8 k) { // 02904c
  ;
}

void BounceSprite::Update(uint8 id) {
  switch (id) {
  case 0x00:
    ProcessBounceAndSmokeSprites_Return02904C(index);
    break;
  case 0x01:
  case 0x02:
  case 0x03:
  case 0x04:
  case 0x05:
  case 0x06:
    BounceSpr01_TurnBlock(index);
    break;
  case 0x07:
    BounceSpr07_SpinningTurnBlock(index);
    break;
  default:
    break;
  }
}

void ProcessBounceAndSmokeSprites_BounceSprites(uint8 k) { // 02904d
  uint8 v1;
  v1 = BounceSprite(k).spriteid();
  if (v1) {
    if (!game_flags.sprites_locked()) {
      if (BounceSprite(k).timer())
        --BounceSprite(k).timer();
    }
    BounceSprite(k).Update(v1);
  }
}

void BounceSpr07_SpinningTurnBlock(uint8 k) { // 029076
  if (!game_flags.sprites_locked()) {
    if (!BounceSprite(k).current_status()) {
      ++BounceSprite(k).current_status();
      SpawnMap16TileFromBounceSprite_InvisibleSolidBlock(k);
    }
    uint8 v1;
    v1 = BounceSprite(k).timer();
    if (v1) {
      if (v1 == 1) {
        uint16 t;
        t = (PAIR16(BounceSprite(k).ypos_hi(), BounceSprite(k).ypos_lo()) + 8) &
            ~0xf;
        BounceSprite(k).ypos_lo() = t;
        BounceSprite(k).ypos_hi() = t >> 8;
        SpawnMap16TileFromBounceSprite(k, 5);
      } else {
        UpdateBounceSpritePosition_Y(k);
        BounceSprite(k).yspeed() +=
            kBounceSpr07_SpinningTurnBlock_YAcceleration[BounceSprite(k)
                                                             .properties()];
        BounceSpriteDraw(k);
      }
    }
    if (extra_state.bounce_spr07_spinning_turn_block_despawn_timer_ref()[k]) {
      --extra_state.bounce_spr07_spinning_turn_block_despawn_timer_ref()[k];
    } else {
      SpawnMap16TileFromBounceSprite(k, BounceSprite(k).map16_tile_to_spawn());
      BounceSprite(k).spriteid() = 0;
    }
  }
}

void BounceSpr01_TurnBlock(uint8 k) { // 0290de
  BounceSpriteDraw(k);
  if (!game_flags.sprites_locked()) {
    if (!BounceSprite(k).current_status()) {
      ++BounceSprite(k).current_status();
      GetBounceSpriteLevelCollisionMap16ID(k);
      SpawnMap16TileFromBounceSprite_InvisibleSolidBlock(k);
      uint8 v1;
      v1 = BounceSprite(k).properties() & 3;
      if (kBounceSpr01_TurnBlock_DATA_0290D6[v1] != 0x80)
        player.yspeed() = kBounceSpr01_TurnBlock_DATA_0290D6[v1];
      if (kBounceSpr01_TurnBlock_DATA_0290DA[v1] != 0x80)
        player.xspeed() = kBounceSpr01_TurnBlock_DATA_0290DA[v1];
    }
    UpdateBounceSpritePosition_Y(k);
    UpdateBounceSpritePosition_X(k);
    uint8 v2;
    v2 = BounceSprite(k).properties() & 3;
    BounceSprite(k).yspeed() += kBounceSpr01_TurnBlock_YAcceleration[v2];
    BounceSprite(k).xspeed() += kBounceSpr01_TurnBlock_XAcceleration[v2];
    if ((BounceSprite(k).properties() & 3) == 3 && !player.current_state()) {
      uint8 v3;
      v3 = 32;
      if (player.riding_yoshi_flag())
        v3 = 48;
      uint8 r0;
      r0 = v3;
      uint8 v4;
      v4 = BounceSprite(k).ypos_lo();
      LOBYTE(player.ypos()) = v4 - r0;
      HIBYTE(player.ypos()) = BounceSprite(k).ypos_hi() - (v4 < r0);
      misc.player_on_solid_sprite() = 1;
      level.note_block_bounce_flag() = 1;
      player.yspeed() = 0;
    }
    if (!BounceSprite(k).timer()) {
      if ((BounceSprite(k).properties() & 3) == 3) {
        player.yspeed() = -96;
        bool v5;
        v5 = (uint8)player.ypos() >= 2;
        LOBYTE(player.ypos()) = player.ypos() - 2;
        HIBYTE(player.ypos()) -= !v5;
        AudioManager::PlaySfx3(8);
      }
      SpawnMap16TileFromBounceSprite_MultiCoinBlock(k);
      if (BounceSprite(k).spriteid() >= 6) {
        AudioManager::PlaySfx1(11);
        game_flags.on_off_switch() ^= 1;
      }
      BounceSprite(k).spriteid() = 0;
    }
  }
}

void SpawnMap16TileFromBounceSprite_MultiCoinBlock(uint8 k) { // 02919f
  uint8 v1;
  v1 = BounceSprite(k).map16_tile_to_spawn();
  if ((v1 == 10 || v1 == 11) && level.multi_coin_block_timer() == 1) {
    level.multi_coin_block_timer() = 0;
    v1 = 13;
  }
  SpawnMap16TileFromBounceSprite(k, v1);
}

void SpawnMap16TileFromBounceSprite_InvisibleSolidBlock(uint8 k) { // 0291b8
  SpawnMap16TileFromBounceSprite(k, 9);
}

void SpawnMap16TileFromBounceSprite(uint8 k, uint8 a) { // 0291ba
  level.map16_to_generate() = a;
  level.xpos() =
      (PAIR16(BounceSprite(k).xpos_hi(), BounceSprite(k).xpos_lo()) + 8) & ~0xf;
  level.ypos() =
      (PAIR16(BounceSprite(k).ypos_hi(), BounceSprite(k).ypos_lo()) + 8) & ~0xf;
  LOBYTE(misc.current_layer_being_processed()) =
      (BounceSprite(k).properties() & 0x80) != 0;
  GenerateTile();
}

void BounceSpriteDraw(uint8 k) { // 0291f8
  uint8 v1;
  v1 = 0;
  if ((BounceSprite(k).properties() & 0x80) != 0)
    v1 = 4;
  uint8 r2;
  r2 = *((uint8 *)&mirror.current_layer1_ypos() + v1);
  uint8 r3;
  r3 = *((uint8 *)&mirror.current_layer1_xpos() + v1);
  uint8 r4;
  r4 = *((uint8 *)&mirror.current_layer1_ypos() + v1 + 1);
  uint8 r5;
  r5 = *((uint8 *)&mirror.current_layer1_xpos() + v1 + 1);
  if (BounceSprite(k).ypos_hi() ==
          (uint8)((BounceSprite(k).ypos_lo() < r2) + r4) &&
      BounceSprite(k).xpos_hi() ==
          (uint8)((BounceSprite(k).xpos_lo() < r3) + r5)) {
    uint8 v2;
    v2 = kBounceSpriteGFXRt_OAMIndex[k];
    uint8 r1;
    r1 = BounceSprite(k).ypos_lo() - r2;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v2);
    oam->ypos = r1;
    uint8 r0;
    r0 = BounceSprite(k).xpos_lo() - r3;
    oam->xpos = r0;
    oam->flags = sprites.tile_priority() | BounceSprite(k).yxppccct();
    oam->charnum = kBounceSpriteGFXRt_Tiles[BounceSprite(k).spriteid() - 1];
    sprites.oamtile_size_buffer()[v2 >> 2] = 2;
  }
}

void GetBounceSpriteLevelCollisionMap16ID(uint8 k) { // 029265
  int8 v1;
  v1 = 1;
  uint8 r15;
  r15 = BounceSprite(k).properties();
  uint16 r5w;
  if ((r15 & 0x80) != 0)
    v1 = 2;
  if ((misc.level_layout_flags() & (uint8)v1) != 0) {
    uint16 t;
    t = PAIR16(BounceSprite(k).ypos_hi(), BounceSprite(k).ypos_lo()) - 3;
    uint8 r0;
    r0 = t & ~0xf;
    uint8 v2;
    v2 = (t >> 8);
    if (v2 >= misc.screens_in_lvl())
      return;
    uint8 r3;
    r3 = v2;
    //    r8 = v2 & 0x10;
    uint8 r1;
    r1 = BounceSprite(k).xpos_lo();
    if (BounceSprite(k).xpos_hi() >= 2)
      return;
    uint8 r2;
    r2 = BounceSprite(k).xpos_hi();
    r0 |= r1 >> 4;
    uint16 v34;
    v34 = GetLevelLayoutPtr_Vertical(r3 + (r15 ? 14 : 0));
    r5w = PAIR16(r2, r0) + v34;
  } else {
    uint16 t;
    t = PAIR16(BounceSprite(k).ypos_hi(), BounceSprite(k).ypos_lo()) - 3;
    uint8 r0;
    r0 = t & ~0xf;
    uint8 t2 = t >> 8;
    if (t2 >= 2)
      return;
    uint8 r2;
    r2 = t2;
    uint8 r1;
    r1 = BounceSprite(k).xpos_lo();
    uint8 v5;
    v5 = BounceSprite(k).xpos_hi();
    if (v5 >= misc.screens_in_lvl())
      return;
    uint8 r3;
    r3 = BounceSprite(k).xpos_hi();
    r0 |= r1 >> 4;
    uint16 v78;
    v78 = GetLevelLayoutPtr_Horizontal(v5 + (r15 ? 16 : 0));
    r5w = PAIR16(r2, r0) + v78;
  }
  uint8 v9;
  v9 = sprites.currently_processed_misc_sprite();
  level.currently_processed_map16_tile_lo() = g_ram[r5w];
  if (!g_ram[r5w + 0x10000] &&
      level.currently_processed_map16_tile_lo() == 43) {
    uint8 v11;
    v11 = BounceSprite(v9).ypos_lo();
    BounceSprite(v9).ypos_lo() =
        (v11 - ((level.currently_processed_map16_tile_lo() < 0x2B) + 3)) & 0xF0;
    uint8 v10;
    v10 = BounceSprite(v9).ypos_hi();
    BounceSprite(v9).ypos_hi() = v10 - 1;
    SpawnMap16TileFromBounceSprite_InvisibleSolidBlock(v9);
    GetBounceSpriteLevelCollisionMap16ID_029356(v9);
    BounceSprite(v9).ypos_hi() = v10;
    BounceSprite(v9).ypos_lo() = v11;
  }
}

void GetBounceSpriteLevelCollisionMap16ID_029356(uint8 k) { // 029356
  uint8 v1;
  v1 = 3;
  while (BlockCoinSprite(v1).slotid()) {
    if ((--v1 & 0x80) != 0) {
      ++v1;
      break;
    }
  }
  BlockCoinSprite(v1).slotid() = 1;
  GiveCoins_OneCoin();
  BlockCoinSprite(v1).xpos_lo() = BounceSprite(k).xpos_lo();
  BlockCoinSprite(v1).xpos_hi() = BounceSprite(k).xpos_hi();
  BlockCoinSprite(v1).ypos_lo() = BounceSprite(k).ypos_lo();
  BlockCoinSprite(v1).ypos_hi() = BounceSprite(k).ypos_hi();
  BlockCoinSprite(v1).layer_index() =
      (4 * BounceSprite(k).properties() +
       __CFSHL__(BounceSprite(k).properties(), 1)) &
      1;
  BlockCoinSprite(v1).yspeed() = -48;
}

void CheckPlayerAttackToNormalSpriteCollision(uint8 k) { // 029398
  if (BounceSprite(k).type()) {
    if (BounceSprite(k).interact_timer()-- == 1) {
      BounceSprite(k).type() = 0;
    } else if (BounceSprite(k).interact_timer() < 3) {
      CheckPlayerAttackToNormalSpriteColl_CapeSwingEntry(0);
    }
  }
}

void CheckPlayerAttackToNormalSpriteColl_CapeSwingEntry(uint8 r14) { // 0293ae
  uint8 j = sprites.currently_processed_misc_sprite();

  for (int32 i = SpritePool::LastIndex(); i >= 0; --i) {
    sprites.current_slotid() = i;
    if (Sprite(i).current_status() != 11 && Sprite(i).current_status() >= 8 &&
        !(sprites.decrementing_table1fe2()[i] |
          Sprite(i).decrementing_table154c() | Sprite(i).table15d0() |
          Sprite(i).property_bits166e() & 0x20)) {
      uint8 v2;
      v2 = Sprite(i).table1632();
      if (player.climbing_flag())
        v2 ^= 1;
      if (player.current_layer_priority() == v2) {
        CollInfo ci;
        Hitbox::GetSpriteClippingA(i, &ci);
        if (r14)
          CheckPlayerAttackToNormalSpriteColl_GetCapeSwingOrNetPunchClipping(
              &ci);
        else
          CheckPlayerAttackToNormalSpriteColl_GetBounceSpriteClipping(j, &ci);
        if (Hitbox::CheckContactLegacy(&ci))
          CheckPlayerAttackToNormalSpriteColl_029404(i, r14);
      }
    }
  }
}

void CheckPlayerAttackToNormalSpriteColl_029404(int32 k, uint8 r14) { // 029404
  Sprite(k).decrementing_table154c() = 8;
  if (Sprite(k).spriteid() == 0x81) {
    if (Sprite(k).table00c2()) {
      Sprite(k).table00c2() = 0;
      Sprite(k).yspeed() = -64;
      Sprite(k).decrementing_table1540() = 16;
      Sprite(k).table157c() = 0;
      Sprite(k).decrementing_table1558() = 32;
    }
    return;
  }
  if (Sprite(k).spriteid() == 45)
    goto LABEL_11;
  if ((Sprite(k).property_bits167a() & 2) == 0) {
    if (Sprite(k).current_status() == 8 ||
        Sprite(k).spriteid() != 13 && Sprite(k).table00c2())
      Sprite(k).decrementing_table1540() = -1;
  LABEL_11:
    Sprite(k).decrementing_table1558() = 0;
    if (r14 != 53)
      SpawnContactEffectFromSide(k);
    GivePoints(k, 0);
    Sprite(k).current_status() = 2;
    if (Sprite(k).spriteid() == 30)
      Sprite(9).decrementing_table1540() = 31;
    if ((Sprite(k).property_bits1662() & 0x80) == 0 &&
        (Sprite(k).property_bits1656() & 0x10) != 0 &&
        (Sprite(k).property_bits1656() & 0x20) == 0) {
      Sprite(k).current_status() = 9;
      Sprite(k).table15f6() *= 2;
      Sprite(k).table15f6() = (Sprite(k).table15f6() >> 1) + 0x80;
      if ((Sprite(k).property_bits1686() & 0x40) != 0) {
        Sprite(k).spriteid() = kGenericSpriteToSpawnTable[Sprite(k).spriteid()];
        InitializeNormalSpriteRAMTables_YXPPCCCTAndPropertyTables(k);
      }
    }
  }
  uint8 v1;
  v1 = -64;
  if (r14) {
    v1 = -80;
    if (r14 == 2)
      v1 = -64;
  }
  Sprite(k).yspeed() = v1;
  uint8 v2;
  v2 = CheckPlayerPositionRelativeToSprite_Bank23_X(k);
  Sprite(k).xspeed() = kCheckPlayerAttackToNormalSpriteColl_DATA_029392[v2];
  Sprite(k).table157c() = v2 ^ 1;
}

void RunPlayerBlockCode_TriggerCapeDiveGroundPound() { // 0294c1
  timers.shake_layer1() = 48;
  extra_state.unusedram_7e14a9_ref() = 0;
  for (int i = SpritePool::LastIndex(); i >= 0; --i) {
    if (Sprite(i).current_status() >= 8 && (Sprite(i).table1588() & 4) != 0 &&
        !(Sprite(i).decrementing_table154c() | Sprite(i).table15d0() |
          Sprite(i).property_bits166e() & 0x20)) {
      CheckPlayerAttackToNormalSpriteColl_029404(i, 53);
    }
  }
}

void HandleCapeInteraction() { // 0294f5
  if (game_flags.cape_to_sprite_interaction()) {
    // r14 = extra_state.flag_cape_to_sprite_interaction_ref();
    if (counters.global_frames() & 1) {
      CheckPlayerAttackToNormalSpriteColl_CapeSwingEntry(
          game_flags.cape_to_sprite_interaction());
      HandleCapeToExtendedSpriteCollision();
    }
    HandleCapeLevelCollision();
  }
}

void HandleCapeLevelCollision() { // 02950b
  HandleCapeLevelColl_029540(0);
  if ((misc.level_layout_flags() & 0x80) != 0) {
    player.cape_hitbox_x() += misc.second_level_layer_xpos();
    player.cape_hitbox_y() += misc.second_level_layer_ypos();
    HandleCapeLevelColl_029540(1);
  }
}

void HandleCapeLevelColl_029540(uint8 r15) { // 029540
  uint16 r5;
  uint8 r0, r1, r2, r3;
  uint8 v0;
  v0 = counters.global_frames() & 1;
  if ((misc.level_layout_flags() & (uint8)(r15 + 1)) != 0) {
    uint16 posy;
    posy = player.cape_hitbox_y() + kHandleCapeLevelColl_DATA_02953C[v0];

    LOBYTE(level.ypos()) = r0 = posy & 0xF0;
    if ((posy >> 8) < misc.screens_in_lvl()) {
      HIBYTE(level.ypos()) = r3 = (posy >> 8);
      uint16 posx;
      posx = player.cape_hitbox_x() + kHandleCapeLevelColl_DATA_02953E[v0];
      LOBYTE(level.xpos()) = r1 = posx;
      if ((uint8)(posx >> 8) < 2) {
        HIBYTE(level.xpos()) = r2 = (posx >> 8);
        r0 |= r1 >> 4;
        uint16 pp;
        pp = GetLevelLayoutPtr_Vertical(r3 + (r15 ? 14 : 0));
        r5 = pp + PAIR16(r2, r0);
      LABEL_17:
        level.currently_processed_map16_tile_lo() = g_ram[r5];
        uint8 v8;
        v8 = g_ram[r5 + 0x10000];
        if (LmHook_ModifyMap16IDForSpecialBlocks(v8)) {
          LOBYTE(misc.current_layer_being_processed()) = r15;
          CheckIfBlockWasHit(level.currently_processed_map16_tile_lo(), 0);
        }
      }
    }
  } else {
    uint16 posy;
    posy = player.cape_hitbox_y() + kHandleCapeLevelColl_DATA_02953C[v0];
    LOBYTE(level.ypos()) = r0 = posy & ~0xF;
    if ((posy >> 8) < 2) {
      HIBYTE(level.ypos()) = r2 = (posy >> 8);
      uint16 posx;
      posx = player.cape_hitbox_x() + kHandleCapeLevelColl_DATA_02953E[v0];
      LOBYTE(level.xpos()) = r1 = posx;
      if ((uint8)(posx >> 8) < misc.screens_in_lvl()) {
        HIBYTE(level.xpos()) = r3 = posx >> 8;
        r0 |= r1 >> 4;
        uint16 pp;
        pp = GetLevelLayoutPtr_Horizontal(r3 + (r15 ? 16 : 0));
        r5 = pp + PAIR16(r2, r0);
        goto LABEL_17;
      }
    }
  }
}

void HandleCapeToExtendedSpriteCollision() { // 029631
  for (uint8 i = 7; (i & 0x80) == 0; --i) {
    sprites.current_slotid() = i;
    if (ExtSprite(i).spriteid() >= 2) {
      CollInfo ci;
      GetExtendedSpriteClipping(i, &ci);
      CheckPlayerAttackToNormalSpriteColl_GetCapeSwingOrNetPunchClipping(&ci);
      if (Hitbox::CheckContactLegacy(&ci)) {
        if (ExtSprite(i).spriteid() != 18)
          CheckMarioToExtendedSpriteColl_02A4DE(i);
      }
    }
  }
}

void CheckPlayerAttackToNormalSpriteColl_GetBounceSpriteClipping(
    uint8 j, CollInfo *ci) { // 029663
  uint8 v1;
  v1 = BounceSprite(j).type();
  SetHiLo(
      &ci->r8, &ci->r0,
      PAIR16(kCheckPlayerAttackToNormalSpriteColl_DATA_029658[v1 - 1],
             kCheckPlayerAttackToNormalSpriteColl_DATA_029657[v1 - 1]) +
          PAIR16(BounceSprite(j).hitbox_x_hi(), BounceSprite(j).hitbox_x_lo()));
  ci->r2 = kCheckPlayerAttackToNormalSpriteColl_DATA_02965A[v1 - 1];
  SetHiLo(
      &ci->r9, &ci->r1,
      PAIR16(kCheckPlayerAttackToNormalSpriteColl_DATA_02965E[v1 - 1],
             kCheckPlayerAttackToNormalSpriteColl_DATA_02965C[v1 - 1]) +
          PAIR16(BounceSprite(j).hitbox_y_hi(), BounceSprite(j).hitbox_y_lo()));
  ci->r3 = kCheckPlayerAttackToNormalSpriteColl_DATA_029660[v1 - 1];
}

void CheckPlayerAttackToNormalSpriteColl_GetCapeSwingOrNetPunchClipping(
    CollInfo *ci) { // 029696
  SetHiLo(&ci->r8, &ci->r0, player.cape_hitbox_x() - 2);
  ci->r2 = 20;
  SetHiLo(&ci->r9, &ci->r1, player.cape_hitbox_y());
  ci->r3 = 16;
}

void SmokeSprite::Update(uint8 id) {
  switch (id & 0x7F) {
  case 0x00:
    ProcessBounceAndSmokeSprites_Return0296D7(index);
    break;
  case 0x01:
    SmokeSpr01_PuffOfSmoke(index);
    break;
  case 0x02:
    SmokeSpr02_ContactEffect(index);
    break;
  case 0x03:
    SmokeSpr03_TurnAroundSmoke(index);
    break;
  case 0x04:
    ProcessBounceAndSmokeSprites_Return0296D7(index);
    break;
  case 0x05:
    SmokeSpr05_Glitter(index);
    break;
  default:
    break;
  }
}

void ProcessBounceAndSmokeSprites_SmokeSprites(uint8 k) { // 0296c0
  uint8 v1;
  v1 = SmokeSprite(k).spriteid();
  if (v1)
    SmokeSprite(k).Update(v1);
}

void ProcessBounceAndSmokeSprites_Return0296D7(uint8 k) { // 0296d7
  ;
}

void EraseSmokeSprite(uint8 k) { // 0296df
  SmokeSprite(k).spriteid() = 0;
}

void SmokeSpr01_PuffOfSmoke(uint8 k) { // 0296e3
  OamEnt *v2;
  OamEnt *oam;

  if (!SmokeSprite(k).timer())
    goto LABEL_10;
  if ((SmokeSprite(k).spriteid() & 0x80) != 0 || !game_flags.sprites_locked())
    --SmokeSprite(k).timer();
  if (Sprite(7).spriteid() == 0xA9 || (misc.nmito_use_flag() & 0x40) == 0) {
    uint8 v3;
    v3 = kSmokeSpriteOAMIndexes_One[k];
    if ((uint8)(SmokeSprite(k).xpos_lo() - mirror.current_layer1_xpos()) >=
            0xF4 ||
        (oam = get_OamEnt(oam_state.buf(), v3),
         oam->xpos = SmokeSprite(k).xpos_lo() - mirror.current_layer1_xpos(),
         (uint8)(SmokeSprite(k).ypos_lo() - mirror.current_layer1_ypos()) >=
             0xE0)) {
      EraseSmokeSprite(k);
    } else {
      oam->ypos = SmokeSprite(k).ypos_lo() - mirror.current_layer1_ypos();
      oam->flags = sprites.tile_priority();
      get_OamEnt(oam_state.buf(), v3)->charnum =
          kSmokeSpr01_PuffOfSmoke_Tiles[SmokeSprite(k).timer() >> 2];
      sprites.oamtile_size_buffer()[v3 >> 2] = 2;
    }
  } else {
    uint8 v1;
    v1 = kSmokeSpriteOAMIndexes_Two[k];
    if ((uint8)(SmokeSprite(k).xpos_lo() - mirror.current_layer1_xpos()) >=
            0xF4 ||
        (v2 = get_OamEnt(oam_state.buf(), v1),
         v2[64].xpos = SmokeSprite(k).xpos_lo() - mirror.current_layer1_xpos(),
         (uint8)(SmokeSprite(k).ypos_lo() - mirror.current_layer1_ypos()) >=
             0xE0)) {
    LABEL_10:
      EraseSmokeSprite(k);
      return;
    }
    v2[64].ypos = SmokeSprite(k).ypos_lo() - mirror.current_layer1_ypos();
    v2[64].flags = sprites.tile_priority();
    get_OamEnt(oam_state.buf(), v1)[64].charnum =
        kSmokeSpr01_PuffOfSmoke_Tiles[SmokeSprite(k).timer() >> 2];
    sprites.oamtile_size_buffer()[(v1 >> 2) + 64] = 2;
  }
}

void SmokeSpr02_ContactEffect(uint8 k) { // 029797
  if (!SmokeSprite(k).timer())
    goto LABEL_2;
  if (!game_flags.sprites_locked())
    --SmokeSprite(k).timer();
  if ((misc.nmito_use_flag() & 0x40) != 0 && misc.nmito_use_flag() != 0xC1) {
    int8 v6;
    v6 = SmokeSprite(k).xpos_lo() - mirror.current_layer1_xpos();
    if ((uint8)v6 < 0xF0) {
      OamEnt *oam;
      oam = get_OamEnt(oam_state.buf(), 0x90);
      oam[64].xpos = v6;
      oam[66].xpos = v6;
      int8 v8;
      v8 = v6 + 8;
      oam[65].xpos = v8;
      oam[67].xpos = v8;
      int8 v9;
      v9 = SmokeSprite(k).ypos_lo() - mirror.current_layer1_ypos();
      oam[64].ypos = v9;
      oam[65].ypos = v9;
      v9 += 8;
      oam[66].ypos = v9;
      oam[67].ypos = v9;
      int8 v10;
      v10 = sprites.tile_priority() | (32 * SmokeSprite(k).timer()) & 0x40;
      oam[64].flags = v10;
      oam[65].flags = v10;
      v10 ^= 0xC0;
      oam[66].flags = v10;
      oam[67].flags = v10;
      if ((SmokeSprite(k).timer() & 2) != 0) {
        oam[64].charnum = 125;
        oam[67].charnum = 125;
        oam[65].charnum = 124;
        oam[66].charnum = 124;
      } else {
        oam[64].charnum = 124;
        oam[67].charnum = 124;
        oam[65].charnum = 125;
        oam[66].charnum = 125;
      }
      sprites.oamtile_size_buffer()[100] = 0;
      sprites.oamtile_size_buffer()[101] = 0;
      sprites.oamtile_size_buffer()[102] = 0;
      sprites.oamtile_size_buffer()[103] = 0;
    } else {
      EraseSmokeSprite(k);
    }
  } else {
    int8 v1;
    v1 = SmokeSprite(k).xpos_lo() - mirror.current_layer1_xpos();
    if ((uint8)v1 >= 0xF0) {
    LABEL_2:
      EraseSmokeSprite(k);
      return;
    }
    OamEnt *v2 = get_OamEnt(oam_state.buf(), 0xF0);
    v2->xpos = v1;
    v2[2].xpos = v1;
    int8 v3;
    v3 = v1 + 8;
    v2[1].xpos = v3;
    v2[3].xpos = v3;
    int8 v4;
    v4 = SmokeSprite(k).ypos_lo() - mirror.current_layer1_ypos();
    v2->ypos = v4;
    v2[1].ypos = v4;
    v4 += 8;
    v2[2].ypos = v4;
    v2[3].ypos = v4;
    int8 v5;
    v5 = sprites.tile_priority() | (32 * SmokeSprite(k).timer()) & 0x40;
    v2->flags = v5;
    v2[1].flags = v5;
    v5 ^= 0xC0;
    v2[2].flags = v5;
    v2[3].flags = v5;
    if ((SmokeSprite(k).timer() & 2) != 0) {
      v2->charnum = 125;
      v2[3].charnum = 125;
      v2[1].charnum = 124;
      v2[2].charnum = 124;
    } else {
      v2->charnum = 124;
      v2[3].charnum = 124;
      v2[1].charnum = 125;
      v2[2].charnum = 125;
    }
    sprites.oamtile_size_buffer()[60] = 0;
    sprites.oamtile_size_buffer()[61] = 0;
    sprites.oamtile_size_buffer()[62] = 0;
    sprites.oamtile_size_buffer()[63] = 0;
  }
}

void SmokeSpr05_Glitter(uint8 k) { // 0298ca
  uint8 v1;
  v1 = SmokeSprite(k).timer();
  if (v1) {
    if (!game_flags.sprites_locked()) {
      --SmokeSprite(k).timer();
      if ((v1 & 3) == 0) {
        uint8 v2;
        v2 = 11;
        while (MinorExtSprite(v2).spriteid()) {
          if ((--v2 & 0x80) != 0) {
            if ((--sprites.mextspr_slot_to_overwrite() & 0x80) != 0)
              sprites.mextspr_slot_to_overwrite() = 11;
            v2 = sprites.mextspr_slot_to_overwrite();
            break;
          }
        }
        MinorExtSprite(v2).spriteid() = 2;
        uint8 r1;
        r1 = SmokeSprite(k).ypos_lo();
        uint8 r0;
        r0 = SmokeSprite(k).xpos_lo();
        uint8 v3;
        v3 = (SmokeSprite(k).timer() >> 2) & 3;
        MinorExtSprite(v2).xpos_lo() = r0 + kSmokeSpr05_Glitter_DATA_0298C2[v3];
        MinorExtSprite(v2).ypos_lo() = r1 + kSmokeSpr05_Glitter_DATA_0298C6[v3];
        MinorExtSprite(v2).timer() = 23;
      }
    }
  } else {
    EraseSmokeSprite(k);
  }
}

void SmokeSpr03_TurnAroundSmoke(uint8 k) { // 029927
  uint8 v1;
  v1 = SmokeSprite(k).timer();
  if (v1) {
    if (!game_flags.sprites_locked()) {
      --SmokeSprite(k).timer();
      if ((v1 & 7) == 0)
        --SmokeSprite(k).ypos_lo();
    }
    uint8 v2;
    if (Sprite(7).spriteid() == 0xA9 ||
        game_flags.reznor_room_oamindex_timer() ||
        (misc.nmito_use_flag() & 0x80) == 0) {
      v2 = kSmokeSpriteOAMIndexes_One[k];
    } else {
      if (misc.nmito_use_flag() != 0xC1 &&
          (misc.nmito_use_flag() & 0x40) != 0) {
        uint8 v4;
        v4 = kSmokeSpriteOAMIndexes_Two[k];
        OamEnt *oam;
        oam = get_OamEnt(oam_state.buf(), v4);
        oam[64].xpos = SmokeSprite(k).xpos_lo() - mirror.current_layer1_xpos();
        oam[64].ypos = SmokeSprite(k).ypos_lo() - mirror.current_layer1_ypos();
        oam[64].flags = sprites.tile_priority();
        oam[64].charnum =
            kSmokeSpr03_TurnAroundSmoke_Tiles[SmokeSprite(k).timer() >> 2];
        sprites.oamtile_size_buffer()[(v4 >> 2) + 64] = 0;
        return;
      }
      v2 = kSmokeSpriteOAMIndexes_Two[k];
    }
    OamEnt *v3 = get_OamEnt(oam_state.buf(), v2);
    v3->xpos = SmokeSprite(k).xpos_lo() - mirror.current_layer1_xpos();
    v3->ypos = SmokeSprite(k).ypos_lo() - mirror.current_layer1_ypos();
    v3->flags = sprites.tile_priority();
    v3->charnum =
        kSmokeSpr03_TurnAroundSmoke_Tiles[SmokeSprite(k).timer() >> 2];
    sprites.oamtile_size_buffer()[v2 >> 2] = 0;
    return;
  }
  if ((misc.nmito_use_flag() & 0x40) != 0 &&
      !game_flags.reznor_room_oamindex_timer())
    get_OamEnt(oam_state.buf(), kSmokeSpriteOAMIndexes_Two[k])[64].ypos = -16;
  EraseSmokeSprite(k);
}

void ProcessSpinningCoinSprites() { // 0299d2
  for (uint8 i = 3; (i & 0x80) == 0; --i) {
    sprites.current_slotid() = i;
    if (BlockCoinSprite(i).slotid())
      ProcessSpinningCoinSprites_Sub(i);
  }
}

void ProcessSpinningCoinSprites_Sub(uint8 k) { // 0299f1
  if (!game_flags.sprites_locked()) {
    ProcessSpinningCoinSprites_UpdateSpinningCoinSpriteYPosition(k);
    uint8 v1;
    v1 = BlockCoinSprite(k).yspeed() + 3;
    BlockCoinSprite(k).yspeed() = v1;
    if (!sign8(v1 - 32)) {
      uint8 v10;
      v10 = CheckAvailableScoreSpriteSlot();
      ScoreSprite(v10).spriteid() = 1;
      ScoreSprite(v10).ypos_lo() = BlockCoinSprite(k).ypos_lo();
      ScoreSprite(v10).ypos_hi() = BlockCoinSprite(k).ypos_hi();
      ScoreSprite(v10).xpos_lo() = BlockCoinSprite(k).xpos_lo();
      ScoreSprite(v10).xpos_hi() = BlockCoinSprite(k).xpos_hi();
      ScoreSprite(v10).yspeed() = 48;
      ScoreSprite(v10).layer_index() = BlockCoinSprite(k).layer_index();
      ProcessSpinningCoinSprites_029ADA(k);
      goto LABEL_9;
    }
  }
  uint8 v2;
  v2 = 4 * BlockCoinSprite(k).layer_index();
  uint8 r2;
  r2 = *((uint8 *)&mirror.current_layer1_ypos() + v2);
  uint8 r3;
  r3 = *((uint8 *)&mirror.current_layer1_xpos() + v2);
  uint8 r4;
  r4 = *((uint8 *)&mirror.current_layer1_ypos() + v2 + 1);
  if (BlockCoinSprite(k).ypos_hi() !=
      (uint8)((BlockCoinSprite(k).ypos_lo() < r2) + r4))
    return;
  if ((uint8)(BlockCoinSprite(k).xpos_lo() - r3) >= 0xF8) {
  LABEL_9:
    BlockCoinSprite(k).slotid() = 0;
    return;
  }
  uint8 r0;
  r0 = BlockCoinSprite(k).xpos_lo() - r3;
  uint8 r1;
  r1 = BlockCoinSprite(k).ypos_lo() - r2;
  uint8 v3;
  v3 = kProcessSpinningCoinSprites_DATA_0299E9[k];
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v3);
  oam->xpos = r0;
  oam->ypos = r1;
  oam->charnum = -24;
  oam->flags = sprites.tile_priority() | 4;
  sprites.oamtile_size_buffer()[v3 >> 2] = 2;
  if ((((uint8)(counters.local_frames() + k) >> 2) & 3) != 0) {
    uint8 v5;
    v5 = v3;
    uint8 v6;
    v6 = ((uint8)(counters.local_frames() + k) >> 2) & 3;
    int8 v7;
    v7 = r0 + 4;
    OamEnt *v8 = get_OamEnt(oam_state.buf(), v3);
    v8->xpos = r0 + 4;
    v8[1].xpos = v7;
    v8[1].ypos = r1 + 8;
    uint8 v9;
    v9 = kProcessSpinningCoinSprites_RollingCoinTiles[v6 - 1];
    v8->charnum = v9;
    v8[1].charnum = v9;
    v8[1].flags = v8->flags | 0x80;
    v5 >>= 2;
    sprites.oamtile_size_buffer()[v5] = 0;
    sprites.oamtile_size_buffer()[v5 + 1] = 0;
  }
}

void ProcessSpinningCoinSprites_029ADA(uint8 k) { // 029ada
  uint8 v1;
  v1 = 3;
  while (SmokeSprite(v1).spriteid()) {
    if ((--v1 & 0x80) != 0)
      return;
  }
  SmokeSprite(v1).spriteid() = 5;
  uint8 t;
  t = BlockCoinSprite(k).layer_index();
  uint8 v2;
  v2 = BlockCoinSprite(k).xpos_lo();
  if (t & 1)
    v2 -= misc.second_level_layer_xpos() + 1;
  SmokeSprite(v1).xpos_lo() = v2;
  uint8 v3;
  v3 = BlockCoinSprite(k).ypos_lo();
  if (t & 1)
    v3 -= misc.second_level_layer_ypos() + 1;
  SmokeSprite(v1).ypos_lo() = v3;
  SmokeSprite(v1).timer() = 16;
}

void ProcessExtendedSprites() { // 029b0a
  for (int8 i = 9; i >= 0; --i) {
    sprites.current_slotid() = i;
    ProcessExtendedSprites_029B16(i);
  }
}

void ProcessExtendedSprites_Return029B15(uint8 k) { // 029b15
  ;
}

void ExtSprite::Update(uint8 id) {
  switch (id) {
  case 0x00:
    ProcessExtendedSprites_Return029B15(index);
    break;
  case 0x01:
    ExtSpr01_SmokePuff(index);
    break;
  case 0x02:
    ExtSpr02_ReznorFireball(index);
    break;
  case 0x03:
    ExtSpr03_FlameRemnant(index);
    break;
  case 0x04:
  case 0x0B:
    ExtSpr04_Hammer(index);
    break;
  case 0x05:
    ExtSpr05_MarioFireball(index);
    break;
  case 0x06:
  case 0x0D:
    ExtSpr0D_Baseball(index);
    break;
  case 0x07:
    ExtSpr07_LavaSplash(index);
    break;
  case 0x08:
    ExtSpr08_LauncherArm(index);
    break;
  case 0x09:
    ExtSpr09_Unused(index);
    break;
  case 0x0A:
  case 0x0E:
    ExtSpr0A_CloudCoin(index);
    break;
  case 0x0C:
    ExtSpr0C_VolcanoLotusFire(index);
    break;
  case 0x0F:
    ExtSpr0F_SmokeTrail(index);
    break;
  case 0x10:
    ExtSpr10_SpinJumpStars(index);
    break;
  case 0x11:
    ExtSpr11_YoshiFireball(index);
    break;
  case 0x12:
    ExtSpr12_BreathBubble(index);
    break;
  default:
    break;
  }
}

void ProcessExtendedSprites_029B16(uint8 k) { // 029b16
  uint8 v1;
  v1 = ExtSprite(k).spriteid();
  if (v1) {
    if (!game_flags.sprites_locked()) {
      if (ExtSprite(k).decrementing_table176f())
        --ExtSprite(k).decrementing_table176f();
    }
    ExtSprite(k).Update(v1);
  }
}

void ExtSpr0C_VolcanoLotusFire(uint8 k) { // 029b51
  uint8 v1;
  v1 = kExtendedSpriteOAMIndexes[k];
  uint8 v2;
  v2 = ExtSprite(k).xpos_lo();
  uint8 r0;
  r0 = v2 - mirror.current_layer1_xpos();
  if (ExtSprite(k).xpos_hi() !=
      (uint8)((v2 < (uint8)mirror.current_layer1_xpos()) +
              HIBYTE(mirror.current_layer1_xpos())))
    goto LABEL_18;
  uint8 v3;
  v3 = ExtSprite(k).ypos_lo();
  uint8 r1;
  r1 = v3 - mirror.current_layer1_ypos();
  int8 v4;
  v4 = ExtSprite(k).ypos_hi() - ((v3 < (uint8)mirror.current_layer1_ypos()) +
                                 HIBYTE(mirror.current_layer1_ypos()));
  if (v4) {
    if (v4 >= 0) {
    LABEL_18:
      ExtSprite(k).spriteid() = 0;
      return;
    }
  } else {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v1);
    oam->xpos = r0;
    if (r1 < 0xF0) {
      oam->ypos = r1;
      oam->flags = sprites.tile_priority() | 9;
      int8 v6;
      v6 = -90;
      if (((sprites.current_slotid() ^ (counters.local_frames() >> 1)) & 2) !=
          0)
        v6 = -74;
      oam->charnum = v6;
      sprites.oamtile_size_buffer()[v1 >> 2] = 0;
    }
  }
  if (!game_flags.sprites_locked()) {
    CheckMarioToExtendedSpriteCollision(k);
    UpdateExtendedSpritePosition_X(k);
    UpdateExtendedSpritePosition_Y(k);
    if ((counters.global_frames() & 3) == 0 &&
        sign8(ExtSprite(k).yspeed() - 24))
      ++ExtSprite(k).yspeed();
    if ((ExtSprite(k).yspeed() & 0x80) == 0) {
      uint8 v7;
      v7 = 8;
      if (((counters.global_frames() + __CFSHL__(4 * k, 1) + 8 * k) & 8) == 0)
        v7 = -8;
      ExtSprite(k).xspeed() = v7;
    }
  }
}

void SpawnYoshiStompSmoke() { // 029be4
  timers.shake_layer1() = 5;
  AudioManager::PlaySfx3(9);
  SpawnYoshiStompSmoke_SpawnFirstSmoke(0);
  SpawnYoshiStompSmoke_SpawnFirstSmoke(1);
}

void SpawnYoshiStompSmoke_SpawnFirstSmoke(uint8 r0) { // 029bf5
  uint8 j = 7;
  while (ExtSprite(j).spriteid()) {
    if ((--j & 0x80) != 0)
      return;
  }
  ExtSprite(j).spriteid() = 15;
  SetHiLo(&ExtSprite(j).ypos_hi(), &ExtSprite(j).ypos_lo(), player.ypos() + 40);
  SetHiLo(&ExtSprite(j).xpos_hi(), &ExtSprite(j).xpos_lo(),
          player.xpos() + PAIR16(kSpawnYoshiStompSmoke_InitialXHi[r0],
                                 kSpawnYoshiStompSmoke_InitialXLo[r0]));
  ExtSprite(j).xspeed() = kSpawnYoshiStompSmoke_InitialXSpeed[r0];
  ExtSprite(j).decrementing_table176f() = 21;
}

void ExtSpr0F_SmokeTrail(uint8 k) { // 029c3e
  GenericExtendedSpriteDraw(k);
  uint8 v1;
  v1 = kExtendedSpriteOAMIndexes[k];
  uint8 v2;
  v2 = ExtSprite(k).decrementing_table176f() >> 1;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v1);
  oam->flags = (16 * counters.local_frames()) & 0xC0 | 0x32;
  oam->charnum = kExtSpr0F_SmokeTrail_Tiles[v2];
  sprites.oamtile_size_buffer()[v1 >> 2] = 2;
  if (!game_flags.sprites_locked()) {
    uint8 v4;
    v4 = ExtSprite(k).decrementing_table176f();
    if (v4) {
      if (v4 == 6) {
        int8 v5;
        v5 = 0;
        if (__CFSHL__(ExtSprite(k).xspeed(), 1))
          v5 = 0x80;
        ExtSprite(k).xspeed() = (ExtSprite(k).xspeed() >> 1) + v5;
      }
      UpdateExtendedSpritePosition_X(k);
    } else {
      EraseExtSprite(k);
    }
  }
}

void ExtSpr10_SpinJumpStars(uint8 k) { // 029c83
  if (ExtSprite(k).decrementing_table176f()) {
    GenericExtendedSpriteDraw(k);
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), kExtendedSpriteOAMIndexes[k]);
    oam->flags = 52;
    oam->charnum = -17;
    if (!game_flags.sprites_locked() &&
        (kExtSpr10_SpinJumpStars_DATA_029CB0
             [ExtSprite(k).decrementing_table176f() >> 2] &
         counters.global_frames()) == 0) {
      UpdateExtendedSpritePosition_X(k);
      UpdateExtendedSpritePosition_Y(k);
    }
  } else {
    EraseExtSprite(k);
  }
}

void ExtSpr0A_CloudCoin(uint8 k) { // 029cb5
  if (!game_flags.sprites_locked()) {
    UpdateExtendedSpritePosition_Y(k);
    if (sign8(ExtSprite(k).yspeed() - 48))
      ExtSprite(k).yspeed() += 2;
    if (ExtSprite(k).spriteid() == 14) {
      uint8 v1;
      v1 = 8;
      if ((counters.local_frames() & 8) != 0)
        v1 = -8;
      ExtSprite(k).xspeed() = v1;
      UpdateExtendedSpritePosition_X(k);
    } else {
      ExtCollOut eco;
      if (!ExtSprite(k).table1765() &&
          HandleExtendedSpriteLevelCollision(k, &eco) & 1) {
        ExtSprite(k).yspeed() = -48;
        ++ExtSprite(k).table1765();
      }
      CheckMarioToExtendedSpriteCollision(k);
    }
  }
  if ((uint8)(ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) < 0xF0) {
    uint8 r1;
    r1 = ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos();
    if (ExtSprite(k).xpos_hi() ==
        (uint8)((ExtSprite(k).xpos_lo() < (uint8)mirror.current_layer1_xpos()) +
                HIBYTE(mirror.current_layer1_xpos()))) {
      uint8 v2;
      v2 = kExtendedSpriteOAMIndexes[k];
      uint8 r0;
      r0 = ExtSprite(k).xpos_lo() - mirror.current_layer1_xpos();
      OamEnt *oam;
      oam = get_OamEnt(oam_state.buf(), v2);
      oam->xpos = r0;
      if (ExtSprite(k).spriteid() == 14) {
        oam->ypos = r1 - 5;
        oam->charnum = -104;
        ExtSpr0A_CloudCoin_029D36(v2, 0xB);
      } else {
        ExtSpr0A_CloudCoin_029D45(v2, r1);
      }
    }
  } else {
    EraseExtSprite(k);
  }
}

void ExtSpr0A_CloudCoin_029D36(uint8 j, uint8 a) { // 029d36
  get_OamEnt(oam_state.buf(), j)->flags = sprites.tile_priority() | a;
  sprites.oamtile_size_buffer()[j >> 2] = 0;
}

void ExtSpr0A_CloudCoin_029D45(uint8 j, uint8 r1) { // 029d45
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), j);
  oam->ypos = r1;
  oam->charnum = -62;
  ExtSpr0A_CloudCoin_029D36(j, 4);
  sprites.oamtile_size_buffer()[j >> 2] = 2;
}

void ExtSpr09_Unused(uint8 k) { // 029d9d
  uint8 v1;
  OamEnt *oam;

  CheckMarioToExtendedSpriteCollision(k);
  if (Sprite(ExtSprite(k).xspeed()).current_status() == 8 &&
      (v1 = ExtSprite(k).decrementing_table176f()) != 0) {
    uint8 r15;
    r15 = kExtSpr09_Unused_DATA_029D5E[v1 >> 2];
    uint8 r2;
    r2 = 3 * r15;
    uint8 r3;
    r3 = r2 + ExtSprite(k).table1765();
    uint8 r0;
    r0 = kExtSpr09_Unused_XDisp[r3] + ExtSprite(k).xpos_lo() -
         mirror.current_layer1_xpos();
    uint8 v2;
    v2 = kExtSpr09_Unused_YDisp[r3] + ExtSprite(k).ypos_lo() -
         mirror.current_layer1_ypos();
    uint8 r1;
    r1 = v2;
    uint8 v3;
    v3 = kExtendedSpriteOAMIndexes[k];
    if (v2 < 0xF0 &&
        (oam = get_OamEnt(oam_state.buf(), v3), oam->ypos = v2, r0 >= 0x10) &&
        r0 < 0xF0) {
      oam->xpos = r0;
      oam->flags = kExtSpr09_Unused_Prop[ExtSprite(k).table1765()];
      oam->charnum = kExtSpr09_Unused_Tiles[r3];
      sprites.oamtile_size_buffer()[v3 >> 2] = kExtSpr09_Unused_TileSize[r15];
      if ((uint8)(r0 - player.on_screen_pos_x() + 4) < 8 &&
          (uint8)(r1 - player.on_screen_pos_y()) < 0x10) {
        CheckMarioToExtendedSpriteColl_02A469(sprites.current_slotid());
      }
    } else {
      EraseExtSprite(k);
    }
  } else {
    EraseExtSprite(k);
  }
}

void EraseExtSprite(uint8 k) { // 029e39
  ExtSprite(k).spriteid() = 0;
}

void ExtSpr08_LauncherArm(uint8 k) { // 029e3d
  uint8 v1;
  v1 = 0;
  uint8 v2;
  v2 = ExtSprite(k).decrementing_table176f();
  if (v2) {
    if (v2 < 0x60) {
      v1 = 1;
      if (v2 < 0x30)
        v1 = 2;
    }
    uint8 v6;
    v6 = v1;
    if (!game_flags.sprites_locked()) {
      ExtSprite(k).yspeed() = kExtSpr08_LauncherArm_YSpeed[v1];
      UpdateExtendedSpritePosition_Y(k);
    }
    GenericExtendedSpriteDraw(k);
    uint8 v3;
    v3 = kExtendedSpriteOAMIndexes[k];
    int8 v4;
    v4 = -124;
    if (v6)
      v4 = -92;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v3);
    oam->charnum = v4;
    oam->flags = 19;
    sprites.oamtile_size_buffer()[v3 >> 2] = 2;
  } else {
    EraseExtSprite(k);
  }
}

void ExtSpr07_LavaSplash(uint8 k) { // 029e86
  OamEnt *oam;

  if (!game_flags.sprites_locked()) {
    UpdateExtendedSpritePosition_X(k);
    UpdateExtendedSpritePosition_Y(k);
    uint8 v1;
    v1 = ExtSprite(k).yspeed() + 2;
    ExtSprite(k).yspeed() = v1;
    if (!sign8(v1 - 48))
      goto LABEL_6;
  }
  uint8 v2;
  v2 = kExtendedSpriteOAMIndexes[k];
  uint8 v3;
  v3 = ExtSprite(k).xpos_lo();
  uint8 r0;
  r0 = v3 - mirror.current_layer1_xpos();
  if (ExtSprite(k).xpos_hi() ==
          (uint8)((v3 < (uint8)mirror.current_layer1_xpos()) +
                  HIBYTE(mirror.current_layer1_xpos())) &&
      (oam = get_OamEnt(oam_state.buf(), v2), oam->xpos = r0,
       (uint8)(ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) < 0xF0)) {
    oam->ypos = ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos();
    oam->charnum = kExtSpr07_LavaSplash_Tiles
        [(ExtSprite(k).decrementing_table176f() >> 3) & 3];
    oam->flags = sprites.tile_priority() | 5;
    sprites.oamtile_size_buffer()[v2 >> 2] = 0;
  } else {
  LABEL_6:
    ExtSprite(k).spriteid() = 0;
  }
}

void ExtSpr12_BreathBubble(uint8 k) { // 029eee
  ExtCollOut eco = {0};
  uint8 t;
  if (!game_flags.sprites_locked()) {
    if ((++ExtSprite(k).table1765() & 0x30) != 0)
      AddHiLo(&ExtSprite(k).ypos_hi(), &ExtSprite(k).ypos_lo(), -1);
    if (!((counters.global_frames() ^ k) & 1) &&
        ((t = HandleExtendedSpriteLevelCollision(k, &eco)) & 1 ||
         !game_flags.underwater_level() && eco.r12 >= 6 &&
             (!(t & 2) || eco.r13 >= 6))) {
      goto LABEL_11;
    }
  }
  if (ExtSprite(k).ypos_hi() ==
      (uint8)((ExtSprite(k).ypos_lo() < (uint8)mirror.current_layer1_ypos()) +
              HIBYTE(mirror.current_layer1_ypos()))) {
    GenericExtendedSpriteDraw(k);
    uint8 r0;
    r0 = kExtSpr12_BreathBubble_XDisp[(uint8)(ExtSprite(k).table1765() & 0xC) >>
                                      2];
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), kExtendedSpriteOAMIndexes[k]);
    oam->xpos += r0;
    oam->ypos += 5;
    oam->charnum = 28;
  } else {
  LABEL_11:
    EraseExtSprite(k);
  }
}

void ExtSpr11_YoshiFireball(uint8 k) { // 029f61
  if (!game_flags.sprites_locked()) {
    UpdateExtendedSpritePosition_X(k);
    UpdateExtendedSpritePosition_Y(k);
    CheckPlayerFireballToNormalSpriteCollision(k);
  }
  GenericExtendedSpriteDraw(k);
  uint8 v1;
  v1 = kExtendedSpriteOAMIndexes[k];
  int8 v2;
  v2 = 4;
  if (counters.local_frames() & 0x4)
    v2 = 43;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v1);
  oam->charnum = v2;
  oam->flags = ((uint8)(ExtSprite(k).xspeed() & 0x80 ^ 0x80) >> 1) | 0x35;
  sprites.oamtile_size_buffer()[v1 >> 2] = 2;
}

void ExtSpr05_MarioFireball(uint8 k) { // 029faf
  if (game_flags.sprites_locked()) {
    ExtSpr05_MarioFireball_02A02C(k);
    return;
  }
  if (ExtSprite(k).ypos_hi() !=
      (uint8)((ExtSprite(k).ypos_lo() < (uint8)mirror.current_layer1_ypos()) +
              HIBYTE(mirror.current_layer1_ypos()))) {
    EraseExtSprite(k);
    return;
  }
  ++ExtSprite(k).table1765();
  CheckPlayerFireballToNormalSpriteCollision(k);
  if (sign8(ExtSprite(k).yspeed() - 48))
    ExtSprite(k).yspeed() += 4;
  ExtCollOut eco;
  if (HandleExtendedSpriteLevelCollision(k, &eco) & 1) {
    if (++ExtSprite(k).sub_xpos() >= 2) {
      ExtSpr05_MarioFireball_02A02C(k);
      ExtSpr05_MarioFireball_02A045(k);
      return;
    }
    if ((ExtSprite(k).xspeed() & 0x80) != 0)
      eco.r11 = -eco.r11;
    uint8 v1;
    v1 = eco.r11 + 4;
    ExtSprite(k).yspeed() = kExtSpr05_MarioFireball_DATA_029F99[v1];
    SetHiLo(&ExtSprite(k).ypos_hi(), &ExtSprite(k).ypos_lo(),
            PAIR16(ExtSprite(k).ypos_hi(), ExtSprite(k).ypos_lo()) -
                kExtSpr05_MarioFireball_DATA_029FA2[v1]);
  } else {
    ExtSprite(k).sub_xpos() = 0;
  }
  SetHiLo(&ExtSprite(k).xpos_hi(), &ExtSprite(k).xpos_lo(),
          PAIR16(ExtSprite(k).xpos_hi(), ExtSprite(k).xpos_lo()) +
              (int8)ExtSprite(k).xspeed());
  UpdateExtendedSpritePosition_Y(k);
  ExtSpr05_MarioFireball_02A02C(k);
}

void ExtSpr05_MarioFireball_02A02C(uint8 k) { // 02a02c
  if (Sprite(7).spriteid() == 0xA9 || (misc.nmito_use_flag() & 0x80) == 0 ||
      (misc.nmito_use_flag() & 0x40) == 0)
    GenericExtendedSpriteGFXRt_FireballEntry(
        k, kExtSpr05_MarioFireball_DATA_029FA2[k + 1]);
  else
    ExtSpr05_MarioFireball_02A04F(k);
}

void ExtSpr05_MarioFireball_02A045(uint8 k) { // 02a045
  AudioManager::PlaySfx1(1);
  ExtSprite(k).decrementing_table176f() = 15;
  ExtSprite(k).spriteid() = 1;
}

void ExtSpr05_MarioFireball_02A04F(uint8 k) { // 02a04f
  OamEnt *oam;

  uint8 v1;
  v1 = kExtSpr05_MarioFireball_DATA_029FA2[k + 3];
  uint8 r0;
  r0 = (uint8)(ExtSprite(k).xspeed() & 0x80) >> 1;
  if ((uint8)(ExtSprite(k).xpos_lo() - mirror.current_layer1_xpos()) >= 0xF8 ||
      (oam = get_OamEnt(oam_state.buf(), v1),
       oam[64].xpos = ExtSprite(k).xpos_lo() - mirror.current_layer1_xpos(),
       (uint8)(ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) >=
           0xF0)) {
    EraseExtSprite(k);
  } else {
    oam[64].ypos = ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos();
    uint8 r1;
    r1 = ExtSprite(k).table1779();
    uint8 v3;
    v3 = (ExtSprite(k).table1765() >> 2) & 3;
    oam[64].charnum = kGenericExtendedSpriteGFXRt_FireballTiles[v3];
    int8 v4;
    v4 = sprites.tile_priority() |
         r0 ^ kGenericExtendedSpriteGFXRt_DATA_02A15F[v3];
    oam[64].flags = v4;
    if (r1)
      oam[64].flags = v4 & 0xCF | 0x10;
    sprites.oamtile_size_buffer()[(v1 >> 2) + 64] = 0;
  }
}

void CheckPlayerFireballToNormalSpriteCollision(uint8 k) { // 02a0ac
  if (((counters.global_frames() ^ k) & 3) == 0) {
    uint8 v1;
    v1 = k;
    misc.scratch7e185e() = k;
    for (int i = SpritePool::LastIndex(); i >= 0; --i) {
      sprites.current_slotid() = static_cast<uint8>(i);
      if (Sprite(i).current_status() >= 8 &&
          ExtSprite(v1).table1779() ==
              (Sprite(i).table1632() | Sprite(i).table15d0() |
               Sprite(i).property_bits167a() & 2)) {
        CollInfo ci;
        Hitbox::GetSpriteClippingA(i, &ci);
        CheckPlayerFireballToNormalSpriteColl_GetPlayerFireballClipping(v1,
                                                                        &ci);
        if (Hitbox::CheckContactLegacy(&ci)) {
          if (ExtSprite(v1).spriteid() != 17)
            ExtSpr05_MarioFireball_02A045(v1);
          if ((Sprite(i).property_bits166e() & 0x10) == 0) {
            if ((Sprite(i).property_bits190f() & 8) != 0) {
              if (++Sprite(i).table1528() >= 5) {
                AudioManager::PlaySfx1(2);
                Sprite(i).current_status() = 2;
                Sprite(i).yspeed() = -48;
                Sprite(i).xspeed() =
                    kCheckPlayerFireballToNormalSpriteColl_FireKillXSpeed
                        [CheckPlayerPositionRelativeToSprite_Bank23_X(i)];
                GivePoints(i, 4);
              }
            } else {
              AudioManager::PlaySfx1(3);
              Sprite(i).spriteid() = 33;
              Sprite(i).current_status() = 8;
              InitializeNormalSpriteRAMTables(i);
              Sprite(i).yspeed() = -48;
              Sprite(i).table157c() =
                  CheckPlayerPositionRelativeToSprite_Bank23_X(i) ^ 1;
            }
          }
        }
      }
      v1 = misc.scratch7e185e();
    }
    sprites.current_slotid() = k;
  }
}

void ExtSpr02_ReznorFireball(uint8 k) { // 02a16b
  if (!game_flags.sprites_locked()) {
    UpdateExtendedSpritePosition_X(k);
    UpdateExtendedSpritePosition_Y(k);
    CheckMarioToExtendedSpriteCollision(k);
  }
  ExtSpr02_ReznorFireball_PiranhaFireballEntry(k);
}

void ExtSpr02_ReznorFireball_PiranhaFireballEntry(uint8 k) { // 02a178
  if ((misc.nmito_use_flag() & 0x80) != 0) {
    GenericExtendedSpriteDraw(k);
    uint8 r0;
    r0 = (uint8)(ExtSprite(k).xspeed() & 0x80 ^ 0x80) >> 1;
    uint8 v1;
    v1 = kExtendedSpriteOAMIndexes[k];
    uint8 v2;
    v2 = (counters.local_frames() >> 2) & 3;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v1);
    oam->charnum = kExtSpr02_ReznorFireball_Tiles[v2];
    oam->flags = r0 ^ kExtSpr02_ReznorFireball_Prop[v2];
    sprites.oamtile_size_buffer()[v1 >> 2] = 2;
  } else {
    GenericExtendedSpriteDraw(k);
  }
}

uint8 GenericExtendedSpriteDraw(uint8 k) { // 02a1a4
  return GenericExtendedSpriteGFXRt_FireballEntry(k,
                                                  kExtendedSpriteOAMIndexes[k]);
}

uint8 GenericExtendedSpriteGFXRt_FireballEntry(uint8 k, uint8 j) { // 02a1a7
  uint8 v3;
  uint8 r2;

  uint8 r0;
  r0 = (uint8)(ExtSprite(k).xspeed() & 0x80 ^ 0x80) >> 1;
  uint8 v2;
  v2 = ExtSprite(k).xpos_lo();
  uint8 r1;
  r1 = v2 - mirror.current_layer1_xpos();
  if (ExtSprite(k).xpos_hi() ==
          (uint8)((v2 < (uint8)mirror.current_layer1_xpos()) +
                  HIBYTE(mirror.current_layer1_xpos())) &&
      (v3 = ExtSprite(k).ypos_lo(), r2 = v3 - mirror.current_layer1_ypos(),
       ExtSprite(k).ypos_hi() ==
           (uint8)((v3 < (uint8)mirror.current_layer1_ypos()) +
                   HIBYTE(mirror.current_layer1_ypos()))) &&
      r2 < 0xF0) {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), j);
    oam->ypos = r2;
    oam->xpos = r1;
    r1 = ExtSprite(k).table1779();
    uint8 v5;
    v5 = (counters.local_frames() >> 2) & 3;
    oam->charnum = kGenericExtendedSpriteGFXRt_FireballTiles[v5];
    int8 v6;
    v6 = sprites.tile_priority() |
         r0 ^ kGenericExtendedSpriteGFXRt_DATA_02A15F[v5];
    oam->flags = v6;
    if (r1)
      oam->flags = v6 & 0xCF | 0x10;
    sprites.oamtile_size_buffer()[j >> 2] = 0;
  } else {
    EraseExtSprite(k);
  }
  return r0;
}

void ExtSpr03_FlameRemnant(uint8 k) { // 02a219
  if (game_flags.sprites_locked())
    goto LABEL_7;
  ++ExtSprite(k).table1765();
  uint8 v1;
  v1 = ExtSprite(k).decrementing_table176f();
  if (!v1) {
    EraseExtSprite(k);
    return;
  }
  if (v1 >= 0x50) {
  LABEL_7:
    CheckMarioToExtendedSpriteCollision(k);
  } else if ((v1 & 1) != 0) {
    return;
  }
  GenericExtendedSpriteDraw(k);
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), kExtendedSpriteOAMIndexes[k]);
  oam->charnum =
      kExtSpr03_FlameRemnant_Tiles[(ExtSprite(k).table1765() & 4) != 0];
  oam->flags = oam->flags & 0x3A | 5;
}

void ExtSpr0D_Baseball(uint8 k) { // 02a254
  if (!game_flags.sprites_locked()) {
    UpdateExtendedSpritePosition_X(k);
    ++ExtSprite(k).table1765();
    if ((counters.global_frames() & 1) == 0)
      ++ExtSprite(k).table1765();
    CheckMarioToExtendedSpriteCollision(k);
  }
  if (ExtSprite(k).spriteid() == 13) {
    uint8 v1;
    v1 = ExtSprite(k).xpos_lo();
    uint8 r0;
    r0 = v1 - mirror.current_layer1_xpos();
    int8 v2;
    v2 = ExtSprite(k).xpos_hi() - ((v1 < (uint8)mirror.current_layer1_xpos()) +
                                   HIBYTE(mirror.current_layer1_xpos()));
    if (v2) {
      if (((ExtSprite(k).xspeed() ^ v2) & 0x80) != 0)
        return;
    LABEL_12:
      ExtSprite(k).spriteid() = 0;
      return;
    }
    uint8 v3;
    v3 = kExtendedSpriteOAMIndexes[k];
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v3);
    oam->xpos = r0;
    uint8 v5;
    v5 = ExtSprite(k).ypos_lo();
    uint8 r1;
    r1 = v5 - mirror.current_layer1_ypos();
    if (ExtSprite(k).ypos_hi() !=
        (uint8)((v5 < (uint8)mirror.current_layer1_ypos()) +
                HIBYTE(mirror.current_layer1_ypos())))
      goto LABEL_12;
    oam->ypos = r1;
    oam->charnum = -83;
    oam->flags = (16 * counters.local_frames()) & 0xC0 | 0x39;
    sprites.oamtile_size_buffer()[v3 >> 2] = 0;
  } else {
    uint8 v6;
    v6 = ExtSpr04_Hammer_ThrownBoneEntry(k);
    OamEnt *v7 = get_OamEnt(oam_state.buf(), v6);
    int8 v8;
    v8 = 0x80;
    if (v7->charnum < 0x26)
      v8 = -126;
    v7->charnum = v8;
    v7->flags = v7->flags & 0xF1 | 2;
  }
}

void ExtSpr04_Hammer(uint8 k) { // 02a2ef
  if (!game_flags.sprites_locked()) {
    UpdateExtendedSpritePosition_X(k);
    UpdateExtendedSpritePosition_Y(k);
    if (sign8(ExtSprite(k).yspeed() - 64)) {
      ++ExtSprite(k).yspeed();
      ++ExtSprite(k).yspeed();
    }
    CheckMarioToExtendedSpriteCollision(k);
    ++ExtSprite(k).table1765();
  }
  if (ExtSprite(k).spriteid() == 11)
    ExtSpr02_ReznorFireball_PiranhaFireballEntry(k);
  else
    ExtSpr04_Hammer_ThrownBoneEntry(k);
}

uint8 ExtSpr04_Hammer_ThrownBoneEntry(uint8 k) { // 02a317
  uint8 r0;
  r0 = GenericExtendedSpriteDraw(k);
  uint8 result = kExtendedSpriteOAMIndexes[k];
  uint8 v2;
  v2 = (ExtSprite(k).table1765() >> 3) & 7;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), result);
  oam->charnum = kExtSpr04_Hammer_Tiles[v2];
  oam->flags = sprites.tile_priority() | r0 ^ kExtSpr04_Hammer_Prop[v2] ^ 0x40;
  sprites.oamtile_size_buffer()[result >> 2] = 2;
  return result;
}

void ExtSpr01_SmokePuff(uint8 k) { // 02a34f
  if (ExtSprite(k).decrementing_table176f()) {
    if (!game_flags.reznor_room_oamindex_timer() &&
        (misc.nmito_use_flag() & 0x80) != 0 &&
        (misc.nmito_use_flag() & 0x40) != 0) {
      uint8 v3;
      v3 = kExtSpr05_MarioFireball_DATA_029FA2[k + 3];
      if ((uint8)(ExtSprite(k).xpos_lo() - mirror.current_layer1_xpos()) <
          0xF8) {
        OamEnt *oam;
        oam = get_OamEnt(oam_state.buf(), v3);
        oam[64].xpos = ExtSprite(k).xpos_lo() - mirror.current_layer1_xpos();
        if ((uint8)(ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) <
            0xF0) {
          oam[64].ypos = ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos();
          oam[64].charnum =
              kExtSpr01_SmokePuff_Tiles[ExtSprite(k).decrementing_table176f() >>
                                        2];
          oam[64].flags =
              sprites.tile_priority() |
              kExtSpr01_SmokePuff_Prop[(counters.local_frames() >> 2) & 3];
          sprites.oamtile_size_buffer()[(v3 >> 2) + 64] = 2;
          return;
        }
      }
    } else {
      uint8 v1;
      v1 = kExtendedSpriteOAMIndexes[k];
      if (k >= 8)
        v1 = kExtSpr05_MarioFireball_DATA_029FA2[k + 1];
      if ((uint8)(ExtSprite(k).xpos_lo() - mirror.current_layer1_xpos()) <
          0xF8) {
        OamEnt *v2 = get_OamEnt(oam_state.buf(), v1);
        v2->xpos = ExtSprite(k).xpos_lo() - mirror.current_layer1_xpos();
        if ((uint8)(ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos()) <
            0xF0) {
          v2->ypos = ExtSprite(k).ypos_lo() - mirror.current_layer1_ypos();
          v2->charnum =
              kExtSpr01_SmokePuff_Tiles[ExtSprite(k).decrementing_table176f() >>
                                        2];
          v2->flags =
              sprites.tile_priority() |
              kExtSpr01_SmokePuff_Prop[(counters.local_frames() >> 2) & 3];
          sprites.oamtile_size_buffer()[v1 >> 2] = 2;
          return;
        }
      }
    }
  }
  EraseExtSprite(k);
}

void CheckMarioToExtendedSpriteCollision(uint8 k) { // 02a3f6
  if (ExtSprite(k).table1779() == player.current_layer_priority()) {
    CollInfo ci;
    Hitbox::GetMarioClipping(&ci);
    GetExtendedSpriteClipping(k, &ci);
    if (Hitbox::CheckContactLegacy(&ci)) {
      if (ExtSprite(k).spriteid() == 10) {
        GiveCoins_OneCoin();
        ++counters.pink_berry_cloud_coins();
        ExtSprite(k).spriteid() = 0;
        uint8 v1;
        v1 = 3;
        while (SmokeSprite(v1).spriteid()) {
          if ((--v1 & 0x80) != 0) {
            ++v1;
            break;
          }
        }
        SmokeSprite(v1).spriteid() = 5;
        SmokeSprite(v1).xpos_lo() = ExtSprite(k).xpos_lo();
        SmokeSprite(v1).ypos_lo() = ExtSprite(k).ypos_lo();
        SmokeSprite(v1).timer() = 10;
        uint8 v2;
        v2 = CheckAvailableScoreSpriteSlot();
        ScoreSprite(v2).spriteid() = 5;
        ScoreSprite(v2).ypos_lo() = ExtSprite(k).ypos_lo();
        ScoreSprite(v2).ypos_hi() = ExtSprite(k).ypos_hi();
        ScoreSprite(v2).xpos_lo() = ExtSprite(k).xpos_lo();
        ScoreSprite(v2).xpos_hi() = ExtSprite(k).xpos_hi();
        ScoreSprite(v2).yspeed() = 48;
        ScoreSprite(v2).layer_index() = 0;
      } else {
        CheckMarioToExtendedSpriteColl_02A469(k);
      }
    }
  }
}

void CheckMarioToExtendedSpriteColl_02A469(uint8 k) { // 02a469
  if (timers.star_power()) {
    if (ExtSprite(k).spriteid() != 4) {
      uint8 v1;
      v1 = ExtSprite(k).xpos_lo();
      ExtSprite(k).xpos_lo() = v1 - 4;
      ExtSprite(k).xpos_hi() -= v1 < 4;
      uint8 v2;
      v2 = ExtSprite(k).ypos_lo();
      ExtSprite(k).ypos_lo() = v2 - 4;
      ExtSprite(k).ypos_hi() -= v2 < 4;
    }
    CheckMarioToExtendedSpriteColl_02A4DE(k);
  } else if (player.riding_yoshi_flag()) {
    CheckMarioToExtendedSpriteColl_LoseYoshi();
  } else {
    DamagePlayer_Hurt();
  }
}

void CheckMarioToExtendedSpriteColl_LoseYoshi() { // 02a473
  int32 v0 = sprites.yoshi_slot_index();
  uint8 yslot = (v0 > 0) ? static_cast<uint8>(v0 - 1) : 0;
  Sprite(yslot).table1632() = 16;
  AudioManager::PlaySfx2(3);
  AudioManager::PlaySfx3(19);
  Sprite(yslot).xspeed() = 2;
  player.riding_yoshi_flag() = 0;
  yoshi.carry_over_levels_flag() = 0;
  player.yspeed() = -64;
  player.xspeed() = 0;
  Sprite(yslot).yspeed() =
      kCheckMarioToExtendedSpriteColl_YoshiXSpeed[Sprite(yslot).table1570()];
  Sprite(yslot).table1588() = 0;
  Sprite(yslot).table1510() = 0;
  timers.yoshi_tongue_init() = 0;
  timers.player_hurt() = 48;
}

void CheckMarioToExtendedSpriteColl_02A4DE(uint8 k) { // 02a4de
  ExtSprite(k).decrementing_table176f() = 7;
  ExtSprite(k).spriteid() = 1;
}

void GetExtendedSpriteClipping(uint8 k, CollInfo *ci) { // 02a519
  uint8 v1;
  v1 = ExtSprite(k).spriteid();
  SetHiLo(&ci->r10, &ci->r4,
          PAIR16(ExtSprite(k).xpos_hi(), ExtSprite(k).xpos_lo()) +
              kGetExtendedSpriteClipping_DATA_02A4E9[v1 - 2]);
  ci->r6 = kGetExtendedSpriteClipping_DATA_02A501[v1 - 2];
  SetHiLo(&ci->r11, &ci->r5,
          PAIR16(ExtSprite(k).ypos_hi(), ExtSprite(k).ypos_lo()) +
              kGetExtendedSpriteClipping_DATA_02A4F5[v1 - 2]);
  ci->r7 = kGetExtendedSpriteClipping_DATA_02A50D[v1 - 2];
}

void CheckPlayerFireballToNormalSpriteColl_GetPlayerFireballClipping(
    uint8 j, CollInfo *ci) { // 02a547
  SetHiLo(&ci->r8, &ci->r0,
          PAIR16(ExtSprite(j).xpos_hi(), ExtSprite(j).xpos_lo()) - 2);
  ci->r2 = 12;
  SetHiLo(&ci->r9, &ci->r1,
          PAIR16(ExtSprite(j).ypos_hi(), ExtSprite(j).ypos_lo()) - 4);
  ci->r3 = 19;
}

// &1 = R14, &2 = R15
uint8 HandleExtendedSpriteLevelCollision(uint8 k, ExtCollOut *out) { // 02a56e
  uint8 r15;
  r15 = 0;
  uint8 r14;
  r14 = 0;
  out->r11 = 0;
  sprites.distance_to_snap_down_to_nearest_tile() = 0;
  if (!game_flags.reznor_room_oamindex_timer() &&
      (misc.nmito_use_flag() & 0x80) != 0) {
    if ((misc.nmito_use_flag() & 0x40) == 0) {
      uint16 temp14b4 =
          PAIR16(ExtSprite(k).xpos_hi(), ExtSprite(k).xpos_lo()) + 4;
      uint16 temp14b6 =
          PAIR16(ExtSprite(k).ypos_hi(), ExtSprite(k).ypos_lo()) + 8;
      return CheckTiltingPlatformCollision(temp14b4, temp14b6).retval;
    }
    if (misc.nmito_use_flag() != 0xC1)
      return ExtSprite(k).ypos_lo() >= 0xA8;
  }
  r14 = 2 * r14 + (HandleExtendedSpriteLevelColl_02A611(k, 0, out));
  out->r12 = level.currently_processed_map16_tile_lo();
  if ((misc.level_layout_flags() & 0x80) != 0) {
    ++r15;
    uint16 old_x;
    old_x = PAIR16(ExtSprite(k).xpos_hi(), ExtSprite(k).xpos_lo());
    uint16 old_y;
    old_y = PAIR16(ExtSprite(k).ypos_hi(), ExtSprite(k).ypos_lo());
    AddHiLo(&ExtSprite(k).xpos_hi(), &ExtSprite(k).xpos_lo(),
            misc.second_level_layer_xpos());
    AddHiLo(&ExtSprite(k).ypos_hi(), &ExtSprite(k).ypos_lo(),
            misc.second_level_layer_ypos());
    r14 = 2 * r14 + (HandleExtendedSpriteLevelColl_02A611(k, 1, out));
    out->r13 = level.currently_processed_map16_tile_lo();
    SetHiLo(&ExtSprite(k).xpos_hi(), &ExtSprite(k).xpos_lo(), old_x);
    SetHiLo(&ExtSprite(k).ypos_hi(), &ExtSprite(k).ypos_lo(), old_y);
  }
  return (r14 != 0) + (r15 != 0) * 2;
}

uint8 HandleExtendedSpriteLevelColl_02A611(uint8 k, uint8 r15,
                                           ExtCollOut *out) { // 02a611
  uint16 r5;
  uint8 r0, r1, r2, r3;
  while (1) {
    if ((misc.level_layout_flags() & (uint8)(r15 + 1)) != 0) {
      uint16 t;
      t = PAIR16(ExtSprite(k).ypos_hi(), ExtSprite(k).ypos_lo()) + 8;
      LOBYTE(level.ypos()) = t;
      r0 = t & ~0xF;
      if ((t >> 8) >= misc.screens_in_lvl())
        return 0;
      r3 = (t >> 8);
      HIBYTE(level.ypos()) = (t >> 8);
      t = PAIR16(ExtSprite(k).xpos_hi(), ExtSprite(k).xpos_lo()) + 4;
      r1 = t;
      LOBYTE(level.xpos()) = t;
      if ((t >> 8) >= 2)
        return 0;
      HIBYTE(level.xpos()) = r2 = (t >> 8);
      r0 |= r1 >> 4;
      uint16 pp;
      pp = GetLevelLayoutPtr_Vertical(r3 + (r15 ? 14 : 0));
      r5 = pp + PAIR16(r2, r0);
    } else {
      uint16 t;
      t = PAIR16(ExtSprite(k).ypos_hi(), ExtSprite(k).ypos_lo()) + 8;
      level.ypos() = t;
      t &= 0xfff0;
      r0 = t;
      r2 = t >> 8;
      if (g_lunar_magic) {
        if (t >= lm.level_height())
          return 0;
      } else {
        if ((uint8)(r0 - mirror.current_layer1_ypos()) >= 0xF0)
          return 0;
      }
      uint16 xpos;
      xpos = PAIR16(ExtSprite(k).xpos_hi(), ExtSprite(k).xpos_lo()) + 4;
      LOBYTE(level.xpos()) = r1 = xpos;
      if ((xpos >> 8) >= misc.screens_in_lvl())
        return 0;
      r3 = (xpos >> 8);
      HIBYTE(level.xpos()) = (xpos >> 8);
      r0 |= r1 >> 4;
      uint16 pp;
      pp = GetLevelLayoutPtr_Horizontal(r3 + (r15 ? 16 : 0));
      r5 = pp + PAIR16(r2, r0);
    }
    k = sprites.current_slotid();
    level.currently_processed_map16_tile_lo() = g_ram[r5];
    if (!LmHook_ModifyMap16IDForSpecialBlocks(g_ram[r5 + 0x10000]))
      return 0;
    if (level.currently_processed_map16_tile_lo() < 0x11)
      return (level.ypos() & 0xF) < 6;
    if (level.currently_processed_map16_tile_lo() < 0x6E)
      return 1;
    if (level.currently_processed_map16_tile_lo() < 0xD8)
      break;
    if ((level.ypos() & 0xF) >= 6)
      return 0;
    AddHiLo(&ExtSprite(k).ypos_hi(), &ExtSprite(k).ypos_lo(), -2);
  }
  out->r10 = level.xpos();
  out->r12 = level.ypos();
  uint8 r8_slope_type;
  uint8 v13;
  v13 = CheckWhatSlopeSpriteIsOn(level.currently_processed_map16_tile_lo(),
                                 level.xpos(), level.ypos(), &r8_slope_type);
  uint8 v14;
  v14 = level.ypos() & 0xf;
  uint8 rr = GetCurrentSlope(v13);
  if (v14 < 0xC && v14 < rr)
    return 0;
  sprites.distance_to_snap_down_to_nearest_tile() = rr;
  out->r11 = kSlopeDataTables_SlopeType[r8_slope_type];
  return 1;
}

void LoadSublevel_02A751() { // 02a751
  InitializeAllSpritesOnLevelLoad();
  LoadSpritesOnLevelLoad();
  if ((misc.nmito_use_flag() & 0x80) == 0)
    ProcessNormalSprites();
  if (yoshi.carry_over_levels_flag()) {
    if (!game_flags.prevent_yoshi_carry_over())
      SpawnMountedYoshiOnLevelLoad();
  }
}

void ParseLevelSpriteList() { // 02a7fc
  if ((counters.global_frames() & 1) == 0)
    ParseLevelSpriteList_Entry2();
}

void ParseLevelSpriteList_Entry2() { // 02a802
  int8 v0;
  uint8 r0, r1;
  if (misc.level_layout_flags() & 1) {
    uint16 t;
    t = kParseLevelSpriteList_DATA_02A7F6[camera.layer1_scrolling_direction()] +
        (uint8)mirror.current_layer1_ypos();
    r0 = t & 0xF0;
    v0 = HIBYTE(mirror.current_layer1_ypos()) + (t >> 8);
  } else {
    uint16 t;
    t = kParseLevelSpriteList_DATA_02A7F6[camera.layer1_scrolling_direction()] +
        (uint8)mirror.current_layer1_xpos();
    r0 = t & 0xF0;
    v0 = HIBYTE(mirror.current_layer1_xpos()) + (t >> 8);
  }
  r1 = kParseLevelSpriteList_DATA_02A7F9[camera.layer1_scrolling_direction()] +
       v0;

  if (g_lunar_magic) {
    LmHook_BE8A(r0 | r1 << 8);
  } else {
    if ((int8)r1 >= 0)
      ParseLevelSpriteList_LoadSpriteLoopStrt(
          0, 1, PointU16{(uint16)(r0 | r1 << 8), 0});
  }
}

bool LoadOneSprite(const uint8 *p, uint8 k, PointU16 pt) {
  ++sprites.load_status()[k];
  uint8 v8;
  v8 = p[2];
  uint8 v9;
  uint8 r5;
  r5 = v8;
  if (v8 >= 0xE7) {
    if (!*(uint16 *)scroll_sprites.spriteid()) {
      scroll_sprites.spriteid()[0] = r5 + 25;
      scroll_sprites.scroll_type_index()[0] = p[0] >> 2;
      InitializeScrollSprites();
    }
    return false;
  }
  if (v8 == 0xDE) {
    Spr0DE_Load5Eeries(k, pt, k, p);
    return false;
  }
  if (v8 == 0xE0) {
    Spr0E0_Load3Platforms(pt, k, p);
    return false;
  }
  if (v8 < 0xCB) {
    if (v8 >= 0xC9) {
      SprXXX_LoadShooter(k, v8, pt, p);
      return false;
    }
    v9 = 1;
  } else {
    if (v8 < 0xDA) {
      extra_state.gen_spr_spriteid_ref() = v8 + 54;
      sprites.load_status()[k] = 0;
      return false;
    }
    if (v8 >= 0xE1) {
      Spr0E1_LoadBooCeiling(k, v8, pt, k, p);
      return false;
    }
    v9 = 9;
  }
  uint8 r4;
  r4 = v9;
  int32 v10 =
      kParseLevelSpriteList_SpriteSlotMax[sprites.sprite_memory_setting()];
  int32 r6 =
      kParseLevelSpriteList_SpriteSlotStart[sprites.sprite_memory_setting()];
  if (r6 == 0xFF)
    r6 = -1;
  if (r5 ==
      kParseLevelSpriteList_ReservedSprite1[sprites.sprite_memory_setting()]) {
    v10 = kParseLevelSpriteList_SpriteSlotMax1[sprites.sprite_memory_setting()];
    r6 =
        kParseLevelSpriteList_SpriteSlotStart1[sprites.sprite_memory_setting()];
    if (r6 == 0xFF)
      r6 = -1;
  }
  if (r5 ==
          kParseLevelSpriteList_ReservedSprite2[sprites
                                                    .sprite_memory_setting()] &&
      (r5 != 100 || (pt.x & 0x10) != 0)) {
    v10 = kParseLevelSpriteList_SpriteSlotMax2[sprites.sprite_memory_setting()];
    r6 = -1;
  }
  int32 r15 = v10;
  while (Sprite(v10).current_status()) {
    if (--v10 == r6) {
      // Original SNES slot window is full: allocate from the dynamic
      // std::vector pool.
      int32 extra = SpritePool::AllocateSlot(true);
      if (extra >= 0) {
        v10 = extra;
        break;
      }
      if (r5 != 123) {
      LABEL_38:
        sprites.load_status()[k] = 0;
        return true;
      }
      v10 = r15;
      while ((Sprite(v10).property_bits167a() & 2) != 0) {
        if (--v10 == r6)
          goto LABEL_38;
      }
      break;
    }
  }
  if (misc.level_layout_flags() & 1) {
    SetSprXYPos(v10, *p & 0xF0 | (*p & 0xD) << 8, pt.x);
  } else {
    if (g_lunar_magic)
      SetSprXYPos(v10, pt.x, pt.y + (*p & 0xF0 | (*p & 0x1) << 8));
    else
      SetSprXYPos(v10, pt.x, *p & 0xF0 | (*p & 0xD) << 8);
  }
  Sprite(v10).current_status() = r4;
  uint8 v15;
  v15 = p[2];
  if (r4 >= 9)
    v15 += 42;
  if ((overworld.level_tile_settings()[73] & 0x80) != 0) {
    if (v15 == 4)
      v15 = 7;
    if (v15 == 5)
      v15 = 6;
  }
  Sprite(v10).spriteid() = v15;
  Sprite(v10).load_status_table_index() = k;
  if (!timers.silver_pswitch() ||
      (kInitializeNormalSpriteRAMTables_Sprite190FVals[Sprite(v10).spriteid()] &
       0x40) != 0) {
    InitializeNormalSpriteRAMTables(v10);
  } else {
    Sprite(v10).spriteid() = 33;
    Sprite(v10).current_status() = 8;
    InitializeNormalSpriteRAMTables(v10);
    Sprite(v10).table15f6() = Sprite(v10).table15f6() & 0xF1 | 2;
  }
  Sprite(v10).xoffscreen_flag() = 1;
  sprites.decrementing_table1fe2()[v10] = 4;
  if (g_lunar_magic && r5 == 0x7b) {
    Sprite(v10).table187b() = lm.var_0054() & 0xd;
  }
  return false;
}

void ParseLevelSpriteList_LoadSpriteLoopStrt(uint8 spr_index, uint8 j,
                                             PointU16 pt) { // 02a82e
  const uint8 *p = GetSpriteListPtr();
  while (1) {
    //    printf("M: Load sprites offs %d: 0x%x\n", j, r0w);
    const uint8 *v2;
    v2 = &p[j];
    if (*v2 == 0xFF)
      break;
    uint8 v4;
    v4 = (8 * *v2) & 0x10 | p[j + 1] & 0xF;
    if (v4 >= (pt.x >> 8)) {
      if (v4 > (pt.x >> 8))
        return;
      if ((p[j + 1] & 0xF0) == (uint8)pt.x &&
          !sprites.load_status()[spr_index]) {
        if (LoadOneSprite(p + j, spr_index, pt))
          return;
      }
    }
    j += 3;
    spr_index++;
  }
}

int32 FindFreeNormalSpriteSlot_LowPriority() { // 02a9de
  return FindFreeNormalSpriteSlot_02A9E6(2);
}

int32 FindFreeNormalSpriteSlot_HighPriority() { // 02a9e4
  return FindFreeNormalSpriteSlot_02A9E6(0);
}

int32 FindFreeNormalSpriteSlot_02A9E6(uint8 r14) { // 02a9ef
  uint8 r15;
  r15 = kParseLevelSpriteList_SpriteSlotStart[sprites.sprite_memory_setting()];
  uint8 result =
      kParseLevelSpriteList_SpriteSlotMax[sprites.sprite_memory_setting()] -
      r14;
  while (Sprite(result).current_status()) {
    if (--result == r15) {
      // Original SNES slot window is full: allocate from the dynamic
      // std::vector pool.
      return SpritePool::AllocateSlot(true);
    }
  }
  return result;
}

void Spr0E1_LoadBooCeiling(uint8 k, uint8 a, PointU16 pt, uint8 r2,
                           const uint8 *edata) { // 02aac0
  game_flags.run_cluster_sprites() = 1;
  switch (a) {
  case 0xE4:
    for (uint8 i = 14; (i & 0x80) == 0; --i) {
      ClusterSprite(i).table1e66() = 0;
      ClusterSprite(i).table0f86() = 0;
      ClusterSprite(i).spriteid() = 8;
      uint8 r = GetRand();
      SetHiLo(&ClusterSprite(i).xpos_hi(), &ClusterSprite(i).xpos_lo(),
              mirror.current_layer1_xpos() + r);
      ClusterSprite(i).table0f4a() = ClusterSprite(i).xpos_lo();
      ClusterSprite(i).ypos_lo() = *edata & 0xF0;
      ClusterSprite(i).ypos_hi() = *edata & 1;
    }
    break;
  case 0xE6:
    Sprite(3).current_status() = 7;
    for (uint8 j = 3; (j & 0x80) == 0; --j) {
      ClusterSprite(j).spriteid() = 5;
      ClusterSprite(j).xpos_lo() = kSpr0E6_LoadCandleFlames_xlo[j];
      ClusterSprite(j).ypos_lo() = -16;
      ClusterSprite(j).table0f4a() = 4 * j;
    }
    break;
  case 0xE5:
    sprites.disappearing_boo_frame_counter() = 0;
    for (uint8 m = 19; (m & 0x80) == 0; --m) {
      ClusterSprite(m).spriteid() = 7;
      uint8 v20;
      v20 = kSpr0E5_LoadReappearingBoo_DATA_02AA0B[m];
      ClusterSprite(m).table1e66() = v20 & 0xF0;
      ClusterSprite(m).table1e52() = 16 * v20;
      uint8 v21;
      v21 = kSpr0E5_LoadReappearingBoo_DATA_02AA1F[m];
      ClusterSprite(m).table1e8e() = v21 & 0xF0;
      ClusterSprite(m).table1e7a() = 16 * v21;
    }
    break;
  default:
    if (a >= 0xE2) {
      if (boo_ring.boo_ring_index() < 2) {
        uint8 v7;
        v7 = 1;
        if (a != 0xE2)
          v7 = -1;
        uint8 r15;
        r15 = v7;
        uint8 r14;
        r14 = 9;
        for (uint8 n = 19; (n & 0x80) == 0; --n) {
          if (!ClusterSprite(n).spriteid()) {
            ClusterSprite(n).spriteid() = 4;
            ClusterSprite(n).table0f86() = boo_ring.boo_ring_index();
            ClusterSprite(n).table0f72() = r14;
            uint8 v9;
            v9 = r15;
            ClusterSprite(n).table0f4a() = r15;
            r15 = 0;
            if (v9) {
              uint8 v11;
              v11 = boo_ring.boo_ring_index();
              uint8 v18;
              v18 = *edata;
              *(&boo_ring.boo_ring1_center_ypos_lo() + v11) = v18 & 0xF0;
              *(&boo_ring.boo_ring1_center_ypos_hi() + v11) = v18 & 1;
              *(&boo_ring.boo_ring1_center_xpos_lo() + v11) = pt.x;
              *(&boo_ring.boo_ring1_center_xpos_hi() + v11) = pt.x >> 8;
              *(&boo_ring.boo_ring1_offscreen_flag() + v11) = 0;
              *(&boo_ring.boo_ring_unused_ring1_level_list_index() + v11) = r2;
            }
            if ((--r14 & 0x80) != 0)
              break;
          }
        }
        ++boo_ring.boo_ring_index();
      }
    } else {
      for (uint8 ii = 19; (ii & 0x80) == 0; --ii) {
        ClusterSprite(ii).table1e66() = 0;
        ClusterSprite(ii).table0f86() = 0;
        ClusterSprite(ii).spriteid() = 3;
        uint8 r = GetRand();
        SetHiLo(&ClusterSprite(ii).xpos_hi(), &ClusterSprite(ii).xpos_lo(),
                mirror.current_layer1_xpos() + r);
        ClusterSprite(ii).table0f4a() = ClusterSprite(ii).xpos_lo();
        uint8 v6;
        v6 = (misc.random_byte2() & 0x3F) + 8;
        SetHiLo(&ClusterSprite(ii).ypos_hi(), &ClusterSprite(ii).ypos_lo(),
                mirror.current_layer1_ypos() + v6);
      }
      ++boo_ring.boo_ring_index();
    }
    break;
  }
}

void SprXXX_LoadShooter(uint8 k, uint8 a, PointU16 pt,
                        const uint8 *edata) { // 02ab78
  uint8 r2;
  r2 = k;
  uint8 r4;
  r4 = a;
  uint8 v3;
  v3 = 7;
  while (ShooterSprite(v3).spriteid()) {
    if ((--v3 & 0x80) != 0) {
      if ((--sprites.shooter_spr_slot_to_overwrite() & 0x80) != 0)
        sprites.shooter_spr_slot_to_overwrite() = 7;
      v3 = sprites.shooter_spr_slot_to_overwrite();
      sprites
          .load_status()[ShooterSprite(sprites.shooter_spr_slot_to_overwrite())
                             .unused_level_list_index()] = 0;
      break;
    }
  }
  ShooterSprite(v3).spriteid() = r4 + 56;

  if (misc.level_layout_flags() & 1) {
    uint8 v7;
    v7 = *edata;
    ShooterSprite(v3).xpos_lo() = v7 & 0xF0;
    ShooterSprite(v3).xpos_hi() = v7 & 1;
    SetHiLo(&ShooterSprite(v3).ypos_hi(), &ShooterSprite(v3).ypos_lo(), pt.x);
  } else {
    uint8 v8;
    v8 = *edata;
    ShooterSprite(v3).ypos_lo() = v8 & 0xF0;
    ShooterSprite(v3).ypos_hi() = v8 & 1;
    SetHiLo(&ShooterSprite(v3).xpos_hi(), &ShooterSprite(v3).xpos_lo(), pt.x);
  }
  ShooterSprite(v3).unused_level_list_index() = r2;
  ShooterSprite(v3).shoot_timer() = 16;
}

void InitializeAllSpritesOnLevelLoad() { // 02abf2
  PcSpriteRenderer::ClearAll();
  for (int8 i = 63; i >= 0; --i)
    sprites.load_status()[(uint8)i] = 0;
  int r0 = -1;
  for (int j = SpritePool::LastIndex(); j >= 0; --j) {
    Sprite(j).load_status_table_index() = -1;
    if (Sprite(j).current_status() == 11)
      r0 = j;
    else
      Sprite(j).current_status() = 0;
  }
  int v2 = r0;
  if (r0 >= 0) {
    Sprite(r0).current_status() = 0;
    Sprite(0).current_status() = 11;
    Sprite(0).spriteid() = Sprite(v2).spriteid();
    SetSprXPos(0, GetSprXPos(v2));
    SetSprYPos(0, GetSprYPos(v2));
    uint8 v4;
    v4 = Sprite(v2).table15f6();
    InitializeNormalSpriteRAMTables(0);
    Sprite(0).table15f6() = v4;
  }
  for (int16 k = 634; k >= 0; --k)
    *(&level.currently_processed_map16_tile_lo() + (uint16)k) = 0;
  scroll_sprites.spriteid()[0] = 0;
  scroll_sprites.spriteid()[1] = 0;
}

void LoadSpritesOnLevelLoad() { // 02ac5c
  if (misc.level_layout_flags() & 1) {
    uint8 v5;
    v5 = camera.layer1_scrolling_direction();
    camera.layer1_scrolling_direction() = 1;
    if (g_lunar_magic)
      LmHook_LoadSpritesOnLevelLoad();
    uint16 old_y;
    old_y = mirror.current_layer1_ypos();
    mirror.current_layer1_ypos() -= 96;
    misc.scratch7e18b6() = 0;
    do {
      ParseLevelSpriteList_Entry2();
      ParseLevelSpriteList_Entry2();
      mirror.current_layer1_ypos() += 16;
    } while (++misc.scratch7e18b6() < 0x20);
    mirror.current_layer1_ypos() = old_y;
    camera.layer1_scrolling_direction() = v5;
  } else {
    uint8 v6;
    v6 = camera.layer1_scrolling_direction();
    camera.layer1_scrolling_direction() = 1;
    if (g_lunar_magic)
      LmHook_LoadSpritesOnLevelLoad();
    uint16 old_x;
    old_x = mirror.current_layer1_xpos();
    mirror.current_layer1_xpos() -= 96;
    misc.scratch7e18b6() = 0;
    do {
      ParseLevelSpriteList_Entry2();
      ParseLevelSpriteList_Entry2();
      mirror.current_layer1_xpos() += 16;
    } while (++misc.scratch7e18b6() < 0x20);
    mirror.current_layer1_xpos() = old_x;
    camera.layer1_scrolling_direction() = v6;
  }
}

void GivePoints_Entry2(uint8 j, uint8 a) { // 02ace1
  GivePoints_02ACEF(j, a + 5);
}

void GivePoints(int32 k, uint8 a) { // 02ace5
  GivePoints_02ACEF(k, a + 5);
}

void GivePoints_02ACEF(int32 k, uint8 a) { // 02acef
  uint8 v2;
  v2 = CheckAvailableScoreSpriteSlot();
  ScoreSprite(v2).spriteid() = a;
  uint16 ypos;
  ypos = GetSprYPos(k) - 8;
  SetHiLo(&ScoreSprite(v2).ypos_hi(), &ScoreSprite(v2).ypos_lo(), ypos);
  if ((uint8)(ypos - mirror.current_layer1_ypos()) >= 0xF0)
    SetHiLo(&ScoreSprite(v2).ypos_hi(), &ScoreSprite(v2).ypos_lo(),
            PAIR16(ScoreSprite(v2).ypos_hi(), ScoreSprite(v2).ypos_lo()) + 16);
  SetHiLo(&ScoreSprite(v2).xpos_hi(), &ScoreSprite(v2).xpos_lo(),
          GetSprXPos(k));
  ScoreSprite(v2).yspeed() = 48;
}

uint8 CheckAvailableScoreSpriteSlot() { // 02ad34
  uint8 result = 5;
  while (ScoreSprite(result).spriteid()) {
    if ((--result & 0x80) != 0) {
      if ((--sprites.score_spr_slot_to_overwrite() & 0x80) != 0)
        sprites.score_spr_slot_to_overwrite() = 5;
      return sprites.score_spr_slot_to_overwrite();
    }
  }
  return result;
}

void ProcessScoreSprites() { // 02ada4
  if ((misc.nmito_use_flag() & 0x40) != 0) {
    if (misc.nmito_use_flag() == 0xC1)
      return;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), 0);
    oam[1].ypos = -16;
    oam[2].ypos = -16;
  }
  for (uint8 i = 5; (i & 0x80) == 0; --i) {
    sprites.current_slotid() = i;
    if (ScoreSprite(i).spriteid())
      ProcessScoreSprites_Sub(i);
  }
}

void ProcessScoreSprites_Sub(uint8 k) { // 02adc9
  if (!game_flags.sprites_locked()) {
    uint8 v1;
    v1 = ScoreSprite(k).yspeed();
    if (!v1) {
      ScoreSprite(k).spriteid() = 0;
      return;
    }
    --ScoreSprite(k).yspeed();
    if (v1 != 42)
      goto LABEL_11;
    uint8 v2;
    v2 = ScoreSprite(k).spriteid();
    if (v2 >= 0xD) {
      if (v2 < 0x11) {
        misc._1up_handler() += kProcessScoreSprites_StuffToGive[v2 - 13];
        timers.give1up() = 0;
      LABEL_10:
      LABEL_11:
        if ((kProcessScoreSprites_UpdateSpeedFrameIndex
                 [ScoreSprite(k).yspeed() >> 4] &
             counters.global_frames()) == 0) {
          uint8 v9;
          v9 = ScoreSprite(k).ypos_lo();
          if ((uint8)(v9 - mirror.current_layer1_ypos()) >= 4) {
            --ScoreSprite(k).ypos_lo();
            if (!v9)
              --ScoreSprite(k).ypos_hi();
          }
        }
        goto LABEL_15;
      }
      GiveCoins_MultipleCoins(kProcessScoreSprites_StuffToGive[v2 - 13]);
    }
    uint8 v3;
    v3 = 3 * player.current_character();
    uint32 t;
    t = *(&player.mario_score_hi() + v3) << 16 |
        *(&player.mario_score_mid() + v3) << 8 |
        *(&player.mario_score_lo() + v3);
    t += PAIR16(kProcessScoreSprites_PointMultiplierHi[v2],
                kProcessScoreSprites_PointMultiplierLo[v2]);
    *(&player.mario_score_hi() + v3) = t >> 16;
    *(&player.mario_score_mid() + v3) = t >> 8;
    *(&player.mario_score_lo() + v3) = t;
    goto LABEL_10;
  }
LABEL_15:;
  uint8 v10;
  v10 = 4 * ScoreSprite(k).layer_index();
  uint16 r2w = *(uint16 *)((char *)&mirror.current_layer1_ypos() + v10);
  uint16 r4w = *(uint16 *)((char *)&mirror.current_layer1_xpos() + v10);
  uint16 xpos;
  xpos = PAIR16(ScoreSprite(k).xpos_hi(), ScoreSprite(k).xpos_lo()) - r4w;
  uint16 ypos;
  ypos = PAIR16(ScoreSprite(k).ypos_hi(), ScoreSprite(k).ypos_lo()) - r2w;
  if (!((uint16)(xpos + 12) >> 8) && !(xpos >> 8) && !(ypos >> 8)) {
    uint8 v11;
    v11 = kProcessScoreSprites_OAMIndex[k];
    if ((misc.nmito_use_flag() & 0x40) != 0)
      v11 = 4;
    int8 v12;
    v12 = ScoreSprite(k).ypos_lo() - r2w;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v11);
    oam->ypos = v12;
    oam[1].ypos = v12;
    int8 v14;
    v14 = ScoreSprite(k).xpos_lo() - r4w;
    oam->xpos = v14;
    oam[1].xpos = v14 + 8;
    uint8 v23;
    v23 = k;
    uint8 v15;
    v15 = ScoreSprite(k).spriteid();
    oam->charnum = kProcessScoreSprites_LeftTiles[v15];
    oam[1].charnum = kProcessScoreSprites_RightTiles[v15];
    uint8 v16;
    v16 = v23;
    uint8 v24;
    v24 = v11;
    uint8 v17;
    v17 = ScoreSprite(v16).spriteid();
    uint8 v18;
    v18 = 8;
    if (v17 >= 0xE)
      v18 = kProcessScoreSprites_StuffToGive[v17 - 5];
    int8 v19;
    v19 = v18 | 0x30;
    OamEnt *v20 = get_OamEnt(oam_state.buf(), v24);
    v20->flags = v19;
    v20[1].flags = v19;
    uint8 v21;
    v21 = v24 >> 2;
    sprites.oamtile_size_buffer()[v21] = 0;
    sprites.oamtile_size_buffer()[v21 + 1] = 0;
    if (ScoreSprite(v16).spriteid() >= 0x11) {
      OamEnt *v22 = get_OamEnt(oam_state.buf(), 0x4C);
      v22->xpos = ScoreSprite(v16).xpos_lo() - r4w - 8;
      v22->ypos = ScoreSprite(v16).ypos_lo() - r2w;
      v22->charnum = 95;
      v22->flags = 52;
      sprites.oamtile_size_buffer()[19] = 0;
    }
  }
}

void Spr0E0_Load3Platforms(PointU16 pt, uint8 r2,
                           const uint8 *edata) { // 02af33
  uint8 v3;
  v3 = *edata;
  uint16 ypos;
  ypos = pt.y + PAIR16(v3 & 1, v3 & 0xF0);
  uint8 r4;
  r4 = 2;
  do {
    int32 j = FindFreeNormalSpriteSlot_HighPriority();
    if (j < 0)
      break;
    int32 v1 = j;
    Sprite(j).current_status() = 1;
    Sprite(j).spriteid() = -93;
    InitializeNormalSpriteRAMTables(j);
    SetSprXYPos(j, pt.x, ypos);
    uint8 v2;
    v2 = r4;
    Sprite(v1).table1602() = kSpr0E0_Load3Platforms_InitialAngleLo[r4];
    Sprite(v1).table151c() = kSpr0E0_Load3Platforms_InitialAngleHi[v2];
    if (v2 == 2)
      Sprite(v1).load_status_table_index() = r2;
  } while ((--r4 & 0x80) == 0);
}

void Spr0DE_Load5Eeries(uint8 k, PointU16 pt, uint8 r2,
                        const uint8 *edata) { // 02af9d
  uint8 v5;
  v5 = *edata;
  uint16 ypos;
  ypos = pt.y + PAIR16(v5 & 1, v5 & 0xF0);
  uint8 r4;
  r4 = 4;
  do {
    int32 j = FindFreeNormalSpriteSlot_HighPriority();
    if (j < 0)
      break;
    uint8 v3;
    v3 = r4;
    Sprite(j).current_status() = 8;
    Sprite(j).spriteid() = 57;
    InitializeNormalSpriteRAMTables(j);
    SetSprXYPos(
        j,
        PAIR16(kSpr0DE_Load5Eeries_xhi[v3], kSpr0DE_Load5Eeries_xlo[v3]) + pt.x,
        ypos);
    Sprite(j).yspeed() = kSpr0DE_Load5Eeries_InitialYSpeed[v3];
    Sprite(j).table00c2() = kSpr0DE_Load5Eeries_InitialVerticalDirection[v3];
    if (v3 == 4)
      Sprite(j).load_status_table_index() = r2;
    Sprite(j).xspeed() = kSpr0DE_Load5Eeries_InitialXSpeed
        [CheckPlayerPositionRelativeToSprite_Bank23_X(j)];
  } while ((--r4 & 0x80) == 0);
}

void ProcessGeneratorSprite() { // 02affe
  if (extra_state.gen_spr_spriteid_ref()) {
    if (!game_flags.sprites_locked())
      switch ((uint8)(extra_state.gen_spr_spriteid_ref() - 1)) {
      case 0x00:
        GenSpr01_GenerateEerie();
        break;
      case 0x01:
      case 0x02:
      case 0x03:
        GenSpr02_GenParachuteEnemy();
        break;
      case 0x04:
      case 0x05:
        GenSprXX_GenerateDolphins();
        break;
      case 0x06:
        GenSpr07_GenerateFish();
        break;
      case 0x07:
        GenSpr08_TurnOffRespawningSprite();
        break;
      case 0x08:
        GenSpr09_GenerateSuperKoopa();
        break;
      case 0x09:
        GenSpr0A_GenerateBubbles();
        break;
      case 0x0A:
        GenSpr0B_GenerateBullet();
        break;
      case 0x0B:
      case 0x0C:
        GenSpr0D_GenerateDiagnalBullets();
        break;
      case 0x0D:
        GenSpr0E_GenerateFire();
        break;
      case 0x0E:
        GenSpr0F_TurnOffGenerator();
        break;
      default:
        break;
      }
  }
}

void GenSpr08_TurnOffRespawningSprite() { // 02b02b
  ++timers.disappearing_sprite();
  timers.respawn_sprite() = 0;
}

void GenSpr0F_TurnOffGenerator() { // 02b032
  extra_state.gen_spr_spriteid_ref() = 0;
}

void GenSpr0E_GenerateFire() { // 02b036
  if ((counters.local_frames() & 0x7F) == 0) {
    int32 j = FindFreeNormalSpriteSlot_LowPriority();
    if (j >= 0) {
      AudioManager::PlaySfx3(23);
      Sprite(j).current_status() = 8;
      Sprite(j).spriteid() = -77;
      InitializeNormalSpriteRAMTables(j);
      uint8 r = GetRand();
      SetSprYPos(j, (mirror.current_layer1_ypos() + (r & 0x7F) + 32) & ~0xf);
      SetSprXPos(j, mirror.current_layer1_xpos() + 255);
      ++Sprite(j).table157c();
    }
  }
}

void GenSpr0B_GenerateBullet() { // 02b07c
  if ((counters.local_frames() & 0x7F) == 0) {
    int32 j = FindFreeNormalSpriteSlot_LowPriority();
    if (j >= 0) {
      AudioManager::PlaySfx3(9);
      Sprite(j).current_status() = 8;
      Sprite(j).spriteid() = 28;
      InitializeNormalSpriteRAMTables(j);
      uint8 r = GetRand();
      SetSprYPos(j, (mirror.current_layer1_ypos() + (r & 0x7F) + 32) & ~0xf);
      SetSprXPos(j, mirror.current_layer1_xpos() +
                        PAIR16(kGenSpr09_GenerateSuperKoopa_InitialXHi[r & 1],
                               kGenSpr09_GenerateSuperKoopa_InitialXLo[r & 1]));
      Sprite(j).table00c2() = r & 1;
    }
  }
}

void GenSpr0D_GenerateDiagnalBullets() { // 02b0cd
  if (!(counters.local_frames() & 1)) {
    uint8 v0;
    v0 = sprites.special_bullet_generator_timer()++;
    if (v0 == 0xA0) {
      sprites.special_bullet_generator_timer() = 0;
      AudioManager::PlaySfx3(9);
      int8 v1;
      v1 = kGenSpr0C_GenerateSurroundingBullets_DATA_02B0CB
          [extra_state.gen_spr_spriteid_ref() - 12];
      uint8 r13;
      r13 = kGenSpr0C_GenerateSurroundingBullets_DATA_02B0C9
          [extra_state.gen_spr_spriteid_ref() - 12];
      do {
        GenSpr0C_GenerateSurroundingBullets(r13);
        --r13;
        --v1;
      } while (v1 >= 0);
    }
  }
}

void GenSpr0C_GenerateSurroundingBullets(uint8 r13) { // 02b115
  int32 j = FindFreeNormalSpriteSlot_LowPriority();
  if (j >= 0) {
    Sprite(j).spriteid() = 28;
    Sprite(j).current_status() = 8;
    InitializeNormalSpriteRAMTables(j);
    SetSprXPos(j, mirror.current_layer1_xpos() +
                      kGenSpr0C_GenerateSurroundingBullets_InitialXLo[r13]);
    SetSprYPos(j, mirror.current_layer1_ypos() +
                      kGenSpr0C_GenerateSurroundingBullets_InitialYLo[r13]);
    Sprite(j).table00c2() =
        kGenSpr0C_GenerateSurroundingBullets_InitialFiringDirection[r13];
  }
}

void GenSpr07_GenerateFish() { // 02b15b
  if ((counters.local_frames() & 0x1F) == 0) {
    int32 j = FindFreeNormalSpriteSlot_LowPriority();
    if (j >= 0) {
      Sprite(j).current_status() = 8;
      Sprite(j).spriteid() = 23;
      InitializeNormalSpriteRAMTables(j);
      SetSprYPos(j, mirror.current_layer1_ypos() + 192);
      uint8 t;
      t = GetRand();
      uint8 v2;
      v2 = kGenSpr07_GenerateFish_DATA_02B153[t & 3];
      if (t & 0x80)
        v2 = ~v2;
      SetSprXPos(j, mirror.current_layer1_xpos() + v2);
      uint8 v3;
      v3 = kGenSpr07_GenerateFish_DATA_02B157[misc.random_byte2() & 3];
      if (t & 0x80)
        v3 = -v3;
      Sprite(j).xspeed() = v3;
      Sprite(j).yspeed() = -72;
    }
  }
}

void GenSpr09_GenerateSuperKoopa() { // 02b1bc
  if ((counters.local_frames() & 0x3F) == 0) {
    int32 j = FindFreeNormalSpriteSlot_LowPriority();
    if (j >= 0) {
      Sprite(j).current_status() = 8;
      Sprite(j).spriteid() = 113;
      InitializeNormalSpriteRAMTables(j);
      uint8 r = GetRand();
      uint8 v1;
      v1 = (r & 0x3F) + 32;
      SetSprYPos(j, mirror.current_layer1_ypos() + v1);
      Sprite(j).yspeed() = 40;
      SetSprXPos(j, mirror.current_layer1_xpos() +
                        PAIR16(kGenSpr09_GenerateSuperKoopa_InitialXHi[r & 1],
                               kGenSpr09_GenerateSuperKoopa_InitialXLo[r & 1]));
      Sprite(j).table157c() = r & 1;
    }
  }
}

void GenSpr0A_GenerateBubbles() { // 02b207
  if ((counters.local_frames() & 0x7F) == 0) {
    int32 j = FindFreeNormalSpriteSlot_LowPriority();
    if (j >= 0) {
      Sprite(j).current_status() = 8;
      Sprite(j).spriteid() = -99;
      InitializeNormalSpriteRAMTables(j);
      uint8 r = GetRand();
      uint8 v1;
      v1 = (r & 0x3F) + 32;
      SetSprYPos(j, mirror.current_layer1_ypos() + v1);
      SetSprXPos(j, mirror.current_layer1_xpos() +
                        PAIR16(kGenSpr09_GenerateSuperKoopa_InitialXHi[r & 1],
                               kGenSpr09_GenerateSuperKoopa_InitialXLo[r & 1]));
      Sprite(j).table157c() = r & 1;
      Sprite(j).table00c2() =
          kGenSpr0A_GenerateBubbles_DATA_02B25A[GetRand() & 3];
    }
  }
}

void GenSprXX_GenerateDolphins() { // 02b26c
  if ((counters.local_frames() & 0x1F) == 0) {
    uint8 v5;
    v5 = extra_state.gen_spr_spriteid_ref();
    uint8 j = kGenSprXX_GenerateDolphins_DATA_02B268[v5 - 5];
    uint8 r0;
    r0 = kGenSprXX_GenerateDolphins_DATA_02B26A[v5 - 5];
    while (Sprite(j).current_status()) {
      if (--j == r0) {
        j = FindFreeNormalSpriteSlot_HighPriority();
        if ((j & 0x80) != 0)
          return;
        break;
      }
    }
    Sprite(j).current_status() = 8;
    Sprite(j).spriteid() = 65;
    InitializeNormalSpriteRAMTables(j);
    uint8 v1;
    v1 = (GetRand() & 0x7F) + 64;
    SetSprYPos(j, mirror.current_layer1_ypos() + v1);
    Sprite(j).yspeed() =
        kGenSprXX_GenerateDolphins_InitialYSpeed[GetRand() & 3];
    SetSprXPos(j, mirror.current_layer1_xpos() +
                      PAIR16(kGenSprXX_GenerateDolphins_InitialXHi[v5 - 5],
                             kGenSprXX_GenerateDolphins_InitialXLo[v5 - 5]));
    Sprite(j).xspeed() = kGenSprXX_GenerateDolphins_InitialXSpeed[v5 - 5];
    ++Sprite(j).table151c();
  }
}

void GenSpr01_GenerateEerie() { // 02b2d6
  if ((counters.local_frames() & 0x3F) == 0) {
    int32 j = FindFreeNormalSpriteSlot_LowPriority();
    if (j >= 0) {
      Sprite(j).current_status() = 8;
      Sprite(j).spriteid() = 56;
      InitializeNormalSpriteRAMTables(j);
      uint8 v1;
      v1 = (GetRand() & 0x7F) + 64;
      SetSprYPos(j, mirror.current_layer1_ypos() + v1);
      uint8 v6;
      v6 = misc.random_byte2() & 1;
      SetSprXPos(j, mirror.current_layer1_xpos() +
                        PAIR16(kGenSpr01_GenerateEerie_InitialXHi[v6],
                               kGenSpr01_GenerateEerie_InitialXLo[v6]));
      Sprite(j).xspeed() = kGenSpr01_GenerateEerie_InitialXSpeed[v6];
    }
  }
}

void GenSpr02_GenParachuteEnemy() { // 02b329
  if ((counters.local_frames() & 0x7F) == 0) {
    int32 j = FindFreeNormalSpriteSlot_LowPriority();
    if (j >= 0) {
      Sprite(j).current_status() = 8;
      uint8 r = GetRand();
      uint8 v3;
      v3 = extra_state.gen_spr_spriteid_ref();
      if (r & 1)
        v3 += 3;
      Sprite(j).spriteid() =
          kGenSprXX_GenerateParachuteEnemies_SpriteToSpawn[v3 - 2];
      InitializeNormalSpriteRAMTables(j);
      SetSprYPos(j, mirror.current_layer1_ypos() - 32);
      SetSprXPos(j, mirror.current_layer1_xpos() + misc.random_byte1() + 48);
      uint8 t;
      t = Sprite(j).xpos_lo();
      Sprite(j).table1570() = t & 0xe;
      Sprite(j).xspeed() =
          kGenSprXX_GenerateParachuteEnemies_InitialXSpeed[(t >> 1) & 3];
    }
  }
}

void ProcessShooterSprites() { // 02b387
  if (!game_flags.sprites_locked()) {
    for (uint8 i = 7; (i & 0x80) == 0; --i) {
      sprites.current_slotid() = i;
      uint8 v1;
      v1 = ShooterSprite(i).spriteid();
      if (v1) {
        if (ShooterSprite(i).shoot_timer()) {
          uint8 a = ShooterSprite(i).spriteid();
          if (counters.global_frames() & 1)
            --ShooterSprite(i).shoot_timer();
          v1 = a;
        }
        ProcessShooterSprites_02B3AB(i, v1);
      }
    }
  }
}

void ProcessShooterSprites_Return02B3AA(uint8 k) { // 02b3aa
  ;
}

void ShooterSprite::Update(uint8 id) {
  switch ((uint8)(id - 1)) {
  case 0x00:
    ShooterSpr01_BulletBillShooter(index);
    break;
  case 0x01:
    ShooterSpr02_TorpedoShooter(index);
    break;
  case 0x02:
    ProcessShooterSprites_Return02B3AA(index);
    break;
  default:
    break;
  }
}

void ProcessShooterSprites_02B3AB(uint8 k, uint8 a) { // 02b3ab
  ShooterSprite(k).Update(a);
}

void ShooterSpr02_TorpedoShooter(uint8 k) { // 02b3b6
  if (!ShooterSprite(k).shoot_timer()) {
    ShooterSprite(k).shoot_timer() = 80;
    if (ShooterSprite(k).ypos_hi() ==
            (uint8)((ShooterSprite(k).ypos_lo() <
                     (uint8)mirror.current_layer1_ypos()) +
                    HIBYTE(mirror.current_layer1_ypos())) &&
        ShooterSprite(k).xpos_hi() ==
            (uint8)((ShooterSprite(k).xpos_lo() <
                     (uint8)mirror.current_layer1_xpos()) +
                    HIBYTE(mirror.current_layer1_xpos())) &&
        (uint8)(ShooterSprite(k).xpos_lo() - mirror.current_layer1_xpos() +
                16) >= 0x20) {
      int32 j = FindFreeNormalSpriteSlot_LowPriority();
      if (j >= 0) {
        Sprite(j).current_status() = 8;
        Sprite(j).spriteid() = 68;
        SetSprXPos(
            j, PAIR16(ShooterSprite(k).xpos_hi(), ShooterSprite(k).xpos_lo()));
        SetSprYPos(
            j, PAIR16(ShooterSprite(k).ypos_hi(), ShooterSprite(k).ypos_lo()));
        int32 v2 = j;
        InitializeNormalSpriteRAMTables(j);
        uint8 v3;
        v3 = CheckPlayerPositionRelativeToSprite_Bank23_X(j);
        Sprite(v2).table157c() = v3;
        uint8 r0;
        r0 = v3;
        Sprite(v2).decrementing_table1540() = 48;
        uint8 v4;
        v4 = 7;
        while (ExtSprite(v4).spriteid()) {
          if ((--v4 & 0x80) != 0)
            return;
        }
        ExtSprite(v4).spriteid() = 8;
        SetHiLo(&ExtSprite(v4).xpos_hi(), &ExtSprite(v4).xpos_lo(),
                PAIR16(ShooterSprite(k).xpos_hi(), ShooterSprite(k).xpos_lo()) +
                    8);
        SetHiLo(&ExtSprite(v4).ypos_hi(), &ExtSprite(v4).ypos_lo(),
                PAIR16(ShooterSprite(k).ypos_hi(), ShooterSprite(k).ypos_lo()) -
                    9);
        ExtSprite(v4).decrementing_table176f() = -112;
        ExtSprite(v4).xspeed() = kShooterSpr02_TorpedoShooter_InitialXSpeed[r0];
      }
    }
  }
}

void ShooterSpr01_BulletBillShooter(uint8 k) { // 02b466
  if (!ShooterSprite(k).shoot_timer()) {
    ShooterSprite(k).shoot_timer() = 96;
    if (ShooterSprite(k).ypos_hi() ==
            (uint8)((ShooterSprite(k).ypos_lo() <
                     (uint8)mirror.current_layer1_ypos()) +
                    HIBYTE(mirror.current_layer1_ypos())) &&
        ShooterSprite(k).xpos_hi() ==
            (uint8)((ShooterSprite(k).xpos_lo() <
                     (uint8)mirror.current_layer1_xpos()) +
                    HIBYTE(mirror.current_layer1_xpos())) &&
        (uint8)(ShooterSprite(k).xpos_lo() - mirror.current_layer1_xpos() +
                0x10) >= 0x10 &&
        (uint8)(player.xpos() - ShooterSprite(k).xpos_lo() + 0x11) >= 0x22) {
      int32 j = FindFreeNormalSpriteSlot_LowPriority();
      if (j >= 0) {
        AudioManager::PlaySfx3(9);
        Sprite(j).current_status() = 1;
        Sprite(j).spriteid() = 28;
        SetSprXPos(
            j, PAIR16(ShooterSprite(k).xpos_hi(), ShooterSprite(k).xpos_lo()));
        SetSprYPos(
            j,
            PAIR16(ShooterSprite(k).ypos_hi(), ShooterSprite(k).ypos_lo()) - 1);
        InitializeNormalSpriteRAMTables(j);
        ShooterSpr01_BulletBillShooter_ShowShooterSmoke(k);
      }
    }
  }
}

void ShooterSpr01_BulletBillShooter_ShowShooterSmoke(uint8 k) { // 02b4de
  uint8 v1;
  v1 = 3;
  while (SmokeSprite(v1).spriteid()) {
    if ((--v1 & 0x80) != 0)
      return;
  }
  SmokeSprite(v1).spriteid() = 1;
  SmokeSprite(v1).ypos_lo() = ShooterSprite(k).ypos_lo();
  SmokeSprite(v1).timer() = 27;
  SmokeSprite(v1).xpos_lo() =
      kShooterSpr01_BulletBillShooter_ShooterSmokeDispX
          [HIBYTE(player.xpos()) >=
           ((uint8)player.xpos() < ShooterSprite(k).xpos_lo()) +
               ShooterSprite(k).xpos_hi()] +
      ShooterSprite(k).xpos_lo();
}

void UpdateBounceSpritePosition_X(uint8 k) { // 02b51a
  UpdateBounceSpritePosition_Y(k + 4);
}

void UpdateBounceSpritePosition_Y(uint8 k) { // 02b526
  uint16 t;
  t = BounceSprite(k).sub_ypos() + (uint8)(16 * BounceSprite(k).yspeed());
  BounceSprite(k).sub_ypos() = t;
  AddHiLo(&BounceSprite(k).ypos_hi(), &BounceSprite(k).ypos_lo(),
          ((int8)BounceSprite(k).yspeed() >> 4) + (t >> 8));
}

void UpdateExtendedSpritePosition_X(uint8 k) { // 02b554
  UpdateExtendedSpritePosition_Y(k + 10);
}

void UpdateExtendedSpritePosition_Y(uint8 k) { // 02b560
  uint16 t;
  t = ExtSprite(k).sub_ypos() + (uint8)(16 * ExtSprite(k).yspeed());
  ExtSprite(k).sub_ypos() = t;
  AddHiLo(&ExtSprite(k).ypos_hi(), &ExtSprite(k).ypos_lo(),
          ((int8)ExtSprite(k).yspeed() >> 4) + (t >> 8));
}

void ProcessSpinningCoinSprites_UpdateSpinningCoinSpriteYPosition(
    uint8 k) { // 02b58e
  uint16 t;
  t = BlockCoinSprite(k).sub_ypos() + (uint8)(16 * BlockCoinSprite(k).yspeed());
  BlockCoinSprite(k).sub_ypos() = t;
  AddHiLo(&BlockCoinSprite(k).ypos_hi(), &BlockCoinSprite(k).ypos_lo(),
          ((int8)BlockCoinSprite(k).yspeed() >> 4) + (t >> 8));
}

void UpdateMinorExtendedSpritePosition_X(uint8 k) { // 02b5bc
  UpdateMinorExtendedSpritePosition_Y(k + 12);
}

void UpdateMinorExtendedSpritePosition_Y(uint8 k) { // 02b5c8
  uint16 t;
  t = MinorExtSprite(k).sub_ypos() + (uint8)(16 * MinorExtSprite(k).yspeed());
  MinorExtSprite(k).sub_ypos() = t;
  MinorExtSprite(k).ypos_lo() +=
      ((int8)MinorExtSprite(k).yspeed() >> 4) + (t >> 8);
}

void Spr070_Pokey(int32 k) { // 02b636
  Spr070_Pokey_Sub(k);
  uint8 v1;
  v1 = Sprite(k).table00c2();
  int8 v2;
  v2 = 4;
  uint8 v3;
  v3 = 0;
  do {
    int8 v4;
    v4 = v1 & 1;
    v1 >>= 1;
    if (v4)
      ++v3;
    --v2;
  } while (v2 >= 0);
  Sprite(k).property_bits1662() = kSpr070_Pokey_PokeyClipIndex[v3];
}

void Spr070_Pokey_Sub(int32 k) { // 02b672
  if (Sprite(k).table1534()) {
    GenericGFXRtDraw1Tile16x16(k);
    int8 v1;
    v1 = -118;
    if (Sprite(k).table00c2())
      v1 = -24;
    get_OamEnt(oam_state.buf(), Sprite(k).oamindex())[64].charnum = v1;
    if (Sprite(k).current_status() == 8) {
      UpdateNormalSpritePosition_Y(k);
      Sprite(k).yspeed() += 2;
      SubOffscreen_Bank02_Entry1(k);
    }
  } else {
    if (Sprite(k).current_status() == 8) {
      uint8 v2;
      v2 = Sprite(k).table00c2();
      if (!v2 || v2 >= 0x20) {
        Sprite(k).current_status() = 0;
        return;
      }
      if (!game_flags.sprites_locked()) {
        SubOffscreen_Bank02_Entry1(k);
        CheckPlayerToNormalSpriteCollision(k);
        if ((++Sprite(k).table1570() & 0x7F) == 0)
          Sprite(k).table157c() =
              CheckPlayerPositionRelativeToSprite_Bank23_X(k);
        Sprite(k).xspeed() = kSpr070_Pokey_XSpeed[Sprite(k).table157c()];
        UpdateNormalSpritePosition_X(k);
        UpdateNormalSpritePosition_Y(k);
        if (sign8(Sprite(k).yspeed() - 64))
          Sprite(k).yspeed() += 2;
        HandleNormalSpriteLevelCollision(k);
        if ((Sprite(k).table1588() & 4) != 0)
          Sprite(k).yspeed() = 0;
        if ((Sprite(k).table1588() & 3) != 0)
          Sprite(k).table157c() ^= 1;
        Spr070_Pokey_02B7AC(k);
        for (uint8 i = 0; i != 4; ++i) {
          if ((kSpr070_Pokey_DATA_02B653[i] & Sprite(k).table00c2()) == 0) {
            uint8 kb = Sprite(k).table00c2();
            uint8 r0;
            r0 = kSpr070_Pokey_DATA_02B657[i] & kb;
            Sprite(k).table00c2() =
                r0 | kSpr070_Pokey_DATA_02B65B[i] & (kb >> 1);
          }
        }
      }
    }
    GetDrawInfoRes drt;
    if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
      return;
    drt.y += 64;
    uint8 r2;
    r2 = Sprite(k).table00c2();
    uint8 r7;
    r7 = r2;
    uint8 r4;
    r4 = Sprite(k).table151c();
    uint8 r3;
    r3 = kSpr070_Pokey_DATA_02B665[Sprite(k).decrementing_table1540()];
    uint8 r5;
    r5 = 0;
    uint8 v4;
    v4 = Sprite(k).oamindex();
    for (int8 j = 4; j >= 0; j--) {
      uint8 v6;
      v6 = (j + (counters.local_frames() >> 3)) & 3;
      if (r7 == 1)
        v6 = 0;
      OamEnt *oam;
      oam = get_OamEnt(oam_state.buf(), v4);
      oam[64].xpos = kSpr070_Pokey_XDisp[v6] + drt.x;
      int32 v8 = j;
      int8 v9;
      v9 = r2 & 1;
      r2 >>= 1;
      if (v9) {
        v9 = r4 & 1;
        r4 >>= 1;
        if (!v9)
          r5 = r3;
        oam[64].ypos = drt.y - r5;
      }
      drt.y -= 16;
      int8 v10;
      v10 = -24;
      if (!(r2 & 1))
        v10 = -118;
      oam[64].charnum = v10;
      oam[64].flags = sprites.tile_priority() | 5;
      v4 += 4;
    }
    Spr070_Pokey_Bank02SpriteEntry(k, 2, 4);
  }
}

void Spr070_Pokey_Bank02SpriteEntry(int32 k, uint8 j, uint8 a) { // 02b7a7
  FinishOAMWrite(k, j, a);
}

void Spr070_Pokey_02B7AC(int32 k) { // 02b7ac
  uint8 v1;
  v1 = 9;
  while (1) {
    if (!((counters.global_frames() ^ v1) & 1) &&
        Sprite(v1).current_status() == 10) {
      CollInfo ci;
      Hitbox::GetSpriteClippingB(v1, &ci);
      Hitbox::GetSpriteClippingA(k, &ci);
      if (Hitbox::CheckContactLegacy(&ci))
        break;
    }
    if ((--v1 & 0x80) != 0)
      return;
  }
  if (!Sprite(k).decrementing_table1558()) {
    uint8 v2;
    v2 = Sprite(v1).ypos_lo() - Sprite(k).ypos_lo();
    sprites.second_tracked_sprite_index() = v1;
    uint8 r13;
    r13 = Spr070_Pokey_RemovePokeySegment(k, v2);
    Spr070_Pokey_02B82E(k, r13);
  }
}

uint8 Spr070_Pokey_RemovePokeySegment(int32 k, uint8 a) { // 02b7ed
  uint8 v2;
  v2 = 0;
  if (!sign8(a - 9)) {
    v2 = 1;
    if (!sign8(a - 25)) {
      v2 = 2;
      if (!sign8(a - 41)) {
        v2 = 3;
        if (!sign8(a - 57))
          v2 = 4;
      }
    }
  }
  uint8 v3;
  v3 = kSpr070_Pokey_PokeyUnsetBit[v2] & Sprite(k).table00c2();
  Sprite(k).table00c2() = v3;
  Sprite(k).table151c() = v3;
  uint8 r13;
  r13 = kSpr070_Pokey_DATA_02B829[v2];
  Sprite(k).decrementing_table1540() = 12;
  Sprite(k).decrementing_table1558() = 24;
  return r13;
}

void Spr070_Pokey_02B82E(int32 k, uint8 r13) { // 02b82e
  int32 j = FindFreeNormalSpriteSlot_HighPriority();
  if (j >= 0) {
    Sprite(j).current_status() = 2;
    Sprite(j).spriteid() = 112;
    SetSprXPos(j, GetSprXPos(k));
    InitializeNormalSpriteRAMTables(j);
    int32 v2 = sprites.second_tracked_sprite_index();
    SetSprYPos(j, GetSprYPos(v2));
    Sprite(j).xspeed() = (int8)Sprite(v2).xspeed() >> 1;
    Sprite(j).yspeed() = -32;
    Sprite(j).table00c2() = r13 & Sprite(k).table00c2();
    Sprite(j).table1534() = 1;
    GivePoints_Entry2(j, 1);
  }
}

void Spr044_TorpedoTed(int32 k) { // 02b88a
  uint8 v3;
  v3 = sprites.tile_priority();
  if (Sprite(k).decrementing_table1540())
    sprites.tile_priority() = 16;
  Spr044_TorpedoTed_Draw(k);
  sprites.tile_priority() = v3;
  if (!game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry1(k);
    CheckPlayerAndNormalSpriteCollisions(k);
    if (Sprite(k).decrementing_table1540()) {
      Sprite(k).yspeed() = 8;
      UpdateNormalSpritePosition_Y(k);
      Sprite(k).yspeed() = 16;
    } else {
      if ((counters.global_frames() & 3) == 0) {
        uint8 v1;
        v1 = Sprite(k).table157c();
        uint8 v2;
        v2 = Sprite(k).xspeed();
        if (v2 != kSpr044_TorpedoTed_MaxSpeed[v1])
          Sprite(k).xspeed() = kSpr044_TorpedoTed_Acceleration[v1] + v2;
      }
      UpdateNormalSpritePosition_X(k);
      UpdateNormalSpritePosition_Y(k);
      if (Sprite(k).yspeed() && (counters.global_frames() & 1) == 0)
        --Sprite(k).yspeed();
      if (((counters.local_frames() + k) & 7) == 0)
        Spr044_TorpedoTed_SpawnSmokePuffTrail(k);
    }
  }
}

void Spr044_TorpedoTed_Draw(int32 k) { // 02b8f7
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), drt.idx);
  oam[64].ypos = drt.y;
  oam[65].ypos = drt.y;
  uint8 r2;
  r2 = sprites.tile_priority() | Sprite(k).table15f6();
  uint8 v4;
  v4 = Sprite(k).table157c();
  oam[64].xpos = kSpr044_TorpedoTed_XDisp[v4] + drt.x;
  oam[65].xpos = kSpr044_TorpedoTed_XDisp[v4 + 1] + drt.x;
  int8 v5;
  v5 = r2 | kSpr044_TorpedoTed_Prop[v4];
  oam[64].flags = v5;
  oam[65].flags = v5;
  oam[64].charnum = 0x80;
  int8 v6;
  v6 = -126;
  if (!Sprite(k).decrementing_table1540()) {
    v6 = -96;
    if ((counters.local_frames() & 2) != 0)
      v6 = -126;
  }
  oam[65].charnum = v6;
  Spr070_Pokey_Bank02SpriteEntry(k, 2, 1);
}

void Spr044_TorpedoTed_SpawnSmokePuffTrail(int32 k) { // 02b952
  uint8 j = 3;
  while (SmokeSprite(j).spriteid()) {
    if ((--j & 0x80) != 0) {
      if ((--sprites.smoke_spr_copy_of_slot_to_overwrite() & 0x80) != 0)
        sprites.smoke_spr_copy_of_slot_to_overwrite() = 3;
      j = sprites.smoke_spr_copy_of_slot_to_overwrite();
      break;
    }
  }

  uint8 v2;
  v2 = Sprite(k).table157c();
  uint16 t1 = GetSprXPos(k) + PAIR16(kSpr044_TorpedoTed_DATA_02B950[v2],
                                     kSpr044_TorpedoTed_DATA_02B94E[v2]);
  uint16 t;
  t = t1 - mirror.current_layer1_xpos();
  if (t < 256) {
    SmokeSprite(j).spriteid() = 1;
    SmokeSprite(j).xpos_lo() = t1;
    SmokeSprite(j).ypos_lo() = Sprite(k).ypos_lo();
    SmokeSprite(j).timer() = 15;
  }
}

void UnusedGenTileFromSpr(int32 k, uint8 a) { // 02b9a4
  level.map16_to_generate() = a;
  level.xpos() = GetSprXPos(k);
  level.ypos() = GetSprYPos(k);
  GenerateTile();
}

void CheckPlayerToNormalSpriteColl_TurnSpritesIntoSilverCoins() { // 02b9bd
  counters.current_silver_coins() = 2;
  for (int i = SpritePool::LastIndex(); i >= 0; --i) {
    if (Sprite(i).current_status() >= 8 &&
        (Sprite(i).property_bits190f() & 0x40) == 0)
      CheckPlayerToNormalSpriteColl_02B9D9(i);
  }
}

void CheckPlayerToNormalSpriteColl_02B9D9(int32 j) { // 02b9d9
  Sprite(j).spriteid() = 33;
  Sprite(j).current_status() = 8;
  InitializeNormalSpriteRAMTables(j);
  Sprite(j).table15f6() = Sprite(j).table15f6() & 0xF1 | 2;
  Sprite(j).yspeed() = -40;
}

void CheckBerryTileCollisionWithYoshiTongue(CollInfo *ci) { // 02b9fa
  uint8 r15;
  r15 = 0;
  uint8 r4;
  r4 = ci->r1 & 0xF0;
  uint16 r9r1 = PAIR16(ci->r9, ci->r1);
  if (r9r1 < (g_lunar_magic ? lm.level_height() : 0x200)) {
    uint8 r13;
    r13 = ci->r9;
    HIBYTE(yoshi.ypos()) = ci->r9;
    if (ci->r8 < misc.screens_in_lvl()) {
      r4 |= ci->r0 >> 4;
      uint16 vv = GetLevelLayoutPtr_Horizontal(ci->r8 + (r15 ? 16 : 0));
      uint16 r5;
      r5 = PAIR16(r13, r4) + vv;
      level.currently_processed_map16_tile_lo() = g_ram[r5];
      if (!g_ram[r5 + 0x10000] &&
          level.currently_processed_map16_tile_lo() >= 0x45 &&
          level.currently_processed_map16_tile_lo() < 0x48) {
        yoshi.berry_being_eaten() =
            level.currently_processed_map16_tile_lo() - 68;
        int32 j = SpritePool::AllocateSlot(true);
        if (j < 0)
          return;
        Sprite(j).current_status() = 8;
        Sprite(j).spriteid() = 116;
        level.xpos() = PAIR16(ci->r8, ci->r0);
        SetSprXPos(j, level.xpos());
        level.ypos() = PAIR16(ci->r9, ci->r1);
        SetSprYPos(j, level.ypos());
        InitializeNormalSpriteRAMTables(j);
        ++Sprite(j).table160e();
        Sprite(j).property_bits1662() =
            Sprite(j).property_bits1662() & 0xF0 | 0xC;
        Sprite(j).property_bits167a() &= ~0x40;
        level.map16_to_generate() = 4;
        GenerateTile();
      }
    }
  }
}

void Spr035_Yoshi_DrawYoshisWings(int32 k, uint8 a) { // 02bb23
  uint8 r2;
  r2 = a;
  if (!CheckIfNormalSpriteOffScreen(k)) {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), 0xF8);
    uint16 xpos;
    xpos = GetSprXPos(k);
    uint8 r1;
    r1 = Sprite(k).ypos_lo();
    uint8 v2;
    v2 = r2 + 2 * Sprite(k).table157c();
    uint16 t;
    t = xpos +
        PAIR16(kSpr035_Yoshi_DATA_02BB0F[v2], kSpr035_Yoshi_DATA_02BB0B[v2]) -
        mirror.current_layer1_xpos();
    oam->xpos = t;
    if (t < 256) {
      oam->ypos =
          kSpr035_Yoshi_DATA_02BB13[v2] + r1 - mirror.current_layer1_ypos();
      oam->charnum = kSpr035_Yoshi_Tiles[v2];
      oam->flags = kSpr035_Yoshi_Prop[v2] | sprites.tile_priority();
      sprites.oamtile_size_buffer()[0xF8 >> 2] = kSpr035_Yoshi_TileSize[v2];
    }
  }
}

void SprXXX_Dolphins(int32 k) { // 02bb94
  SprXXX_Dolphins_Draw(k);
  if (!game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry2(k);
    UpdateNormalSpritePosition_Y(k);
    Sprite(k).table1528() = UpdateNormalSpritePosition_X(k);
    if ((int8)Sprite(k).yspeed() <= 62)
      ++Sprite(k).yspeed();
    if ((counters.global_frames() ^ k) & 1)
      HandleNormalSpriteLevelCollision(k);
    if ((Sprite(k).yspeed() & 0x80) != 0 || !Sprite(k).table164a())
      goto LABEL_15;
    uint8 v1;
    v1 = Sprite(k).yspeed();
    if (v1) {
      int8 v2;
      v2 = v1 - 8;
      Sprite(k).yspeed() = v2;
      if (v2 < 0)
        Sprite(k).yspeed() = 0;
    }
    if (!Sprite(k).table151c()) {
      uint8 v4;
      v4 = 2 * (Sprite(k).spriteid() - 65) + (Sprite(k).table00c2() & 1);
      uint8 v5;
      v5 = kSprXXX_Dolphins_XAcceleration[v4] + Sprite(k).xspeed();
      Sprite(k).xspeed() = v5;
      if (v5 != kSprXXX_Dolphins_MaxXSpeed[v4]) {
      LABEL_15:
        SolidSpriteBlock(k);
        return;
      }
      ++Sprite(k).table00c2();
    }
    Sprite(k).yspeed() = -64;
    goto LABEL_15;
  }
}

void SprXXX_Dolphins_Draw(int32 k) { // 02bc14
  GetDrawInfoRes drt;

  if (Sprite(k).spriteid() == 67) {
    Sprite(k).table157c() = (uint8)(counters.local_frames() & 4) >> 2;
    GenericGFXRtDraw2Tiles16x16sStacked_Sub(k);
  } else {
    if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
      return;
    uint8 r2;
    r2 = Sprite(k).xspeed();
    uint8 v2;
    v2 = drt.x;
    bool v3;
    v3 = __CFSHL__(r2, 1);
    r2 *= 2;
    if (v3) {
      OamEnt *oam;
      oam = get_OamEnt(oam_state.buf(), drt.idx);
      oam[64].xpos = drt.x;
      int8 v5;
      v5 = v2 + 16;
      oam[65].xpos = v5;
      oam[66].xpos = v5 + 8;
    } else {
      int8 v6;
      v6 = drt.x + 24;
      OamEnt *v7 = get_OamEnt(oam_state.buf(), drt.idx);
      v7[64].xpos = drt.x + 24;
      v6 -= 16;
      v7[65].xpos = v6;
      v7[66].xpos = v6 - 8;
    }
    OamEnt *v9 = get_OamEnt(oam_state.buf(), drt.idx);
    v9[64].ypos = drt.y;
    v9[65].ypos = drt.y;
    v9[66].ypos = drt.y;
    uint8 v10;
    v10 = (uint8)(counters.local_frames() & 8) >> 3;
    v9[64].charnum = kSprXXX_Dolphins_Tiles1[v10];
    v9[65].charnum = kSprXXX_Dolphins_Tiles2[v10];
    v9[66].charnum = kSprXXX_Dolphins_Tiles3[v10];
    int8 v11;
    v11 = sprites.tile_priority() | Sprite(k).table15f6();
    if (!v3)
      v11 |= 0x40;
    v9[64].flags = v11;
    v9[65].flags = v11;
    v9[66].flags = v11;
    Spr070_Pokey_Bank02SpriteEntry(k, 2, 2);
  }
}

void Spr0A5_Sparky(int32 k) { // 02bcdb
  CheckNormalSpriteToNormalSpriteCollision(k);
  if (!(game_flags.sprites_locked() | GetRand()))
    Sprite(k).decrementing_table1558() = 12;
  if (Sprite(k).spriteid() == 46) {
    uint8 v1;
    v1 = Sprite(k).table00c2();
    bool v2;
    if (Sprite(k).decrementing_table1564()) {
      v1 += 8;
      v2 = 0;
    } else {
      v2 = (counters.local_frames() & 8) != 0;
    }
    Sprite(k).table1602() =
        kSprXXX_WallFollowers_SpikeTopAnimationFramesOffset[v1] + v2;
    Sprite(k).table15f6() = kSprXXX_WallFollowers_SpikeTopDirection[v1] |
                            Sprite(k).table15f6() & 0x3F;
    GenericGFXRtDraw1Tile16x16(k);
  } else if (Sprite(k).spriteid() < 0xA5) {
    SprXXX_WallFollowers_UrchinDraw(k);
  } else {
    SprXXX_WallFollowers_SparkyDraw(k);
  }
  if (Sprite(k).current_status() != 8) {
    Sprite(k).table1528() = 0;
    Sprite(k).decrementing_table1558() = -1;
    return;
  }
  if (!game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry4(k);
    CheckPlayerToNormalSpriteCollision(k);
    uint8 v3;
    v3 = Sprite(k).spriteid();
    if (v3 == 46) {
      if ((uint8)(Sprite(k).ypos_lo() - mirror.current_layer1_ypos()) >= 0xE0)
        Sprite(k).current_status() = 0;
    } else if (v3 != 60 && v3 != 0xA5 && v3 != 0xA6) {
      if ((Sprite(k).table00c2() & 1) != 0) {
        if (Sprite(k).spriteid() != 59 && !Sprite(k).decrementing_table1540() ||
            (UpdateNormalSpritePosition_X(k), UpdateNormalSpritePosition_Y(k),
             HandleNormalSpriteLevelCollision(k),
             (Sprite(k).table1588() & 0xF) != 0)) {
          Sprite(k).xspeed() = -Sprite(k).xspeed();
          Sprite(k).yspeed() = -Sprite(k).yspeed();
          Sprite(k).decrementing_table1540() = 64;
          ++Sprite(k).table00c2();
        }
      } else if (!Sprite(k).decrementing_table1540()) {
        Sprite(k).decrementing_table1540() = 0x80;
        ++Sprite(k).table00c2();
      }
      return;
    }
    if (!Sprite(k).decrementing_table1540()) {
      uint8 v4;
      v4 = Sprite(k).table00c2();
      Sprite(k).yspeed() = kSprXXX_WallFollowers_DATA_02BCA7[v4];
      Sprite(k).xspeed() = kSprXXX_WallFollowers_DATA_02BC9F[v4];
      HandleNormalSpriteLevelCollision(k);
      if ((Sprite(k).table1588() & 0xF) == 0) {
        Sprite(k).decrementing_table1564() = 8;
        uint8 v5;
        v5 = 56;
        uint8 v6;
        v6 = Sprite(k).spriteid();
        if (v6 != 60) {
          v5 = 26;
          if (v6 == 0xA5)
            v5 = 13;
        }
        Sprite(k).decrementing_table1540() = v5;
      }
    }
    int8 v7;
    v7 = 32;
    uint8 v8;
    v8 = Sprite(k).spriteid();
    if (v8 != 60) {
      v7 = 16;
      if (v8 == 0xA5)
        v7 = 8;
    }
    if (v7 == Sprite(k).decrementing_table1540()) {
      uint8 v9;
      v9 = ++Sprite(k).table00c2();
      if (v9 == 4)
        Sprite(k).table00c2() = 0;
      if (v9 == 8)
        Sprite(k).table00c2() = 4;
    }
    if ((kSprXXX_WallFollowers_DATA_02BCAF[Sprite(k).table00c2()] &
         Sprite(k).table1588()) == 0)
      goto LABEL_49;
    Sprite(k).decrementing_table1564() = 8;
    int8 v10;
    v10 = --Sprite(k).table00c2();
    uint8 v11;
    if (v10 >= 0) {
      if (v10 != 3) {
      LABEL_49:;
        uint8 v12;
        v12 = Sprite(k).table00c2();
        Sprite(k).yspeed() = kSprXXX_WallFollowers_YSpeed[v12];
        Sprite(k).xspeed() = kSprXXX_WallFollowers_XSpeed[v12];
        if (Sprite(k).spriteid() == 0xA5) {
          Sprite(k).xspeed() *= 2;
          Sprite(k).yspeed() *= 2;
        }
        UpdateNormalSpritePosition_X(k);
        UpdateNormalSpritePosition_Y(k);
        return;
      }
      v11 = 7;
    } else {
      v11 = 3;
    }
    Sprite(k).table00c2() = v11;
    goto LABEL_49;
  }
}

void SprXXX_WallFollowers_SparkyDraw(int32 k) { // 02be4e
  GetDrawInfoRes drt;

  if (Sprite(k).spriteid() == 0xA5) {
    GenericGFXRtDraw1Tile16x16(k);
    uint8 v1;
    v1 = Sprite(k).oamindex();
    if (graphics.level_sprite_graphics_setting() == 2) {
      bool v2;
      v2 = (counters.local_frames() & 4) != 0;
      OamEnt *oam;
      oam = get_OamEnt(oam_state.buf(), v1);
      oam[64].charnum = -56;
      oam[64].flags =
          sprites.tile_priority() | kSprXXX_WallFollowers_FuzzyProp[v2];
    } else {
      OamEnt *v4 = get_OamEnt(oam_state.buf(), v1);
      v4[64].charnum = 10;
      v4[64].flags ^= 16 * (counters.local_frames() & 0xC);
    }
  } else {
    if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
      return;
    Sprite(k).oamindex() = drt.idx + 4;
    uint8 v6;
    v6 = drt.idx + 4;
    uint8 r3;
    r3 = counters.local_frames() & 4;
    uint8 v7;
    v7 = 3;
    do {
      OamEnt *v8 = get_OamEnt(oam_state.buf(), v6);
      v8[64].xpos = kSprXXX_WallFollowers_HotheadXDisp[v7] + drt.x;
      v8[64].ypos = kSprXXX_WallFollowers_HotheadYDisp[v7] + drt.y;
      uint8 v15;
      v15 = v7;
      uint8 v9;
      v9 = r3 | v7;
      v8[64].charnum = kSprXXX_WallFollowers_HotheadTiles[v9];
      v8[64].flags =
          sprites.tile_priority() | kSprXXX_WallFollowers_HotheadProp[v9];
      v6 += 4;
      v7 = v15 - 1;
    } while ((int8)v7 >= 0);
    int32 v10 = k;
    Spr070_Pokey_Bank02SpriteEntry(v10, 2, 3);
    uint8 v11;
    v11 = 9;
    if (Sprite(v10).decrementing_table1558())
      v11 = 25;
    uint8 r2;
    r2 = v11;
    uint8 v12;
    v12 = Sprite(v10).oamindex() - 4;
    Sprite(v10).oamindex() = v12;
    uint8 kc = v10;
    uint8 v13;
    v13 = Sprite(v10).table00c2();
    OamEnt *v14 = get_OamEnt(oam_state.buf(), v12);
    v14[64].xpos = kSprXXX_WallFollowers_HotheadEyesXDisp[v13] + drt.x;
    v14[64].ypos = kSprXXX_WallFollowers_HotheadEyesYDisp[v13] + drt.y;
    v14[64].charnum = r2;
    v14[64].flags = sprites.tile_priority() | 5;
    Spr070_Pokey_Bank02SpriteEntry(kc, 0, 0);
  }
}

void SprXXX_WallFollowers_UrchinDraw(int32 k) { // 02bf5c
  GetDrawInfoRes drt;

  if (!Sprite(k).decrementing_table163e()) {
    ++Sprite(k).table1528();
    Sprite(k).decrementing_table163e() = 12;
  }
  Sprite(k).table1602() =
      kSprXXX_WallFollowers_UrchinAnimationFrames[Sprite(k).table1528() & 3];
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r5;
  r5 = 0;
  uint8 r2;
  r2 = Sprite(k).table1602();
  uint8 r3;
  r3 = Sprite(k).decrementing_table1558();
  do {
    uint8 v2;
    v2 = r5;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSprXXX_WallFollowers_UrchinXDisp[r5] + drt.x;
    oam[64].ypos = kSprXXX_WallFollowers_UrchinYDisp[v2] + drt.y;
    oam[64].flags = kSprXXX_WallFollowers_UrchinProp[v2];
    uint8 v4;
    if (v2) {
      v4 = kSprXXX_WallFollowers_UrchinTiles[r2];
    } else {
      v4 = -54;
      if (r3)
        v4 = -52;
    }
    oam[64].charnum = v4;
    drt.idx += 4;
    ++r5;
  } while (r5 != 5);
  Spr070_Pokey_Bank02SpriteEntry(sprites.current_slotid(), 2, 4);
}

void Spr03D_RipVanFish(int32 k) { // 02bfcd
  bool v4;

  GenericGFXRtDraw1Tile16x16(k);
  if (!game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry1(k);
    CheckPlayerAndNormalSpriteCollisions(k);
    uint8 v10;
    v10 = Sprite(k).xspeed();
    uint8 v9;
    v9 = Sprite(k).yspeed();
    if (timers.star_power()) {
      Sprite(k).yspeed() = -Sprite(k).yspeed();
      Sprite(k).xspeed() = -Sprite(k).xspeed();
    }
    Spr03D_RipVanFish_SetFacingDirectionBasedOnSpeed(k);
    UpdateNormalSpritePosition_X(k);
    UpdateNormalSpritePosition_Y(k);
    HandleNormalSpriteLevelCollision(k);
    Sprite(k).yspeed() = v9;
    Sprite(k).xspeed() = v10;
    ++Sprite(k).table1570();
    if ((Sprite(k).table1588() & 3) != 0)
      Sprite(k).xspeed() = 0;
    if ((Sprite(k).table1588() & 0xC) != 0)
      Sprite(k).yspeed() = 0;
    if (!Sprite(k).table164a())
      Sprite(k).yspeed() = 16;
    uint8 v1;
    v1 = Sprite(k).table00c2();
    if (!v1)
      goto LABEL_13;
    if (v1 == 1) {
      while (1) {
        if ((counters.global_frames() & 1) != 0 ||
            (v4 = Sprite(k).table151c() == 1, --Sprite(k).table151c(), !v4)) {
          if ((counters.global_frames() & 7) == 0) {
            uint8 v5;
            v5 = CheckPlayerPositionRelativeToSprite_Bank23_X(k);
            uint8 v6;
            v6 = Sprite(k).xspeed();
            if (v6 != kSpr03D_RipVanFish_MaxSpeed[v5])
              Sprite(k).xspeed() = kSpr03D_RipVanFish_Acceleration[v5] + v6;
            uint8 v7;
            v7 = CheckPlayerPositionRelativeToSprite_Bank23_Y(k);
            uint8 v8;
            v8 = Sprite(k).yspeed();
            if (v8 != kSpr03D_RipVanFish_MaxSpeed[v7])
              Sprite(k).yspeed() = kSpr03D_RipVanFish_Acceleration[v7] + v8;
          }
          Sprite(k).table1602() = (Sprite(k).table1570() & 4) != 0;
          return;
        }
        Sprite(k).table00c2() = 0;
      LABEL_13:
        Sprite(k).yspeed() = 2;
        if ((counters.global_frames() & 3) == 0) {
          int8 v2;
          v2 = Sprite(k).xspeed();
          if (v2) {
            if (v2 >= 0)
              --Sprite(k).xspeed();
            else
              ++Sprite(k).xspeed();
          }
        }
        if ((Sprite(k).table1588() & 4) != 0) {
          Sprite(k).yspeed() = 0;
          Sprite(k).ypos_lo() &= 0xF0;
        }
        SpawnMusicNoteOrZ_Z(k);
        if (!game_flags.wake_up_rip_van_fish()) {
          if ((uint8)(player.xpos() - GetSprXPos(k) + 48) >= 0x60)
            break;
          if ((uint8)(player.ypos() - GetSprYPos(k) + 48) >= 0x60)
            break;
        }
        ++Sprite(k).table00c2();
        Sprite(k).table151c() = -1;
      }
      uint8 v3;
      v3 = 2;
      if ((Sprite(k).table1570() & 0x30) == 0)
        v3 = 3;
      Sprite(k).table1602() = v3;
    } else {
      Unreachable();
    }
  }
}

void SpawnMusicNoteOrZ_MusicNote(int32 k) { // 02c0cf
  uint8 v1;
  v1 = 8;
  if (Sprite(k).table157c())
    v1 = 9;
  SpawnMusicNoteOrZ_02C0DB(k, v1);
}

void SpawnMusicNoteOrZ_Z(int32 k) { // 02c0d9
  SpawnMusicNoteOrZ_02C0DB(k, 6);
}

void SpawnMusicNoteOrZ_02C0DB(int32 k, uint8 a) { // 02c0db
  if (!(Sprite(k).yoffscreen_flag() | Sprite(k).xoffscreen_flag()) &&
      (--Sprite(k).table1528() & 0x80) != 0) {
    Sprite(k).table1528() = 40;
    uint8 v3;
    v3 = 11;
    while (MinorExtSprite(v3).spriteid()) {
      if ((--v3 & 0x80) != 0) {
        if ((--sprites.mextspr_slot_to_overwrite() & 0x80) != 0)
          sprites.mextspr_slot_to_overwrite() = 11;
        v3 = sprites.mextspr_slot_to_overwrite();
        break;
      }
    }
    MinorExtSprite(v3).spriteid() = a;
    MinorExtSprite(v3).xpos_lo() = Sprite(k).xpos_lo() + 6;
    MinorExtSprite(v3).ypos_lo() = Sprite(k).ypos_lo();
    MinorExtSprite(v3).timer() = 127;
    MinorExtSprite(v3).xspeed() = -6;
  }
}

void Spr03D_RipVanFish_SetFacingDirectionBasedOnSpeed(int32 k) { // 02c126
  Sprite(k).table157c() = (Sprite(k).xspeed() & 0x80) != 0;
}

void Spr091_CharginChuck_State04_Digging(int32 k) { // 02c13a
  uint8 v1;
  v1 = Sprite(k).decrementing_table1558();
  if (v1) {
    if (v1 == 1) {
      Sprite(k).decrementing_table1540() = 48;
      Sprite(k).table1534() = 4;
      Sprite(k).table1570() = 0;
    }
    Sprite(k).table151c() = 2;
  } else {
    if (!Sprite(k).decrementing_table1540()) {
      uint8 v2;
      v2 = ++Sprite(k).table1534() & 3;
      Sprite(k).table1570() = v2;
      Sprite(k).decrementing_table1540() = kSpr091_CharginChuck_DATA_02C132[v2];
      if (v2 == 1) {
        if ((Sprite(k).table1534() & 0xC) == 0) {
          Sprite(k).decrementing_table1558() = 64;
          return;
        }
        Spr091_CharginChuck_02C19A(k);
      }
    }
    Sprite(k).table1602() =
        kSpr091_CharginChuck_DATA_02C136[Sprite(k).table1570()];
    Sprite(k).table151c() =
        kSpr091_CharginChuck_DATA_02C1F3[Sprite(k).table157c()];
  }
}

void Spr091_CharginChuck_02C19A(int32 k) { // 02c19a
  int32 j = FindFreeNormalSpriteSlot_HighPriority();
  if (j >= 0) {
    Sprite(j).current_status() = 8;
    Sprite(j).spriteid() = 72;
    uint8 r2;
    r2 = Sprite(k).table157c();
    uint16 r0w = GetSprXPos(k);
    InitializeNormalSpriteRAMTables(j);
    uint8 v2;
    v2 = r2;
    SetSprXPos(j,
               PAIR16(kSpr091_CharginChuck_DigginChuckRockInitialXPosHi[v2],
                      kSpr091_CharginChuck_DigginChuckRockInitialXPosLo[v2]) +
                   r0w);
    Sprite(j).xspeed() = kSpr091_CharginChuck_DigginChuckRockInitialXSpeed[v2];
    SetSprYPos(j, GetSprYPos(k) + 10);
    Sprite(j).yspeed() = -64;
    Sprite(j).decrementing_table1540() = 44;
  }
}

void Spr046_DigginChuck(int32 k) { // 02c1f5
  uint8 v1;
  v1 = Sprite(k).table187b();
  Spr091_CharginChuck_02C22C(k);
  if (!v1 && Sprite(k).table187b() && !Sprite(k).decrementing_table163e())
    Sprite(k).decrementing_table163e() = 40;
}

void Spr091_CharginChuck_02C22C(int32 k) { // 02c22c
  if (Sprite(k).current_status() != 8) {
    Sprite(k).table151c() =
        kSpr091_CharginChuck_DATA_02C213[(counters.local_frames() >> 2) & 3];
    Spr091_CharginChuck_Draw(k);
    return;
  }
  if (Sprite(k).decrementing_table15ac())
    Sprite(k).table1602() = 5;
  if ((Sprite(k).table1588() & 4) == 0 && (Sprite(k).yspeed() & 0x80) != 0 &&
      Sprite(k).table00c2() < 5)
    Sprite(k).table1602() = 6;
  Spr091_CharginChuck_Draw(k);
  if (!game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry1(k);
    Spr091_CharginChuck_ProcessPlayerInteraction(k);
    CheckNormalSpriteToNormalSpriteCollision(k);
    HandleNormalSpriteLevelCollision(k);
    if ((Sprite(k).table1588() & 8) != 0)
      Sprite(k).yspeed() = 16;
    if ((Sprite(k).table1588() & 3) != 0) {
      if (Sprite(k).yoffscreen_flag() | Sprite(k).xoffscreen_flag() ||
          !Sprite(k).table187b() ||
          (uint8)(Sprite(k).xpos_lo() - mirror.current_layer1_xpos() + 20) <
              0x1C ||
          (Sprite(k).table1588() & 0x40) != 0 ||
          level.copy_of_currently_processed_map16_tile_lo2() != 46 &&
              level.copy_of_currently_processed_map16_tile_lo2() != 30) {
        if ((Sprite(k).table1588() & 4) != 0) {
          Sprite(k).yspeed() = -64;
          UpdateNormalSpritePosition_Y(k);
        LABEL_25:
          UpdateNormalSpritePosition_Y(k);
          uint8 v1;
          v1 = 0;
          uint8 v2;
          v2 = Sprite(k).yspeed();
          if (Sprite(k).table164a()) {
            v1 = 1;
            if (sign8(v2)) {
              if (v2 < 0xE0)
                v2 = -32;
            }
          }
          int8 v3;
          v3 = kSpr091_CharginChuck_YAcceleration[v1] + v2;
          if (v3 >= 0 && (uint8)v3 >= kSpr091_CharginChuck_MaxYSpeed[v1])
            v3 = kSpr091_CharginChuck_MaxYSpeed[v1];
          if (v3 >= 0 && Sprite(k).table00c2() == 7)
            v3 += 3;
          Sprite(k).yspeed() = v3;
          switch (Sprite(k).table00c2()) {
          case 0x00:
            Spr091_CharginChuck_State00_LookingSideToSide(k);
            break;
          case 0x01:
            Spr091_CharginChuck_State01_Charging(k);
            break;
          case 0x02:
            Spr091_CharginChuck_State02_PrepareToCharge(k);
            break;
          case 0x03:
            Spr091_CharginChuck_State03_Hurt(k);
            break;
          case 0x04:
            Spr091_CharginChuck_State04_Digging(k);
            break;
          case 0x05:
            Spr091_CharginChuck_State05_PrepareToJumpOrSplit(k);
            break;
          case 0x06:
            Spr091_CharginChuck_State06_Jumping(k);
            break;
          case 0x07:
            Spr091_CharginChuck_State07_LandFromJump(k);
            break;
          case 0x08:
            Spr091_CharginChuck_State08_Clappin(k);
            break;
          case 0x09:
            Spr091_CharginChuck_State09_Puntin(k);
            break;
          case 0x0A:
            Spr091_CharginChuck_State0A_Pitchin(k);
            break;
          case 0x0B:
            Spr091_CharginChuck_State0B_WaitToWhistle(k);
            break;
          case 0x0C:
            Spr091_CharginChuck_State0C_Whistlin(k);
            break;
          default:
            break;
          }
          return;
        }
      LABEL_23:
        if ((Sprite(k).table1588() & 4) != 0)
          Spr091_CharginChuck_02C579(k);
        goto LABEL_25;
      }
      if ((Sprite(k).table1588() & 4) == 0)
        goto LABEL_23;
      uint16 v5;
      v5 = level.xpos();
      uint16 v4;
      v4 = level.ypos();
      SpawnBrickPieces(level.ypos());
      level.map16_to_generate() = 2;
      GenerateTile();
      LOBYTE(level.ypos()) = v4 - 16;
      HIBYTE(level.ypos()) = HIBYTE(v4) - ((uint8)v4 < 0x10);
      level.xpos() = v5;
      SpawnBrickPieces(HIBYTE(v5));
      level.map16_to_generate() = 2;
      GenerateTile();
    }
    UpdateNormalSpritePosition_X(k);
    goto LABEL_23;
  }
}

void Spr091_CharginChuck_State0B_WaitToWhistle(int32 k) { // 02c356
  Sprite(k).table1602() = 3;
  if (Sprite(k).table164a()) {
    if ((uint8)(player.xpos() - GetSprXPos(k) + 48) < 0x60)
      Sprite(k).table00c2() = 12;
  }
  Spr091_CharginChuck_02C556(k);
}

void Spr091_CharginChuck_State0C_Whistlin(int32 k) { // 02c37b
  if ((counters.local_frames() & 0x3F) == 0)
    AudioManager::PlaySfx3(30);
  uint8 v1;
  v1 = 3;
  if ((counters.local_frames() & 0x30) != 0)
    v1 = 6;
  Sprite(k).table1602() = v1;
  Sprite(k).table151c() =
      kSpr091_CharginChuck_DATA_02C373[(counters.local_frames() >> 2) & 7];
  if ((Sprite(k).xpos_lo() & 0x10) != 0)
    extra_state.gen_spr_spriteid_ref() = 9;
  game_flags.wake_up_rip_van_fish() = 9;
}

void Spr091_CharginChuck_State0A_Pitchin(int32 k) { // 02c3cb
  if (Sprite(k).table1534()) {
    uint8 v1;
    v1 = Sprite(k).decrementing_table1540();
    if (v1) {
      uint8 v2;
      v2 = Sprite(k).decrementing_table1540();
      if (v1 >= 0x20 && v1 < 0x30)
        Sprite(k).yspeed() = 0;
      Sprite(k).table1602() = kSpr091_CharginChuck_DATA_02C3BB[v1 >> 2];
      if (v2 == 38)
        Spr091_CharginChuck_02C466(k);
    } else {
      Sprite(k).table1534() = 0;
    }
  } else {
    if ((int8)(player.ypos() - GetSprYPos(k)) <= -49) {
      Sprite(k).yspeed() = -56;
      Sprite(k).decrementing_table1540() = 62;
      ++Sprite(k).table1534();
    }
    if ((counters.global_frames() & 7) == 0 &&
        Sprite(k).decrementing_table1540())
      ++Sprite(k).decrementing_table1540();
    if ((counters.local_frames() & 0x3F) == 0)
      Spr091_CharginChuck_02C556(k);
    if (!Sprite(k).decrementing_table1540())
      Sprite(k).decrementing_table1540() =
          kSpr091_CharginChuck_DATA_02C3B3[Sprite(k).table187b()];
    if (Sprite(k).decrementing_table1540() >= 0x40) {
      Sprite(k).table1602() = kSpr091_CharginChuck_DATA_02C3B7
          [((uint8)(Sprite(k).decrementing_table1540() - 64) >> 3) & 3];
      if ((Sprite(k).decrementing_table1540() & 0x1F) == 6) {
        Spr091_CharginChuck_02C466(k);
        Sprite(k).decrementing_table1558() = 8;
      }
    } else {
      Sprite(k).table1602() = 0;
    }
  }
}

void Spr091_CharginChuck_02C466(int32 k) { // 02c466
  if (!(Sprite(k).yoffscreen_flag() | Sprite(k).decrementing_table1558())) {
    uint8 j = 7;
    while (ExtSprite(j).spriteid()) {
      if ((--j & 0x80) != 0)
        return;
    }
    ExtSprite(j).spriteid() = 13;
    uint16 r0w = GetSprXPos(k);
    SetHiLo(&ExtSprite(j).ypos_hi(), &ExtSprite(j).ypos_lo(), GetSprYPos(k));
    uint8 v2;
    v2 = Sprite(k).table157c();
    SetHiLo(&ExtSprite(j).xpos_hi(), &ExtSprite(j).xpos_lo(),
            PAIR16(kSpr091_CharginChuck_BaseballInitialXPosHi[v2],
                   kSpr091_CharginChuck_BaseballInitialXPosLo[v2]) +
                r0w);
    ExtSprite(j).xspeed() = kSpr091_CharginChuck_BaseballInitialXSpeed[v2];
  }
}

void Spr091_CharginChuck_State09_Puntin(int32 k) { // 02c4bd
  Sprite(k).table1602() = 0;
  uint8 v1;
  v1 = (counters.global_frames() + 8 * k) & 0x7F;
  if (!v1) {
    Spr091_CharginChuck_02C556(k);
    SpawnFootball(k);
  }
  if (v1 < 0x20)
    Sprite(k).table1602() = kSpr091_CharginChuck_DATA_02C4B5[v1 >> 2];
}

void Spr091_CharginChuck_State08_Clappin(int32 k) { // 02c4e3
  Spr091_CharginChuck_02C556(k);
  uint8 v1;
  v1 = 6;
  if ((int8)(Sprite(k).yspeed() + 16) >= 0 && Sprite(k).table160e()) {
    if (!sprites.decrementing_table1fe2()[k]) {
      AudioManager::PlaySfx3(25);
      sprites.decrementing_table1fe2()[k] = 32;
    }
    v1 = 7;
  }
  Sprite(k).table1602() = v1;
  if ((Sprite(k).table1588() & 4) != 0) {
    Sprite(k).table160e() = 0;
    Sprite(k).table1602() = 4;
    if (!Sprite(k).decrementing_table1540()) {
      Sprite(k).decrementing_table1540() = 32;
      Sprite(k).yspeed() = -16;
      if ((int8)(player.ypos() - GetSprYPos(k)) <= -49) {
        Sprite(k).yspeed() = -64;
        ++Sprite(k).table160e();
        AudioManager::PlaySfx3(8);
      }
    }
  }
}

void Spr091_CharginChuck_State06_Jumping(int32 k) { // 02c53c
  Sprite(k).table1602() = 6;
  if ((Sprite(k).table1588() & 4) != 0) {
    Spr091_CharginChuck_02C579(k);
    Spr091_CharginChuck_02C556(k);
    Sprite(k).decrementing_table1540() = 8;
    ++Sprite(k).table00c2();
  }
}

void Spr091_CharginChuck_02C556(int32 k) { // 02c556
  uint8 v1;
  v1 = CheckPlayerPositionRelativeToSprite_Bank23_X(k);
  Sprite(k).table157c() = v1;
  Sprite(k).table151c() = kSpr091_CharginChuck_DATA_02C639[v1];
}

void Spr091_CharginChuck_State07_LandFromJump(int32 k) { // 02c564
  Sprite(k).table1602() = 3;
  if (Sprite(k).decrementing_table1540()) {
    Spr091_CharginChuck_02C579(k);
  } else if ((Sprite(k).table1588() & 4) != 0) {
    Sprite(k).table00c2() = 5;
    Spr091_CharginChuck_02C579(k);
  }
}

void Spr091_CharginChuck_02C579(int32 k) { // 02c579
  Sprite(k).xspeed() = 0;
  Sprite(k).yspeed() = 0;
}

void Spr091_CharginChuck_State05_PrepareToJumpOrSplit(int32 k) { // 02c582
  Spr091_CharginChuck_02C556(k);
  uint8 v1;
  v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    if (v1 == 1) {
      if (Sprite(k).spriteid() == 0x93) {
        Sprite(k).xspeed() = kSpr091_CharginChuck_JumpingInitialXSpeed
            [CheckPlayerPositionRelativeToSprite_Bank23_X(k)];
        Sprite(k).yspeed() = -80;
        Sprite(k).table00c2() = 6;
        AudioManager::PlaySfx3(8);
      } else {
        Sprite(k).table00c2() = 0;
        Sprite(k).decrementing_table1540() = 80;
        AudioManager::PlaySfx1(16);
        misc.scratch7e185e() = 0;
        Spr091_CharginChuck_02C5BC(k);
        ++misc.scratch7e185e();
        Spr091_CharginChuck_02C5BC(k);
      }
    } else {
      Sprite(k).table1602() = 9;
    }
  } else {
    Spr091_CharginChuck_02C602(k);
  }
}

void Spr091_CharginChuck_02C5BC(int32 k) { // 02c5bc
  int32 j = FindFreeNormalSpriteSlot_HighPriority();
  if (j >= 0) {
    Sprite(j).current_status() = 8;
    Sprite(j).spriteid() = -111;
    SetSprXPos(j, GetSprXPos(k));
    SetSprYPos(j, GetSprYPos(k));
    InitializeNormalSpriteRAMTables(j);
    Sprite(j).xspeed() =
        kSpr091_CharginChuck_SplittingInitialXSpeed[misc.scratch7e185e()];
    Sprite(j).yspeed() = -56;
    Sprite(j).decrementing_table1540() = 80;
  }
  Sprite(k).table1602() = 9;
}

void Spr091_CharginChuck_02C602(int32 k) { // 02c602
  Sprite(k).table157c() = CheckPlayerPositionRelativeToSprite_Bank23_X(k);
  if ((uint8)(player.xpos() - GetSprXPos(k) + 80) >= 0xA0) {
    Sprite(k).table1602() = 3;
    if ((counters.global_frames() & 0x3F) == 0)
      Sprite(k).yspeed() = -32;
  } else {
    Sprite(k).decrementing_table1540() = 64;
  }
}

void Spr091_CharginChuck_02C628(int32 k) { // 02c628
  Sprite(k).decrementing_table15ac() = 8;
}

void Spr091_CharginChuck_State00_LookingSideToSide(int32 k) { // 02c63b
  Sprite(k).table1602() = 3;
  Sprite(k).table187b() = 0;
  if ((Sprite(k).decrementing_table1540() & 0xF) == 0) {
    if ((uint8)(player.ypos() - GetSprYPos(k) + 40) < 0x50) {
      Spr091_CharginChuck_02C556(k);
      ++Sprite(k).table187b();
    LABEL_4:
      Sprite(k).table00c2() = 2;
      Sprite(k).decrementing_table1540() = 24;
      return;
    }
  }
  if (!Sprite(k).decrementing_table1540()) {
    Sprite(k).table157c() ^= 1;
    goto LABEL_4;
  }
  if ((counters.local_frames() & 3) != 0)
    goto LABEL_10;
  uint8 v1;
  v1 = Sprite(k).table1534() & 1;
  if ((uint8)(kSpr091_CharginChuck_DATA_02C666[v1] + Sprite(k).table1594()) <
      0xB) {
    Sprite(k).table1594() += kSpr091_CharginChuck_DATA_02C666[v1];
  LABEL_10:
    Sprite(k).table151c() =
        kSpr091_CharginChuck_DATA_02C62E[Sprite(k).table1594()];
    return;
  }
  ++Sprite(k).table1534();
}

void Spr091_CharginChuck_State01_Charging(int32 k) { // 02c6a7
  if ((uint8)(player.ypos() - GetSprYPos(k) + 48) < 0x60 &&
      CheckPlayerPositionRelativeToSprite_Bank23_X(k) ==
          Sprite(k).table157c()) {
    Sprite(k).decrementing_table1540() = 32;
    Sprite(k).table187b() = 32;
  }
  if (!Sprite(k).decrementing_table1540()) {
    Sprite(k).table00c2() = 0;
    Spr091_CharginChuck_02C628(k);
    Sprite(k).decrementing_table1540() = GetRand() & 0x3F | 0x40;
  }
  uint8 v1;
  v1 = Sprite(k).table157c();
  Sprite(k).table151c() = kSpr091_CharginChuck_DATA_02C639[v1];
  if ((Sprite(k).table1588() & 4) != 0) {
    if (Sprite(k).table187b()) {
      if ((counters.local_frames() & 7) == 0)
        AudioManager::PlaySfx1(1);
      v1 += 2;
    }
    Sprite(k).xspeed() = kSpr091_CharginChuck_ChargingXSpeed[v1];
  }
  uint8 v2;
  v2 = counters.global_frames();
  if (!Sprite(k).table187b())
    v2 = counters.global_frames() >> 1;
  Sprite(k).table1602() = kSpr091_CharginChuck_DATA_02C6A3[(v2 >> 1) & 3];
}

void Spr091_CharginChuck_State02_PrepareToCharge(int32 k) { // 02c726
  Sprite(k).table1602() = 3;
  if (!Sprite(k).decrementing_table1540()) {
    Spr091_CharginChuck_02C628(k);
    Sprite(k).table00c2() = 1;
    Sprite(k).decrementing_table1540() = 64;
  }
}

void Spr091_CharginChuck_State03_Hurt(int32 k) { // 02c74a
  uint8 v1;
  v1 = Sprite(k).table1570();
  if (Sprite(k).decrementing_table1540()) {
  LABEL_4:
    Sprite(k).table1602() = kSpr091_CharginChuck_DATA_02C73D[v1];
    uint8 v2;
    v2 = 2;
    if (v1 == 5)
      v2 = ((counters.local_frames() >> 1) & 2) + 1;
    Sprite(k).table151c() = v2;
    return;
  }
  ++Sprite(k).table1570();
  if (++v1 != 7) {
    Sprite(k).decrementing_table1540() =
        kSpr091_CharginChuck_HurtAnimationFrameCounter[v1 - 1];
    goto LABEL_4;
  }
  if (Sprite(k).spriteid() == 0x94) {
    Sprite(k).table00c2() = 12;
  } else {
    if (Sprite(k).spriteid() == 70)
      Sprite(k).spriteid() = -111;
    Sprite(k).decrementing_table1540() = 48;
    Sprite(k).table00c2() = 2;
    ++Sprite(k).table187b();
    Spr091_CharginChuck_02C556(k);
  }
}

void Spr091_CharginChuck_ProcessPlayerInteraction(int32 k) { // 02c79d
  if (!Sprite(k).decrementing_table1564() &&
      CheckPlayerToNormalSpriteCollision(k) & 1) {
    if (timers.star_power()) {
      Sprite(k).yspeed() = -48;
    LABEL_5:
      Sprite(k).xspeed() = 0;
      Sprite(k).current_status() = 2;
      AudioManager::PlaySfx1(3);
      GivePoints(k, 3);
      return;
    }
    if (sign8(player.ypos() - GetSprYPos(k) + 20)) {
      Sprite(k).decrementing_table1564() = 5;
      AudioManager::PlaySfx1(2);
      SpawnContactEffectFromAbove(k);
      BoostMarioSpeed();
      Sprite(k).decrementing_table163e() = 0;
      if (Sprite(k).table00c2() != 3) {
        if (++Sprite(k).table1528() >= 3) {
          Sprite(k).yspeed() = 0;
          goto LABEL_5;
        }
        AudioManager::PlaySfx3(40);
        Sprite(k).table00c2() = 3;
        Sprite(k).decrementing_table1540() = 3;
        Sprite(k).table1570() = 0;
        player.xspeed() = kSpr091_CharginChuck_StompKnockbackXSpeed
            [CheckPlayerPositionRelativeToSprite_Bank23_X(k)];
      }
    } else if (!player.riding_yoshi_flag()) {
      DamagePlayer_Hurt();
    }
  }
}

void Spr091_CharginChuck_Draw(int32 k) { // 02c81a
  GetDrawInfoRes drt;
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  PointU8 pt;
  pt = Spr091_CharginChuck_DrawHead(k, PointU8{.x = drt.x, .y = drt.y});
  Spr091_CharginChuck_DrawBody(k, pt);
  Spr091_CharginChuck_DrawExtraTiles(k, pt);
  Spr091_CharginChuck_DrawDigginChuckExtraTiles(k, pt);
  Spr070_Pokey_Bank02SpriteEntry(k, 0xFF, 4);
}

PointU8 Spr091_CharginChuck_DrawHead(int32 k, PointU8 pt) { // 02c88c
  uint8 r7;
  r7 = 0;
  uint8 v1;
  v1 = Sprite(k).table1602();
  uint8 r4;
  r4 = v1;
  bool v2;
  v2 = 0;
  if (v1 == 9) {
    uint8 v3;
    v3 = Sprite(k).decrementing_table1540();
    v2 = v3 < 0x20;
    uint8 v4;
    v4 = v3 - 32;
    v2 = !v2;
    if (v2) {
      r7 = v4 >> 5;
      v2 = (v4 & 2) != 0;
    }
  }
  pt.x += v2;
  uint8 r2;
  r2 = Sprite(k).table151c();
  uint8 r3;
  r3 = Sprite(k).table157c();
  uint8 r8;
  r8 = sprites.tile_priority() | Sprite(k).table15f6();
  uint8 r5;
  r5 = Sprite(k).oamindex();
  uint8 v5;
  v5 = kSpr091_CharginChuck_HeadOAMIndexOffset[v1] + r5;
  uint8 v6;
  v6 = kSpr091_CharginChuck_HeadXDisp[r4];
  if (!r3)
    v6 = -v6;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v5);
  oam[64].xpos = pt.x + v6;
  oam[64].ypos = kSpr091_CharginChuck_HeadYDisp[r4] + pt.y - r7;
  int v8;
  v8 = r2;
  oam[64].flags = r8 | kSpr091_CharginChuck_HeadProp[r2];
  oam[64].charnum = kSpr091_CharginChuck_HeadTiles[v8];
  sprites.oamtile_size_buffer()[(v5 >> 2) + 64] = 2;
  return pt;
}

void Spr091_CharginChuck_DrawBody(int32 k, PointU8 pt) { // 02ca27
  uint8 r2;
  r2 = Sprite(k).table151c();
  uint8 r3;
  r3 = Sprite(k).table157c();
  uint8 r4;
  r4 = Sprite(k).table1602();
  uint8 r5;
  r5 = Sprite(k).oamindex();
  uint8 r6;
  r6 = 0;
  uint8 v0;
  v0 = r4;
  if (!r3) {
    v0 = r4 + 26;
    r6 = 64;
  }
  uint8 v1;
  v1 = r5 + kSpr091_CharginChuck_BodyOAMIndexOffset[r4];
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v1);
  oam[64].xpos = kSpr091_CharginChuck_BodyXDisp1[v0] + pt.x;
  oam[65].xpos = kSpr091_CharginChuck_BodyXDisp2[v0] + pt.x;
  uint8 v3;
  v3 = r4;
  int v4;
  v4 = r4;
  oam[64].ypos = kSpr091_CharginChuck_BodyYDisp1[r4] + pt.y;
  oam[65].ypos = pt.y;
  oam[64].charnum = kSpr091_CharginChuck_BodyTiles1[v4];
  oam[65].charnum = kSpr091_CharginChuck_BodyTiles2[v3];
  uint8 r8;
  r8 = sprites.tile_priority() | Sprite(k).table15f6();
  int8 v5;
  v5 = r6 | r8;
  oam[64].flags = kSpr091_CharginChuck_BodyProp1[v3] ^ (r6 | r8);
  oam[65].flags = kSpr091_CharginChuck_BodyProp2[v3] ^ v5;
  v1 >>= 2;
  sprites.oamtile_size_buffer()[v1 + 64] =
      kSpr091_CharginChuck_BodyTileSize1[v3];
  sprites.oamtile_size_buffer()[v1 + 65] = 2;
}

void Spr091_CharginChuck_DrawExtraTiles(int32 k, PointU8 pt) { // 02ca9d
  uint8 r2;
  r2 = Sprite(k).table151c();
  uint8 r3;
  r3 = Sprite(k).table157c();
  uint8 r4;
  r4 = Sprite(k).table1602();
  uint8 r5;
  r5 = Sprite(k).oamindex();
  uint8 v1;
  v1 = r4;
  if (r4 >= 0x14) {
    r2 = r4;
    if (!Sprite(k).table157c())
      v1 = r4 + 6;
    uint8 v16;
    v16 = r5 + 8;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), (uint8)(r5 + 8));
    oam[64].xpos = kSpr091_CharginChuck_BaseballXDisp[v1 - 20] + pt.x;
    uint8 v18;
    v18 = kSpr091_CharginChuck_BaseballYDisp[r2 - 20];
    if (v18) {
      oam[64].ypos = pt.y + v18;
      oam[64].charnum = -83;
      oam[64].flags = sprites.tile_priority() | 9;
      sprites.oamtile_size_buffer()[(v16 >> 2) + 64] = 0;
    }
  } else if (r4 == 18 || r4 == 19) {
    uint8 v10;
    v10 = r5;
    uint8 v11;
    v11 = Sprite(k).table157c();
    OamEnt *v12 = get_OamEnt(oam_state.buf(), r5);
    v12[64].xpos = pt.x + ((8 * v11) ^ 8);
    v12[65].xpos = pt.x + 8 * v11;
    v12[64].charnum = 28;
    v12[65].charnum = 29;
    int8 v13;
    v13 = pt.y - 8;
    v12[64].ypos = pt.y - 8;
    v12[65].ypos = v13;
    int8 v14;
    v14 =
        sprites.tile_priority() | kSpr091_CharginChuck_CharginShoulderProp[v11];
    v12[64].flags = v14;
    v12[65].flags = v14;
    uint8 v15;
    v15 = v10 >> 2;
    sprites.oamtile_size_buffer()[v15 + 64] = 0;
    sprites.oamtile_size_buffer()[v15 + 65] = 0;
  } else {
    uint8 v2;
    v2 = r4 - 6;
    if ((uint8)(r4 - 6) < 2) {
      uint8 v3;
      v3 = r4 - 6;
      uint8 v4;
      v4 = r5;
      OamEnt *v5 = get_OamEnt(oam_state.buf(), r5);
      v5[64].xpos = kSpr091_CharginChuck_JumpinChuckLeftHandXDisp[v2] + pt.x;
      v5[65].xpos = kSpr091_CharginChuck_JumpinChuckRightHandXDisp[v2] + pt.x;
      int8 v6;
      v6 = kSpr091_CharginChuck_JumpinChuckHandsYDisp[v2] + pt.y;
      v5[64].ypos = v6;
      v5[65].ypos = v6;
      uint8 v7;
      v7 = kSpr091_CharginChuck_JumpinChuckHandTiles[v3];
      v5[64].charnum = v7;
      v5[65].charnum = v7;
      uint8 r8;
      r8 = sprites.tile_priority() | Sprite(k).table15f6();
      uint8 v8;
      v8 = r8;
      v5[64].flags = r8;
      v5[65].flags = v8 | 0x40;
      v4 >>= 2;
      uint8 v9;
      v9 = kSpr091_CharginChuck_JumpinChuckHandTileSize[v3];
      sprites.oamtile_size_buffer()[v4 + 64] = v9;
      sprites.oamtile_size_buffer()[v4 + 65] = v9;
    }
  }
}

void Spr091_CharginChuck_DrawDigginChuckExtraTiles(int32 k,
                                                   PointU8 pt) { // 02cba1
  if (Sprite(k).spriteid() == 70) {
    uint8 v1;
    v1 = Sprite(k).table1602();
    uint8 v2;
    if (v1 == 5) {
      v2 = 1;
    } else {
      if (v1 < 0xE)
        return;
      v2 = v1 - 14;
    }
    uint8 r2;
    r2 = v2;
    uint8 v3;
    v3 = Sprite(k).oamindex() + 12;
    uint8 v4;
    v4 = Sprite(k).table157c() | (2 * v2);
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v3);
    oam[64].xpos = kSpr091_CharginChuck_DigginChuckXDisp[v4] + pt.x;
    oam[64].flags =
        sprites.tile_priority() | kSpr091_CharginChuck_DigginChuckProp[v4 & 1];
    uint8 v6;
    v6 = r2;
    int v7;
    v7 = r2;
    oam[64].ypos = kSpr091_CharginChuck_DigginChuckYDisp[r2] + pt.y;
    oam[64].charnum = kSpr091_CharginChuck_DigginChuckTiles[v7];
    sprites.oamtile_size_buffer()[(v3 >> 2) + 64] =
        kSpr091_CharginChuck_DigginChuckTileSize[v6];
  }
}

void Spr091_CharginChuck_Return02CBFC() { // 02cbfc
  ;
}

void Spr088_WingedCage_Init(int32 k) { // 02cbfd
  ;
}

void Spr088_WingedCage(int32 k) { // 02cbfe
  if (!game_flags.sprites_locked())
    ++Sprite(k).table1570();
  Spr088_WingedCage_Draw(k);
  Spr088_WingedCage_SyncLayer3ScrollToLayer1(k);
  AddSprXPos(k, misc.layer1_xdisp());
  if (!player.current_state()) {
    if (game_flags.standing_on_beta_cage())
      Spr088_WingedCage_SyncPlayerPosToLayer1();
    AddSprYPos(k, (int8)misc.layer1_ydisp());
    uint16 r0w = GetSprXPos(k);
    uint16 r2w = GetSprYPos(k);
    if ((int8)(player.xspeed() - 1) >= 0) {
      if ((uint16)(r0w + 144) < player.xpos()) {
        player.xpos() = r0w + 145;
        player.xspeed() = 0;
      }
    } else if (r0w >= player.xpos()) {
      player.xpos() = r0w;
      player.xspeed() = 0;
    }
    if ((player.yspeed() & 0x80) == 0) {
      if ((uint16)(r2w + 96) < player.ypos()) {
        player.ypos() = r2w + 97;
        player.yspeed() = 0;
        misc.player_on_solid_sprite() = 1;
        game_flags.standing_on_beta_cage() = 1;
      }
    } else if ((uint16)(r2w + 32) >= player.ypos()) {
      player.yspeed() = 0;
    }
  }
}

void Spr088_WingedCage_Draw(int32 k) { // 02ccb9
  uint8 r8;
  r8 = 3;
  uint8 r0;
  r0 = Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
  uint8 r1;
  r1 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
  uint8 r2;
  r2 = Sprite(k).oamindex();
  do {
    int8 v3;
    v3 = kSpr088_WingedCage_XDisp[r8] + r0;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), r2);
    oam[64].xpos = v3;
    oam[65].xpos = v3;
    int8 v5;
    v5 = kSpr088_WingedCage_YDisp[r8] + r1;
    oam[64].ypos = v5;
    oam[65].ypos = v5 + 8;
    uint8 t;
    t = (r8 ^ (Sprite(sprites.current_slotid()).table1570() >> 3)) & 1;
    oam[64].charnum = t ? 0x81 : 0xc6;
    oam[65].charnum = t ? 0xd7 : 0xd6;
    oam[64].flags = 112;
    oam[65].flags = 112;
    uint8 v8;
    v8 = r2 >> 2;
    sprites.oamtile_size_buffer()[v8 + 64] = 0;
    sprites.oamtile_size_buffer()[v8 + 65] = 0;
    r2 += 8;
  } while ((--r8 & 0x80) == 0);
}

void Spr060_FlatPalaceSwitch_Sub(int32 k) { // 02cd59
  GetDrawInfoRes drt;

  if (Sprite(k).decrementing_table1540() == 94) {
    level.map16_to_generate() = 27;
    level.xpos() = GetSprXPos(k);
    level.ypos() = GetSprYPos(k) - 16;
    GenerateTile();
  }
  SolidSpriteBlock(k);
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r2;
  r2 = kSpr060_FlatPalaceSwitch_Palette
      [sprites.color_of_flat_palace_switch_to_spawn()];
  for (uint8 i = 7; (i & 0x80) == 0; --i) {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSpr060_FlatPalaceSwitch_XDisp[i] + drt.x;
    oam[64].ypos = kSpr060_FlatPalaceSwitch_YDisp[i] + drt.y;
    oam[64].charnum = kSpr060_FlatPalaceSwitch_Tile[i];
    uint8 v5;
    v5 = kSpr060_FlatPalaceSwitch_Prop[i];
    if (i < 4)
      v5 |= r2;
    oam[64].flags = v5;
    drt.idx += 4;
  }
  Spr070_Pokey_Bank02SpriteEntry(k, 0, 7);
}

void SprXXX_WallSpringboard(int32 k) { // 02cdcb
  SubOffscreen_Bank02_Entry1(k);
  SprXXX_WallSpringboard_Draw(k);
  if (!game_flags.sprites_locked()) {
    if (Sprite(k).table1534()) {
      --Sprite(k).table1534();
      if ((io.controller_hold1() & 0x80) != 0) {
        Sprite(k).table1534() = 0;
        player.yspeed() =
            kSprXXX_WallSpringboard_HighBouncePlayerYSpeed[Sprite(k)
                                                               .table151c()];
        AudioManager::PlaySfx3(8);
      }
    }
    switch (Sprite(k).table1528()) {
    case 0x00:
      SprXXX_WallSpringboard_Return02CDFE(k);
      break;
    case 0x01:
      SprXXX_WallSpringboard_State01_PlayerIsOnTop(k);
      break;
    case 0x02:
      SprXXX_WallSpringboard_State02_Rebound(k);
      break;
    default:
      break;
    }
  }
}

void SprXXX_WallSpringboard_Return02CDFE(uint8 k) { // 02cdfe
  ;
}

void SprXXX_WallSpringboard_State01_PlayerIsOnTop(int32 k) { // 02ce0f
  uint8 v1;
  v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    if (v1 == 1) {
      ++Sprite(k).table1528();
      Sprite(k).table157c() = 1;
    }
  } else {
    int8 v2;
    v2 = Sprite(k).table00c2();
    if (v2 >= 0 && (uint8)v2 >= Sprite(k).table151c()) {
      Sprite(k).table00c2() = Sprite(k).table151c();
      Sprite(k).decrementing_table1540() = 8;
    } else {
      Sprite(k).table00c2() = v2 + 1;
    }
  }
}

void SprXXX_WallSpringboard_State02_Rebound(int32 k) { // 02ce3a
  bool v1;

  if ((++Sprite(k).table1570() & 3) == 0 &&
      (v1 = Sprite(k).table151c() == 1, --Sprite(k).table151c(), v1)) {
    Sprite(k).table00c2() = 0;
    Sprite(k).table1528() = 0;
  } else {
    uint8 r0;
    r0 = -Sprite(k).table151c();
    if ((Sprite(k).table157c() & 1) != 0) {
      uint8 v5;
      v5 = Sprite(k).table00c2() - 4;
      Sprite(k).table00c2() = v5;
      if ((v5 & 0x80) != 0 && v5 < r0) {
        Sprite(k).table00c2() = r0;
        ++Sprite(k).table157c();
      }
    } else {
      uint8 v2;
      v2 = Sprite(k).table00c2();
      bool v3;
      v3 = (int8)(v2 + 4) < 0;
      uint8 v4;
      v4 = v2 + 4;
      Sprite(k).table00c2() = v4;
      if (!v3 && v4 >= Sprite(k).table151c()) {
        Sprite(k).table00c2() = Sprite(k).table151c();
        ++Sprite(k).table157c();
      }
    }
  }
}

void SprXXX_WallSpringboard_Draw(int32 k) { // 02cee0
  GetDrawInfoRes drt;
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r2;
  r2 = 4;
  uint8 r5;
  r5 = Sprite(k).spriteid() - 107;
  int8 v1;
  v1 = Sprite(k).table00c2();
  uint8 r3;
  r3 = v1;
  if (v1 < 0)
    v1 = -v1;
  uint8 r4;
  r4 = v1;
  uint8 v2;
  v2 = Sprite(k).oamindex();
  do {
    uint8 v3;
    v3 = r2 + r4 * 5;
    uint8 v4;
    v4 = kSprXXX_WallSpringboard_XDisp[v3];
    if (r5 & 1)
      v4 = -v4;
    //    r8 = v4;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v2);
    oam[64].xpos = drt.x + v4;
    uint8 v6;
    v6 = kSprXXX_WallSpringboard_YDisp[v3];
    if (__CFSHL__(r3, 1))
      v6 = -v6;
    //    r9 = v6;
    oam[64].ypos = drt.y + v6;
    oam[64].charnum = 61;
    oam[64].flags = sprites.tile_priority() | 0xA;
    SprXXX_WallSpringboard_HandlePlayerCollision(k, v2, r2);
    v2 += 4;
  } while ((--r2 & 0x80) == 0);
  Spr070_Pokey_Bank02SpriteEntry(k, 0, 4);
}

void SprXXX_WallSpringboard_HandlePlayerCollision(int32 k, uint8 j,
                                                  uint8 r2) { // 02cf52
  if (!player.current_state() &&
      !(Sprite(k).yoffscreen_flag() |
        (uint8)(Sprite(k).xoffscreen_flag() | HIBYTE(player.on_screen_pos_x()) |
                HIBYTE(player.on_screen_pos_y())))) {
    uint8 r10;
    r10 = player.on_screen_pos_x() + 2;
    uint8 r11;
    r11 = player.on_screen_pos_y() + (player.riding_yoshi_flag() ? 32 : 16);
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), j);
    if ((uint8)(oam[64].xpos - r10 + 8) < 0x14) {
      uint8 r15;
      r15 = player.current_power_up() ? 26 : 28;
      if ((uint8)(oam[64].ypos - r11 + 8) < r15 &&
          (player.yspeed() & 0x80) == 0) {
        r15 = player.riding_yoshi_flag() ? 47 : 31;
        player.ypos() = oam[64].ypos - r15 + mirror.current_layer1_ypos();
        player.in_air_flag() = 0;
        misc.player_on_solid_sprite() = 2;
        uint8 v7;
        v7 = Sprite(k).table1528();
        if (!v7 || v7 == 2) {
          player.xspeed() = 0;
          Sprite(k).table151c() = kSprXXX_WallSpringboard_MaxAngle[r2];
          Sprite(k).table1528() = 1;
          Sprite(k).table1570() = 0;
        } else if (Sprite(k).decrementing_table1540() == 1) {
          Sprite(k).table1534() = 8;
          player.yspeed() =
              kSprXXX_WallSpringboard_AutoBouncePlayerYSpeed[Sprite(k)
                                                                 .table00c2()];
        }
      }
    }
  }
}

void SubOffscreen_Bank02_Entry4(int32 k) { // 02d017
  SubOffscreen_Bank02_02D027(k, 6);
}

void SubOffscreen_Bank02_Entry3(int32 k) { // 02d01b
  SubOffscreen_Bank02_02D027(k, 4);
}

void SubOffscreen_Bank02_Entry2(int32 k) { // 02d01f
  SubOffscreen_Bank02_02D027(k, 2);
}

void SubOffscreen_Bank02_Entry1(int32 k) { // 02d025
  SubOffscreen_Bank02_02D027(k, 0);
}

void SubOffscreen_Bank02_02D027(int32 k, uint8 r3) { // 02d027
  if (CheckIfNormalSpriteOffScreen(k)) {
    if ((misc.level_layout_flags() & 1) != 0) {
      sub_2D091(k);
      return;
    }
    if (r3 != 4) {
      uint16 y;
      y = GetSprYPos(k);
      bool want_erase;
      want_erase = g_lunar_magic ? LmHook_WantEraseSprite(k, y)
                                 : !sign8(((y + 80) >> 8) - 2);
      if (want_erase) {
      LABEL_10:
        SubOffscreen_Bank02_EraseSprite(k);
        return;
      }
      if ((Sprite(k).property_bits167a() & 4) != 0)
        return;
    }
    uint8 r1;
    r1 = r3 | counters.global_frames() & 1;
    uint16 xpos = PAIR16(kSubOffscreen_Bank02_DATA_02D00F[r1],
                         kSubOffscreen_Bank02_DATA_02D007[r1]) +
                  mirror.current_layer1_xpos() - GetSprXPos(k);
    uint8 v3;
    v3 = (xpos >> 8);
    if (r1 & 1)
      v3 ^= 0x80;
    if ((v3 & 0x80) != 0)
      goto LABEL_10;
  }
}

void SubOffscreen_Bank02_EraseSprite(int32 k) { // 02d07a
  if (Sprite(k).current_status() >= 8) {
    uint8 v1;
    v1 = Sprite(k).load_status_table_index();
    if (v1 != 0xFF)
      sprites.load_status()[v1] = 0;
  }
  Sprite(k).current_status() = 0;
}

void sub_2D091(int32 k) { // 02d091
  if ((Sprite(k).property_bits167a() & 4) == 0 &&
      !(counters.global_frames() & 1)) {
    bool v1;
    v1 = (counters.global_frames() & 2) != 0;
    //    uint8 r1 = v1;
    uint16 ypos;
    ypos =
        mirror.current_layer1_ypos() +
        PAIR16(kSubOffscreen_Bank02_DATA_02D005[v1], kSubOffscreen_Bank02[v1]) -
        GetSprYPos(k);
    uint8 r0;
    r0 = ypos >> 8;
    if ((counters.global_frames() & 2) != 0)
      r0 ^= 0x80;
    if ((r0 & 0x80) != 0)
      SubOffscreen_Bank02_EraseSprite(k);
  }
}

void Spr035_Yoshi_CheckBerryTileCollisionWithAdultYoshiMouth(
    int32 k) { // 02d0d4
  if (!Sprite(k).decrementing_table1564() &&
      (Sprite(k).table160e() & 0x80) != 0)
    Spr035_Yoshi_02D0E6(k);
}

void Spr035_Yoshi_02D0E6(int32 k) { // 02d0e6
  uint8 r15;
  r15 = 0;
  uint16 t;
  t = GetSprYPos(k) + 8;
  LOBYTE(yoshi.ypos()) = t;
  t &= 0xfff0;
  uint8 r0;
  r0 = t;
  if (t < (g_lunar_magic ? lm.level_height() : 0x200)) {
    uint8 r2;
    r2 = t >> 8;
    HIBYTE(yoshi.ypos()) = t >> 8;
    uint8 v2;
    v2 = Sprite(k).table157c();
    uint16 xpos;
    xpos = GetSprXPos(k) +
           PAIR16(kSpr035_Yoshi_DATA_02D0D2[v2], kSpr035_Yoshi_DATA_02D0D0[v2]);
    uint8 r1;
    r1 = xpos;
    LOBYTE(yoshi.xpos()) = xpos;
    if ((xpos >> 8) < misc.screens_in_lvl()) {
      HIBYTE(yoshi.xpos()) = (xpos >> 8);
      uint8 r3;
      r3 = (xpos >> 8);
      r0 |= r1 >> 4;
      uint8 v6;
      v6 = (xpos >> 8);
      uint16 pp;
      pp = GetLevelLayoutPtr_Horizontal(v6 + (r15 ? 16 : 0));
      uint16 r5;
      r5 = pp + PAIR16(r2, r0);
      int32 v9 = sprites.current_slotid();
      level.currently_processed_map16_tile_lo() = g_ram[r5];
      if (!g_ram[0x10000 + r5] &&
          level.currently_processed_map16_tile_lo() >= 0x45 &&
          level.currently_processed_map16_tile_lo() < 0x48) {
        yoshi.berry_being_eaten() =
            level.currently_processed_map16_tile_lo() - 68;
        timers.yoshi_tongue_is_out() = 0;
        Sprite(v9).table1602() =
            kSpr035_Yoshi_DATA_02D1F1[yoshi.ducking_flag()];
        Sprite(v9).decrementing_table1564() = 34;
        player.ypos() = (player.ypos() + 8) & ~0xf;
      }
    }
  }
}

void Spr035_Yoshi_ChangeBerryIntoBushTile() { // 02d1f3
  level.xpos() = yoshi.xpos();
  level.ypos() = yoshi.ypos();
  level.map16_to_generate() = 4;
  GenerateTile();
}

void HandleHeldPBalloonAndInLakituCloudMovement(int32 k) { // 02d214
  if ((io.controller_hold1() & 3) != 0) {
    uint8 v2;
    v2 = io.controller_hold1() & 3;
    uint8 v3;
    if ((io.controller_hold1() & 3) == 1) {
      v3 = Sprite(k).xspeed();
      if (v3 == kHandleHeldPBalloonAndInLakituCloudMovement_MaxXSpeed[0])
        goto LABEL_14;
      if ((int8)(
              v3 -
              kHandleHeldPBalloonAndInLakituCloudMovement_MaxXSpeed[v2 - 1]) >=
          0)
        goto LABEL_2;
    } else {
      v3 = Sprite(k).xspeed();
      if (v3 == kHandleHeldPBalloonAndInLakituCloudMovement_MaxXSpeed[v2 - 1])
        goto LABEL_14;
      if ((int8)(
              v3 -
              kHandleHeldPBalloonAndInLakituCloudMovement_MaxXSpeed[v2 - 1]) <
          0)
        goto LABEL_2;
    }
    Sprite(k).xspeed() =
        kHandleHeldPBalloonAndInLakituCloudMovement_XAcceleration[v2 - 1] + v3;
    goto LABEL_14;
  }
LABEL_2:;
  int8 v1;
  v1 = Sprite(k).xspeed();
  if (v1) {
    if (v1 < 0) {
      ++Sprite(k).xspeed();
      ++Sprite(k).xspeed();
    }
    --Sprite(k).xspeed();
  }
LABEL_14:;
  uint8 v4;
  v4 = 0;
  if (Sprite(k).spriteid() == 0x87) {
    if ((io.controller_hold1() & 0xC) != 0) {
      v4 = 16;
      if ((io.controller_hold1() & 8) != 0)
        v4 = -16;
    }
  } else {
    v4 = -8;
    if ((io.controller_hold1() & 0xC) != 0) {
      v4 = -16;
      if ((io.controller_hold1() & 8) == 0)
        v4 = 8;
    }
  }
  int8 v5;
  v5 = Sprite(k).yspeed() - v4;
  if (v5)
    Sprite(k).yspeed() += (v5 < 0) ? 1 : -1;
  player.xspeed() = Sprite(k).xspeed();
  player.yspeed() = Sprite(k).yspeed();
}

uint8 UpdateNormalSpritePosition_X(int32 k) { // 02d288
  uint16 t;
  t = Sprite(k).sub_xpos() + (uint8)(16 * Sprite(k).xspeed());
  Sprite(k).sub_xpos() = t;
  uint16 disp = ((int8)Sprite(k).xspeed() >> 4) + (t >> 8);
  AddSprXPos(k, disp);
  sprites.position_disp() = disp;
  return disp;
}

uint8 UpdateNormalSpritePosition_Y(int32 k) { // 02d294
  uint16 t;
  t = Sprite(k).sub_ypos() + (uint8)(16 * Sprite(k).yspeed());
  Sprite(k).sub_ypos() = t;
  uint16 disp = ((int8)Sprite(k).yspeed() >> 4) + (t >> 8);
  AddSprYPos(k, disp);
  sprites.position_disp() = disp;
  return disp;
}

PointU8 AimTowardsPlayer_Bank23(int32 k, uint8 a) { // 02d2fb
  uint8 r1;
  r1 = a;
  uint8 r2;
  r2 = CheckPlayerPositionRelativeToSprite_Bank23_Y(k);
  uint8 v2;
  v2 = player.ypos() - GetSprYPos(k);
  if ((v2 & 0x80) != 0)
    v2 = -v2;
  uint8 r12;
  r12 = v2;
  uint8 r3;
  r3 = CheckPlayerPositionRelativeToSprite_Bank23_X(k);
  uint8 v3;
  v3 = player.xpos() - GetSprXPos(k);
  if ((v3 & 0x80) != 0)
    v3 = -v3;
  uint8 r13;
  r13 = v3;
  int8 v4;
  v4 = 0;
  uint8 v5;
  v5 = r13;
  if (r13 < r12) {
    v4 = 1;
    r13 = r12;
    r12 = v5;
  }
  uint8 r11;
  r11 = 0;
  uint8 r0;
  r0 = 0;
  uint8 v6;
  v6 = r1;
  do {
    uint8 v7;
    v7 = r12 + r11;
    if ((uint8)(r12 + r11) >= r13) {
      v7 -= ((uint8)(r12 + r11) < r13) + r13;
      ++r0;
    }
    r11 = v7;
    --v6;
  } while (v6);
  if (v4) {
    uint8 v8;
    v8 = r0;
    r0 = r1;
    r1 = v8;
  }
  if (r2)
    r0 = -r0;
  if (r3)
    r1 = -r1;
  return PointU8{.x = r1, .y = r0};
}

GetDrawInfoRes GetDrawInfo_Bank23_ReturnsTwice(int32 k) { // 02d378
  Sprite(k).yoffscreen_flag() = 0;
  Sprite(k).xoffscreen_flag() =
      (uint16)(GetSprXPos(k) - mirror.current_layer1_xpos()) >= 256;
  bool carry =
      (uint16)(GetSprXPos(k) - mirror.current_layer1_xpos() + 0x40) >= 0x180;
  Sprite(k).table15c4() = carry;
  if (carry) {
    return GetDrawInfoRes{.idx = 0xff, .x = 0, .y = 0};
  } else {
    uint8 v3;
    v3 = (Sprite(k).property_bits1662() & 0x20) != 0;
    do {
      uint16 ypos;
      ypos = GetSprYPos(k) + kGetDrawInfo_DATA_02D374[v3] -
             mirror.current_layer1_ypos();
      if ((ypos >> 8) != 0)
        Sprite(k).yoffscreen_flag() |= kGetDrawInfo_DATA_02D376[v3];
    } while ((--v3 & 0x80) == 0);
    uint8 r0;
    r0 = Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
    uint8 r1;
    r1 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
    return GetDrawInfoRes{.idx = Sprite(k).oamindex(), .x = r0, .y = r1};
  }
}

void Spr089_Layer3Smasher(int32 k) { // 02d3ea
  Spr089_Layer3Smasher_UpdatePos(k);
  if (!game_flags.sprites_locked()) {
    Spr089_Layer3Smasher_02D49C(k);
    AddSprXPos(k, (int8)misc.layer1_xdisp());
    uint8 v3;
    v3 = Sprite(k).table00c2();
    if (v3) {
      switch (v3) {
      case 1:
        if (Sprite(k).decrementing_table1540()) {
          Sprite(k).yspeed() = 4;
          UpdateNormalSpritePosition_Y(k);
        } else {
          ++Sprite(k).table00c2();
        }
        break;
      case 2:
        UpdateNormalSpritePosition_Y(k);
        int8 v4;
        v4 = Sprite(k).yspeed();
        if (v4 <= 63)
          Sprite(k).yspeed() = v4 + 7;
        if (Sprite(k).ypos_lo() >= 0xA0) {
          Sprite(k).ypos_lo() &= 0xF0;
          timers.shake_layer1() = 80;
          AudioManager::PlaySfx3(9);
          Sprite(k).decrementing_table1540() = 48;
          ++Sprite(k).table00c2();
        }
        break;
      case 3:
        if (!Sprite(k).decrementing_table1540())
          ++Sprite(k).table00c2();
        break;
      case 4:
        Sprite(k).yspeed() = -32;
        UpdateNormalSpritePosition_Y(k);
        if (!Sprite(k).ypos_lo()) {
          Sprite(k).table00c2() = 0;
          Sprite(k).decrementing_table1540() = -96;
        }
        break;
      default:
        Unreachable();
        break;
      }
    } else if (timers.disappearing_sprite()) {
      SubOffscreen_Bank02_EraseSprite(k);
    } else if (!Sprite(k).decrementing_table1540()) {
      ++Sprite(k).table00c2();
      Sprite(k).decrementing_table1540() = 0x80;
      SetSprXPos(k, (int8)(GetRand() & 0x3F | 0x80));
      SetSprYPos(k, 0);
      Sprite(k).yspeed() = 0;
    }
  }
}

void Spr089_Layer3Smasher_02D49C(int32 k) { // 02d49c
  uint8 v1;
  v1 = (player.current_power_up() && !player.ducking_flag()) ? 16 : 0;
  if ((uint8)(Sprite(k).ypos_lo() + v1) >= (uint8)player.on_screen_pos_y()) {
    uint16 r0w = GetSprXPos(k);
    uint16 t;
    t = r0w + player.on_screen_pos_x() - 48;
    if (t < 0x90) {
      if ((uint16)(t - 8) >= 0x80) {
        player.xspeed() = sign16(t - 8 - 0x80) ? -8 : 8;
      } else if (player.in_air_flag()) {
        player.yspeed() =
            ((Sprite(k).yspeed() & 0x80) == 0) ? Sprite(k).yspeed() : 0;
      } else {
        DamagePlayer_Hurt();
      }
    }
  }
}

uint8 CheckPlayerPositionRelativeToSprite_Bank23_X(int32 k) { // 02d4fa
  int t;
  t = player.xpos() - GetSprXPos(k);
  //  r15 = t;
  return sign16(t) != 0;
}

uint8 CheckPlayerPositionRelativeToSprite_Bank23_Y(int32 k) { // 02d50c
  int t;
  t = player.ypos() - GetSprYPos(k);
  //  r14 = t;
  return sign16(t) != 0;
}

void Spr09F_BanzaiBill_Sub(int32 k) { // 02d587
  Spr09F_BanzaiBill_Draw(k);
  if (Sprite(k).current_status() != 2 && !game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry1(k);
    Sprite(k).xspeed() = -24;
    UpdateNormalSpritePosition_X(k);
    CheckPlayerToNormalSpriteCollision(k);
  }
}

void Spr09F_BanzaiBill_Draw(int32 k) { // 02d5e4
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  for (uint8 i = 15; (i & 0x80) == 0; --i) {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSpr09F_BanzaiBill_XDisp[i] + drt.x;
    oam[64].ypos = kSpr09F_BanzaiBill_YDisp[i] + drt.y;
    oam[64].charnum = kSpr09F_BanzaiBill_Tiles[i];
    oam[64].flags = kSpr09F_BanzaiBill_Prop[i];
    drt.idx += 4;
  }
  Spr070_Pokey_Bank02SpriteEntry(k, 2, 0xF);
}

void Spr09E_BallNChain(int32 k) { // 02d617
  if (Sprite(k).spriteid() == 0x9F)
    Spr09F_BanzaiBill_Sub(k);
  else
    Spr09E_BallNChain_Sub(k);
}

void Spr09E_BallNChain_Sub(int32 k) { // 02d62a
  bool v4;

  SubOffscreen_Bank02_Entry4(k);
  if (!game_flags.sprites_locked()) {
    int8 v1;
    v1 = ((Sprite(k).xpos_lo() & 0x10) == 0) ? -2 : 2;
    SetHiLo(&Sprite(k).table151c(), &Sprite(k).table1602(),
            PAIR16(Sprite(k).table151c(), Sprite(k).table1602()) + (int8)v1 &
                0x1ff);
  }
  uint16 r0w = Sprite(k).table151c() << 8 | Sprite(k).table1602();
  uint16 r2w = (r0w + 128) & 0x1FF;
  uint16 r4w = kCircleCoordinates[(uint16)(2 * (uint8)r0w) >> 1];
  uint16 r6;
  r6 = kCircleCoordinates[(uint16)(2 * (uint8)(r0w + 0x80)) >> 1];
  int32 v5 = sprites.current_slotid();
  uint8 v6;
  v6 = Sprite(v5).table187b();
  if (r4w < 256) {
    uint16 mult = Mult8x8(r4w, v6);
    uint8 t;
    t = mult;
    v6 = (mult >> 8) + (t >> 7);
  }
  v4 = (r0w >> 8) & 1;
  if (v4)
    v6 = -v6;
  r4w = v6;
  uint8 v8;
  v8 = Sprite(v5).table187b();
  if (!(r6 >> 8)) {
    uint16 mult = Mult8x8(r6, v8);
    uint8 t;
    t = mult;
    v8 = (mult >> 8) + (t >> 7);
  }
  v4 = (r2w >> 8) & 1;
  if (v4)
    v8 = -v8;
  uint16 old_x;
  old_x = GetSprXPos(v5);
  uint16 old_y;
  old_y = GetSprYPos(v5);
  AddSprXPos(v5, (int8)r4w);
  Sprite(v5).table1528() = Sprite(v5).xpos_lo() - Sprite(v5).table1534();
  Sprite(v5).table1534() = Sprite(v5).xpos_lo();
  AddSprYPos(v5, (int8)v8);
  PointU8 pt;
  if (Sprite(v5).spriteid() == 0x9E) {
    CheckPlayerToNormalSpriteCollision(v5);
    pt = Spr0A3_GreyChainedPlatform_02D813(v5);
  } else {
    if (SolidSpriteBlock(v5) & 1) {
      Sprite(v5).table160e() = 3;
      misc.player_on_solid_sprite() = 3;
      if (!player.riding_yoshi_flag()) {
        PlayerDraw();
        player.hide_player_tile_flags() = -1;
      }
    } else if (Sprite(v5).table160e()) {
      Sprite(v5).table160e() = 0;
      PlayerDraw();
    }
    pt = Spr0A3_GreyChainedPlatform_02D848(v5);
  }
  SetSprXPos(v5, old_x);
  SetSprYPos(v5, old_y);
  uint8 r0;
  r0 = Sprite(v5).xpos_lo() +
       Spr0A3_GreyChainedPlatform_02D870(v5, mirror.current_layer1_xpos() +
                                                 pt.x - Sprite(v5).xpos_lo()) -
       mirror.current_layer1_xpos();
  uint8 r1;
  r1 = Sprite(v5).ypos_lo() +
       Spr0A3_GreyChainedPlatform_02D870(v5, mirror.current_layer1_ypos() +
                                                 pt.y - Sprite(v5).ypos_lo()) -
       mirror.current_layer1_ypos();
  if (!Sprite(v5).table15c4()) {
    uint8 v11;
    v11 = Sprite(v5).oamindex() + 16;
    uint8 v21;
    v21 = v5;
    uint8 r10;
    r10 = Sprite(v5).xpos_lo();
    uint8 r11;
    r11 = Sprite(v5).ypos_lo();
    uint8 r8;
    r8 = (Sprite(v5).spriteid() != 0x9E) ? -94 : -24;
    for (int8 i = 1; i >= 0; --i) {
      OamEnt *oam;
      oam = get_OamEnt(oam_state.buf(), v11);
      oam[64].xpos = r0;
      oam[64].ypos = r1;
      oam[64].charnum = r8;
      oam[64].flags = 51;
      r0 = mirror.current_layer1_xpos() + r0 - r10;
      int8 v15;
      v15 = __CFSHL__(r0, 1) ? 0x80 : 0;
      r0 = (r0 >> 1) + v15;
      r0 = r10 + r0 - mirror.current_layer1_xpos();
      r1 = mirror.current_layer1_ypos() + r1 - r11;
      int8 v16;
      v16 = (__CFSHL__(r1, 1)) ? 0x80 : 0;
      r1 = r11 + (r1 >> 1) + v16 - mirror.current_layer1_ypos();
      v11 += 4;
    }
    Spr070_Pokey_Bank02SpriteEntry(v21, 2, 5);
  }
}

static const uint8 kSpr0A3_GreyChainedPlatform_DoNothing6Times[4] = {
    0xea, 0xea, 0xea, 0xea};

PointU8 Spr0A3_GreyChainedPlatform_02D813(int32 k) { // 02d813
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return PointU8{.x = drt.x, .y = drt.y};
  for (uint8 i = 3; (i & 0x80) == 0; --i) {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSpr0A3_GreyChainedPlatform_DATA_02D807[i] + drt.x;
    oam[64].ypos = kSpr0A3_GreyChainedPlatform_DATA_02D80B[i] + drt.y;
    oam[64].charnum = kSpr0A3_GreyChainedPlatform_DoNothing6Times[i];
    oam[64].flags = kSpr0A3_GreyChainedPlatform_DATA_02D80F[i];
    drt.idx += 4;
  }
  return PointU8{.x = drt.x, .y = drt.y};
}

PointU8 Spr0A3_GreyChainedPlatform_02D848(int32 k) { // 02d848
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return PointU8{.x = drt.x, .y = drt.y};
  for (uint8 i = 3; (i & 0x80) == 0; --i) {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSpr0A3_GreyChainedPlatform_DATA_02D840[i] + drt.x;
    oam[64].ypos = drt.y;
    oam[64].charnum = kSpr0A3_GreyChainedPlatform_WoodPlatformTiles[i];
    oam[64].flags = 51;
    drt.idx += 4;
  }
  return PointU8{.x = drt.x, .y = drt.y};
}

uint8 Spr0A3_GreyChainedPlatform_02D870(int32 k, uint8 a) { // 02d870
  uint8 org_a = a;

  if ((a & 0x80) != 0)
    a = -a;
  uint16 dres = SnesDivide(a << 8, Sprite(k).table187b() >> 1);

  uint8 r14;
  r14 = dres & 0xff;
  uint8 Reg = dres >> 8;
  bool v3;
  v3 = __CFSHL__(r14, 1);
  r14 *= 2;
  int8 v4;
  v4 = 2 * Reg + v3;
  v3 = __CFSHL__(r14, 1);
  r14 *= 2;
  int8 v5;
  v5 = 2 * v4 + v3;
  v3 = __CFSHL__(r14, 1);
  r14 *= 2;
  int8 v6;
  v6 = 2 * v5 + v3;
  v3 = __CFSHL__(r14, 1);
  r14 *= 2;
  uint8 result = 2 * v6 + v3;
  return ((org_a & 0x80) != 0) ? -result : result;
}

void Spr09D_BubbleWithSprite(int32 k) { // 02d8bb
  Sprite(k).oamindex() += 20;
  GenericGFXRtDraw1Tile16x16(k);
  uint8 v1;
  v1 = Sprite(k).oamindex();
  uint8 v2;
  v2 = Sprite(k).table00c2();
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v1);
  oam[64].flags =
      sprites.tile_priority() | kSpr09D_BubbleWithSprite_BubbleSprGfxProp1[v2];
  uint8 v4;
  v4 = kSpr09D_BubbleWithSprite_BubbleSprTiles1[v2];
  if (__CFSHL__(4 * counters.local_frames(), 1))
    v4 = kSpr09D_BubbleWithSprite_BubbleSprTiles2[v2];
  oam[64].charnum = v4;
  int32 v5 = k;
  if (Sprite(k).table1534() >= 0x60 || (Sprite(k).table1534() & 2) != 0)
    Spr09D_BubbleWithSprite_Draw(k);
  if (Sprite(k).current_status() == 2) {
    Sprite(k).current_status() = 8;
  LABEL_20:
    if (Sprite(k).table1534() >= 7)
      Sprite(k).table1534() = 6;
    return;
  }
  if (game_flags.sprites_locked())
    return;
  if ((counters.global_frames() & 1) == 0 && --Sprite(k).table1534() == 4)
    AudioManager::PlaySfx3(25);
  if (Sprite(k).table1534() != 1) {
    if ((uint8)(Sprite(k).table1534() - 1) < 7)
      return;
    SubOffscreen_Bank02_Entry1(k);
    UpdateNormalSpritePosition_X(k);
    UpdateNormalSpritePosition_Y(k);
    HandleNormalSpriteLevelCollision(k);
    Sprite(k).xspeed() =
        kSpr09D_BubbleWithSprite_BubbleSprGfxProp2[Sprite(k).table157c()];
    if ((counters.global_frames() & 1) == 0) {
      uint8 v6;
      v6 = Sprite(k).table151c() & 1;
      uint8 v7;
      v7 = kSpr09D_BubbleWithSprite_BubbleSprGfxProp3[v6] + Sprite(k).yspeed();
      Sprite(k).yspeed() = v7;
      if (v7 == kSpr09D_BubbleWithSprite_BubbleSprGfxProp4[v6])
        ++Sprite(k).table151c();
    }
    if (!Sprite(k).table1588()) {
      CheckNormalSpriteToNormalSpriteCollision(k);
      if (!(CheckPlayerToNormalSpriteCollision(k) & 1))
        return;
      player.yspeed() = 0;
      player.xspeed() = 0;
    }
    goto LABEL_20;
  }
  uint8 v8;
  v8 = kSpr09D_BubbleWithSprite_BubbleSprites[Sprite(k).table00c2()];
  Sprite(k).spriteid() = v8;
  uint8 kb = v8;
  InitializeNormalSpriteRAMTables(v5);
  uint8 v9;
  v9 = 32;
  if (kb == 116)
    v9 = 4;
  Sprite(v5).decrementing_table154c() = v9;
  if (Sprite(v5).spriteid() == 13)
    --Sprite(v5).decrementing_table1540();
  Sprite(v5).table157c() = CheckPlayerPositionRelativeToSprite_Bank23_X(v5);
}

void Spr09D_BubbleWithSprite_Draw(int32 k) { // 02d9d6
  GetDrawInfoRes drt;
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r2;
  r2 = kSpr09D_BubbleWithSprite_DATA_02D9D2[(counters.local_frames() >> 3) & 3];
  uint8 v1;
  v1 = Sprite(k).oamindex() - 20;
  Sprite(k).oamindex() = v1;
  uint8 v2;
  v2 = v1;
  uint8 r3;
  r3 = Sprite(k).table1534();
  int8 v3;
  v3 = 4;
  do {
    uint8 v7;
    v7 = v3;
    uint8 v4;
    v4 = r2 + v3;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v2);
    oam[64].xpos = kSpr09D_BubbleWithSprite_XDisp[v4] + drt.x;
    oam[64].ypos = kSpr09D_BubbleWithSprite_YDisp[v4] + drt.y;
    oam[64].charnum = kSpr09D_BubbleWithSprite_Tiles[v7];
    oam[64].flags = sprites.tile_priority() | kSpr09D_BubbleWithSprite_Prop[v7];
    if (r3 < 6) {
      oam[64].flags = sprites.tile_priority() | 2;
      oam[64].charnum = r3 < 3 ? 0x66 : 0x64;
    }
    sprites.oamtile_size_buffer()[(v2 >> 2) + 64] =
        kSpr09D_BubbleWithSprite_TileSize[v7];
    v2 += 4;
    v3 = v7 - 1;
  } while (v3 >= 0);
  Spr070_Pokey_Bank02SpriteEntry(k, 0xFF, 4);
}

void Spr09B_HammerBro_Init(int32 k) { // 02da59
  ;
}

void Spr09B_HammerBro(int32 k) { // 02da5a
  Sprite(k).table157c() = 0;
  if (Sprite(k).current_status() == 2) {
    Spr09B_HammerBro_Draw(k);
  } else if (!game_flags.sprites_locked()) {
    CheckPlayerAndNormalSpriteCollisions(k);
    SubOffscreen_Bank02_Entry2(k);
    uint8 v1;
    v1 = overworld.players_map()[player.current_character()];
    if ((counters.global_frames() & 3) != 0)
      ++Sprite(k).table1570();
    int8 v2;
    v2 = 2 * Sprite(k).table1570();
    if (v1)
      v2 = 4 * Sprite(k).table1570();
    Sprite(k).table157c() = v2 & 0x40;
    if (!(Sprite(k).decrementing_table1540() |
          (uint8)(Sprite(k).yoffscreen_flag() | Sprite(k).xoffscreen_flag() |
                  kSpr09B_HammerBro_HammerFreq[v1] & Sprite(k).table1570()))) {
      Sprite(k).decrementing_table1540() = 3;
      uint8 r0;
      r0 = Sprite(k).table157c() ? 16 : -16;
      uint8 j = 7;
      while (ExtSprite(j).spriteid()) {
        if ((--j & 0x80) != 0)
          return;
      }
      ExtSprite(j).spriteid() = 4;
      SetHiLo(&ExtSprite(j).xpos_hi(), &ExtSprite(j).xpos_lo(), GetSprXPos(k));
      SetHiLo(&ExtSprite(j).ypos_hi(), &ExtSprite(j).ypos_lo(), GetSprYPos(k));
      ExtSprite(j).yspeed() = -48;
      ExtSprite(j).xspeed() = r0;
    }
  }
}

void Spr09B_HammerBro_Draw(int32 k) { // 02dafd
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r2;
  r2 = Sprite(k).table157c();
  uint8 v2;
  v2 = 3;
  do {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSpr09B_HammerBro_XDisp[v2] + drt.x;
    oam[64].ypos = kSpr09B_HammerBro_YDisp[v2] + drt.y;
    uint8 v5;
    v5 = v2;
    uint8 v4;
    v4 = r2;
    oam[64].flags = r2 | 0x37;
    if (v4)
      v2 += 4;
    oam[64].charnum = kSpr09B_HammerBro_Tiles[v2];
    sprites.oamtile_size_buffer()[(drt.idx >> 2) + 64] =
        kSpr09B_HammerBro_TileSize[v5];
    drt.idx += 4;
    v2 = v5 - 1;
  } while ((int8)v2 >= 0);
  Spr070_Pokey_Bank02SpriteEntry(k, 0xFF, 3);
}

void Spr09C_HammerBroPlatform(int32 k) { // 02db5c
  Spr09C_HammerBroPlatform_Draw(k);
  Sprite(k).table1594() = -1;
  int j = SpritePool::LastIndex();
  while (j >= 0 &&
         (Sprite(j).current_status() != 8 || Sprite(j).spriteid() != 0x9B)) {
    --j;
  }
  if (j < 0)
    goto LABEL_7;
  Sprite(k).table1594() = j;
  SetSprXYPos(j, GetSprXPos(k), GetSprYPos(k) - 16);
  Spr09B_HammerBro_Draw(j);
LABEL_7:
  if (!game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry2(k);
    if ((counters.global_frames() & 1) == 0) {
      uint8 v3;
      v3 = Sprite(k).table1534() & 1;
      uint8 v4;
      v4 = kSpr09C_HammerBroPlatform_XAcceleration[v3] + Sprite(k).xspeed();
      Sprite(k).xspeed() = v4;
      if (v4 == kSpr09C_HammerBroPlatform_MaxXSpeed[v3])
        ++Sprite(k).table1534();
      uint8 v5;
      v5 = Sprite(k).table151c() & 1;
      uint8 v6;
      v6 = kSpr09C_HammerBroPlatform_YAcceleration[v5] + Sprite(k).yspeed();
      Sprite(k).yspeed() = v6;
      if (v6 == kSpr09C_HammerBroPlatform_MaxYSpeed[v5])
        ++Sprite(k).table151c();
    }
    UpdateNormalSpritePosition_Y(k);
    Sprite(k).table1528() = UpdateNormalSpritePosition_X(k);
    SolidSpriteBlock(k);
    if (Sprite(k).decrementing_table1558()) {
      Sprite(k).table00c2() = 1;
      if (!sign8(player.xpos() - GetSprXPos(k) - 8))
        ++Sprite(k).table00c2();
      uint8 v7;
      v7 = Sprite(k).table1594();
      if ((v7 & 0x80) == 0) {
        Sprite(v7).current_status() = 2;
        Sprite(v7).yspeed() = -64;
        SpawnContactEffectFromSide(v7);
      }
    }
  }
}

void Spr09C_HammerBroPlatform_Draw(int32 k) { // 02dc3f
  uint8 r6, r7;
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  r7 = Sprite(k).table00c2();
  uint8 r5;
  r5 = kSpr09C_HammerBroPlatform_BounceYDisp
      [Sprite(k).decrementing_table1558() >> 1];
  uint8 v1;
  v1 = Sprite(k).oamindex();
  uint8 r2;
  r2 = (counters.local_frames() >> 1) & 4;
  uint8 v2;
  v2 = 3;
  do {
    r6 = v2;
    uint8 v3;
    v3 = r2 | v2;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v1);
    oam[64].xpos = kSpr09C_HammerBroPlatform_XDisp[v3] + drt.x;
    oam[64].ypos = kSpr09C_HammerBroPlatform_YDisp[v3] + drt.y;
    if (r6 < 2 && r6 + 1 == r7)
      oam[64].ypos -= r5;
    oam[64].charnum = kSpr09C_HammerBroPlatform_Tiles[v3];
    oam[64].flags = kSpr09C_HammerBroPlatform_Prop[v3];
    sprites.oamtile_size_buffer()[(v1 >> 2) + 64] =
        kSpr09C_HammerBroPlatform_TileSize[v3];
    v1 += 4;
    v2 = r6 - 1;
  } while ((int8)(r6 - 1) >= 0);
  Spr070_Pokey_Bank02SpriteEntry(k, 0xFF, 3);
}

void Spr09A_SumoBro(int32 k) { // 02dcb7
  Spr09A_SumoBro_Draw(k);
  if (!game_flags.sprites_locked() && Sprite(k).current_status() == 8) {
    SubOffscreen_Bank02_Entry1(k);
    CheckPlayerAndNormalSpriteCollisions(k);
    HandleNormalSpriteGravity(k);
    if ((Sprite(k).table1588() & 4) != 0) {
      Sprite(k).yspeed() = 0;
      Sprite(k).xspeed() = 0;
    }
    uint8 v1;
    v1 = Sprite(k).table00c2();
    if (v1) {
      switch (v1) {
      case 1:
        if (!Sprite(k).decrementing_table1540()) {
          ++Sprite(k).table1602();
          Spr09A_SumoBro_02DCF9(k, 3);
        }
        break;
      case 2:
        if (Sprite(k).decrementing_table1558()) {
          Sprite(k).table1602() = 1;
        } else {
          Sprite(k).xspeed() = kSpr09A_SumoBro_XSpeed[Sprite(k).table157c()];
          if (!Sprite(k).decrementing_table1540()) {
            if ((++Sprite(k).table1570() & 1) == 0)
              Sprite(k).decrementing_table1558() = 32;
            if (Sprite(k).table1570() == 3) {
              Sprite(k).table1570() = 0;
              Spr09A_SumoBro_02DCF9(k, 0x70);
            } else {
              Spr09A_SumoBro_02DD3F(k, 3);
            }
          }
        }
        break;
      case 3: {
        uint8 v2;
        v2 = 3;
        uint8 v3;
        v3 = Sprite(k).decrementing_table1540();
        if (v3) {
          if (v3 == 46) {
            if (!(Sprite(k).yoffscreen_flag() | Sprite(k).xoffscreen_flag())) {
              timers.shake_layer1() = 48;
              AudioManager::PlaySfx3(9);
              Spr09A_SumoBro_GenSumoLightning(k);
            }
            v2 = 3;
          }
          if (v3 >= 0x30 && v3 < 0x50) {
            v2 = 4;
            if (v3 < 0x44)
              v2 = 5;
          }
          Sprite(k).table1602() = v2;
        } else {
          Sprite(k).table157c() ^= 1;
          Spr09A_SumoBro_02DD3F(k, 0x40);
        }
        break;
      }
      default:
        Unreachable();
        break;
      }
    } else {
      Sprite(k).table1602() = 1;
      if (!Sprite(k).decrementing_table1540()) {
        Sprite(k).table1602() = 0;
        Spr09A_SumoBro_02DCF9(k, 3);
      }
    }
  }
}

void Spr09A_SumoBro_02DCF9(int32 k, uint8 a) { // 02dcf9
  Sprite(k).decrementing_table1540() = a;
  ++Sprite(k).table00c2();
}

void Spr09A_SumoBro_02DD3F(int32 k, uint8 a) { // 02dd3f
  Spr09A_SumoBro_02DCF9(k, a);
  Sprite(k).table00c2() = 0;
}

void Spr09A_SumoBro_GenSumoLightning(int32 k) { // 02dd8f
  int32 j = FindFreeNormalSpriteSlot_HighPriority();
  if (j >= 0) {
    Sprite(j).spriteid() = 43;
    Sprite(j).current_status() = 8;
    SetSprXPos(j, GetSprXPos(k) + 5);
    SetSprYPos(j, GetSprYPos(k));
    InitializeNormalSpriteRAMTables(j);
    sprites.decrementing_table1fe2()[j] = 16;
  }
}

void Spr09A_SumoBro_Draw(int32 k) { // 02de3e
  GetDrawInfoRes drt;
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 v1;
  v1 = Sprite(k).table157c();
  int8 v2;
  v2 = v1 & 1;
  uint8 v3;
  v3 = v1 >> 1;
  int8 v4;
  v4 = 0;
  if (v2)
    v4 = 0x80;
  v2 = v3 & 1;
  uint8 v5;
  v5 = (v3 >> 1) + v4;
  int8 v6;
  v6 = 0;
  if (v2)
    v6 = 0x80;
  uint8 r2;
  r2 = ((v5 >> 1) + v6) & 0x40 ^ 0x40;
  uint8 v7;
  v7 = Sprite(k).oamindex();
  uint8 v8;
  v8 = 4 * Sprite(k).table1602();
  uint8 r5;
  r5 = 3;
  do {
    uint8 v11;
    v11 = v8;
    if (r2)
      v8 += 24;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v7);
    oam[64].xpos = kSpr09A_SumoBro_XDisp[v8] + drt.x;
    oam[64].ypos = kSpr09A_SumoBro_YDisp[v11] + drt.y;
    uint8 v10;
    v10 = kSpr09A_SumoBro_Tiles[v11];
    oam[64].charnum = v10;
    oam[64].flags = r2 + (v10 != 102) + 52;
    sprites.oamtile_size_buffer()[(v7 >> 2) + 64] =
        kSpr09A_SumoBro_TileSize[v11];
    v7 += 4;
    v8 = v11 + 1;
    --r5;
  } while ((r5 & 0x80) == 0);
  Spr070_Pokey_Bank02SpriteEntry(k, 0xFF, 3);
}

void Spr02B_SumoLightning(int32 k) { // 02deb0
  uint8 v1;
  v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    uint8 r2;
    r2 = Sprite(k).decrementing_table1540();
    if (v1 == 1)
      Sprite(k).current_status() = 0;
    if ((v1 & 0xF) == 1) {
      game_flags.run_cluster_sprites() = 1;
      Spr02B_SumoLightning_02DF2C(k);
      if (++Sprite(k).table1570() != 1) {
        Spr02B_SumoLightning_02DF2C(k);
        ++Sprite(k).table1570();
      }
    }
  } else {
    Sprite(k).yspeed() = 48;
    UpdateNormalSpritePosition_Y(k);
    if (!sprites.decrementing_table1fe2()[k]) {
      HandleNormalSpriteLevelCollision(k);
      if ((Sprite(k).table1588() & 4) != 0) {
        AudioManager::PlaySfx3(23);
        Sprite(k).decrementing_table1540() = 34;
        if (!(Sprite(k).yoffscreen_flag() | Sprite(k).xoffscreen_flag())) {
          LOBYTE(level.xpos()) = GetSprXPos(k);
          LOBYTE(level.ypos()) = GetSprYPos(k);
          SpawnSmokePuff();
        }
      }
    }
    GenericGFXRtDraw4Tiles8x8Square(k, 0);
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    oam[65].flags ^= 0xC0;
  }
}

void Spr02B_SumoLightning_02DF2C(int32 k) { // 02df2c
  uint16 r0w = GetSprXPos(k);
  uint8 j = 9;
  while (ClusterSprite(j).spriteid()) {
    if ((--j & 0x80) != 0) {
      if ((--sprites.cluster_spr_slot_to_overwrite() & 0x80) != 0)
        sprites.cluster_spr_slot_to_overwrite() = 9;
      j = sprites.cluster_spr_slot_to_overwrite();
      break;
    }
  }
  uint8 v2;
  v2 = Sprite(k).table1570();
  SetHiLo(&ClusterSprite(j).xpos_hi(), &ClusterSprite(j).xpos_lo(),
          PAIR16(kSpr02B_SumoLightning_FireInitialXPosHi[v2],
                 kSpr02B_SumoLightning_FireInitialXPosLo[v2]) +
              r0w);
  ClusterSprite(j).ypos_lo() = Sprite(k).ypos_lo() - 16;
  ClusterSprite(j).ypos_hi() = Sprite(k).ypos_hi(); // bug wtf?
  ClusterSprite(j).table0f4a() = 127;
  if (ClusterSprite(j).xpos_hi() ==
      ((ClusterSprite(j).xpos_lo() < (uint8)mirror.current_layer1_xpos()) +
       HIBYTE(mirror.current_layer1_xpos())))
    ClusterSprite(j).spriteid() = 6;
}

void Spr099_VolcanoLotus(int32 k) { // 02df93
  Spr099_VolcanoLotus_Draw(k);
  if (game_flags.sprites_locked())
    return;
  Sprite(k).table151c() = 0;
  CheckPlayerAndNormalSpriteCollisions(k);
  SubOffscreen_Bank02_Entry1(k);
  UpdateNormalSpritePosition_Y(k);
  if (sign8(Sprite(k).yspeed() - 64))
    ++Sprite(k).yspeed();
  HandleNormalSpriteLevelCollision(k);
  if ((Sprite(k).table1588() & 4) != 0)
    Sprite(k).yspeed() = 0;
  uint8 v1;
  v1 = Sprite(k).table00c2();
  switch (v1) {
  case 0:;
    uint8 v2;
    v2 = Sprite(k).decrementing_table1540();
    if (v2) {
      Sprite(k).table1602() = (v2 & 8) != 0;
      return;
    }
    goto LABEL_12;
  case 1: {
    uint8 v3;
    v3 = Sprite(k).decrementing_table1540();
    if (v3) {
      Sprite(k).table151c() = (v3 & 2) != 0;
      return;
    }
  LABEL_12:
    sub_2DFD0(k, 0x40);
    return;
  }
  case 2: {
    uint8 v4;
    v4 = Sprite(k).decrementing_table1540();
    if (!v4) {
      sub_2DFD0(k, 0x80);
      Sprite(k).table00c2() = 0;
    }
    if (v4 == 56)
      Spr099_VolcanoLotus_02E079(k);
    Sprite(k).table1602() = 2;
    break;
  }
  default:
    Unreachable();
    break;
  }
}

void sub_2DFD0(int32 k, uint8 a) { // 02dfd0
  Sprite(k).decrementing_table1540() = a;
  ++Sprite(k).table00c2();
}

void Spr099_VolcanoLotus_Draw(int32 k) { // 02e00b
  Spr08F_ScalePlatform_Draw(k);
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  oam[64].charnum = -50;
  oam[65].charnum = -50;
  int8 v2;
  v2 = oam[64].flags & 0x30 | 0xB;
  oam[64].flags = v2;
  oam[65].flags = v2 | 0x40;
  int8 v3;
  v3 = oam[64].xpos + 8;
  oam[66].xpos = v3;
  oam[67].xpos = v3 + 8;
  int8 ypos;
  ypos = oam[64].ypos;
  oam[66].ypos = ypos;
  oam[67].ypos = ypos;
  uint8 v5;
  v5 = kSpr099_VolcanoLotus_Tiles[Sprite(k).table1602()];
  oam[66].charnum = v5;
  oam[67].charnum = v5 + 1;
  int8 v6;
  v6 = 57;
  if (Sprite(k).table151c())
    v6 = 53;
  oam[66].flags = v6;
  oam[67].flags = v6;
  Sprite(k).oamindex() += 8;
  Spr070_Pokey_Bank02SpriteEntry(k, 0, 1);
}

void Spr099_VolcanoLotus_02E079(int32 k) { // 02e079
  if (!(Sprite(k).yoffscreen_flag() | Sprite(k).xoffscreen_flag())) {
    uint8 r0;
    r0 = 3;
    do {
      uint8 j = 7;
      while (ExtSprite(j).spriteid()) {
        if ((--j & 0x80) != 0)
          return;
      }
      ExtSprite(j).spriteid() = 12;
      SetHiLo(&ExtSprite(j).xpos_hi(), &ExtSprite(j).xpos_lo(),
              GetSprXPos(k) + 4);
      SetHiLo(&ExtSprite(j).ypos_hi(), &ExtSprite(j).ypos_lo(), GetSprYPos(k));
      ExtSprite(j).xspeed() = kSpr099_VolcanoLotus_FireInitialXSpeed[r0];
      ExtSprite(j).yspeed() = kSpr099_VolcanoLotus_FireInitialYSpeed[r0];
    } while ((--r0 & 0x80) == 0);
  }
}

void Spr04F_JumpingPiranhaPlant(int32 k) { // 02e0cd
  InitializeNormalSpriteRAMTables_YXPPCCCTAndPropertyTables(k);
  uint8 v6;
  v6 = sprites.tile_priority();
  sprites.tile_priority() = 16;
  Sprite(k).table1602() = ((uint8)(Sprite(k).table1570() & 8) >> 2) ^ 2;
  GenericGFXRtDraw1Tile16x16(k);
  Sprite(k).oamindex() += 4;
  Sprite(k).table1602() = ((uint8)(Sprite(k).table151c() & 4) >> 2) + 1;
  uint16 old_y;
  old_y = GetSprYPos(k);
  AddSprYPos(k, 8);
  Sprite(k).table15f6() = 10;
  GenericGFXRtDraw4Tiles8x8Square(k, 1);
  SetSprYPos(k, old_y);
  sprites.tile_priority() = v6;
  if (!game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry1(k);
    CheckPlayerAndNormalSpriteCollisions(k);
    UpdateNormalSpritePosition_Y(k);
    uint8 v1;
    v1 = Sprite(k).table00c2();
    if (v1) {
      if (v1 == 1) {
        int8 v2;
        v2 = Sprite(k).yspeed();
        if (v2 <= 63)
          Sprite(k).yspeed() = v2 + 2;
        ++Sprite(k).table1570();
        if (!sign8(Sprite(k).yspeed() + 16)) {
          Sprite(k).decrementing_table1540() = 80;
          ++Sprite(k).table00c2();
        }
      } else if (v1 == 2) {
        ++Sprite(k).table151c();
        uint8 v3;
        v3 = Sprite(k).decrementing_table1540();
        if (v3 && Sprite(k).spriteid() == 80 &&
            (Sprite(k).table1570() = 0, v3 == 64) &&
            !(Sprite(k).yoffscreen_flag() | Sprite(k).xoffscreen_flag())) {
          SprXXX_JumpingPiranhaPlant_02E1C0(k, 0x10);
          SprXXX_JumpingPiranhaPlant_02E1C0(k, 0xF0);
        } else {
          SprXXX_JumpingPiranhaPlant_02E17F(k);
        }
      } else {
        Unreachable();
      }
    } else {
      Sprite(k).yspeed() = 0;
      if (!Sprite(k).decrementing_table1540()) {
        if ((uint8)(player.xpos() - GetSprXPos(k) + 27) >= 0x37) {
          Sprite(k).yspeed() = -64;
          ++Sprite(k).table00c2();
          Sprite(k).table1602() = 0;
        }
      }
    }
  }
}

void SprXXX_JumpingPiranhaPlant_02E17F(int32 k) { // 02e17f
  ++Sprite(k).table1570();
  if ((counters.local_frames() & 3) == 0 && sign8(Sprite(k).yspeed() - 8))
    ++Sprite(k).yspeed();
  HandleNormalSpriteLevelCollision(k);
  if ((Sprite(k).table1588() & 4) != 0) {
    Sprite(k).table00c2() = 0;
    Sprite(k).decrementing_table1540() = 64;
  }
}

void SprXXX_JumpingPiranhaPlant_02E1C0(int32 k, uint8 a) { // 02e1c0
  uint8 r0;
  r0 = a;
  uint8 j = 7;
  while (ExtSprite(j).spriteid()) {
    if ((--j & 0x80) != 0)
      return;
  }
  ExtSprite(j).spriteid() = 11;
  SetHiLo(&ExtSprite(j).xpos_hi(), &ExtSprite(j).xpos_lo(), GetSprXPos(k) + 4);
  SetHiLo(&ExtSprite(j).ypos_hi(), &ExtSprite(j).ypos_lo(), GetSprYPos(k));
  ExtSprite(j).yspeed() = -48;
  ExtSprite(j).xspeed() = r0;
  SprXXX_JumpingPiranhaPlant_02E17F(k);
}

void Spr045_DirectionalCoins(int32 k) { // 02e21d
  uint8 v7;
  v7 = sprites.tile_priority();
  if (Sprite(k).decrementing_table1540() >= 0x30)
    sprites.tile_priority() = 16;
  uint16 old_ypos = mirror.current_layer1_ypos();
  mirror.current_layer1_ypos() += 1;
  if (timers.blue_pswitch()) {
    GenericGFXRtDraw1Tile16x16(k);
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    oam[64].charnum = 46;
    oam[64].flags &= 0x3F;
  } else {
    PowerUpAndItemGFXRt_DrawCoinSprite(k);
  }
  mirror.current_layer1_ypos() = old_ypos;
  sprites.tile_priority() = v7;
  if (!game_flags.sprites_locked()) {
    if ((counters.global_frames() & 3) == 0 &&
        !--extra_state.spr45_directional_coins_despawn_timer_ref())
      goto LABEL_20;
    uint8 v3;
    v3 = Sprite(k).table00c2();
    Sprite(k).xspeed() = kSpr045_DirectionalCoins_XSpeed[v3];
    Sprite(k).yspeed() = kSpr045_DirectionalCoins_YSpeed[v3];
    UpdateNormalSpritePosition_Y(k);
    UpdateNormalSpritePosition_X(k);
    if ((io.controller_hold1() & 0xF) != 0) {
      uint8 v4;
      v4 = kSpr045_DirectionalCoins_DATA_02E201[io.controller_hold1() & 0xF];
      if (kSpr045_DirectionalCoins_DATA_02E211[v4] != Sprite(k).table00c2())
        Sprite(k).table151c() = v4;
    }
    uint8 r0;
    r0 = Sprite(k).ypos_lo() & 0xF;
    if (!(r0 | Sprite(k).xpos_lo() & 0xF)) {
      Sprite(k).table00c2() = Sprite(k).table151c();
      level.xpos() = GetSprXPos(k);
      level.ypos() = GetSprYPos(k);
      level.map16_to_generate() = 6;
      GenerateTile();
      return;
    }
  }
  HandleNormalSpriteLevelCollision(k);
  if (!Sprite(k).xspeed()) {
    if (!sprites.map16_tile_being_touched_vertically_hi() &&
        sprites.map16_tile_touched_vert_lo() == 37)
      return;
  LABEL_20:
    Spr045_DirectionalCoins_02E271(k);
    return;
  }
  if (sprites.map16_tile_touched_horiz_hi() ||
      sprites.map16_tile_touched_horiz_lo() != 37)
    goto LABEL_20;
}

void Spr045_DirectionalCoins_02E271(int32 k) { // 02e271
  extra_state.spr45_directional_coins_despawn_timer_ref() = 0;
  Sprite(k).current_status() = 0;
  if (!__PAIR16__(timers.silver_pswitch(), timers.blue_pswitch()) &&
      (misc.music_register_backup() & 0x80) == 0)
    AudioManager::PlayMusic(misc.music_register_backup());
}

void Spr090_GreenGasBubble(int32 k) { // 02e311
  Spr090_GreenGasBubble_Draw(k);
  if (!game_flags.sprites_locked() && Sprite(k).current_status() == 8) {
    Sprite(k).xspeed() = kSpr090_GreenGasBubble_XSpeed[Sprite(k).table157c()];
    UpdateNormalSpritePosition_X(k);
    if ((counters.global_frames() & 3) == 0) {
      uint8 v1;
      v1 = Sprite(k).table00c2() & 1;
      uint8 v2;
      v2 = kSpr090_GreenGasBubble_Acceleration[v1] + Sprite(k).yspeed();
      Sprite(k).yspeed() = v2;
      if (v2 == kSpr090_GreenGasBubble_MaxYSpeed[v1])
        ++Sprite(k).table00c2();
    }
    UpdateNormalSpritePosition_Y(k);
    ++Sprite(k).table1570();
    SubOffscreen_Bank02_Entry1(k);
    CheckPlayerToNormalSpriteCollision(k);
  }
}

void Spr090_GreenGasBubble_Draw(int32 k) { // 02e3aa
  GetDrawInfoRes drt;
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 v1;
  v1 = (Sprite(k).table1570() >> 3) & 3;
  uint8 r2;
  r2 = kSpr090_GreenGasBubble_DATA_02E3A2[v1];
  uint8 r3;
  r3 = kSpr090_GreenGasBubble_DATA_02E3A6[v1];
  uint8 v2;
  v2 = Sprite(k).oamindex();
  for (uint8 i = 15; (i & 0x80) == 0; --i) {
    int8 v7;
    v7 = kSpr090_GreenGasBubble_DATA_02E352[i] + drt.x;
    int8 v4;
    if ((kSpr090_GreenGasBubble_DATA_02E392[i] & 2) != 0)
      v4 = v7 - r2;
    else
      v4 = r2 + v7;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v2);
    oam[64].xpos = v4;
    int8 v8;
    v8 = kSpr090_GreenGasBubble_DATA_02E362[i] + drt.y;
    int8 v6;
    if ((kSpr090_GreenGasBubble_DATA_02E392[i] & 1) != 0)
      v6 = v8 - r3;
    else
      v6 = r3 + v8;
    oam[64].ypos = v6;
    oam[64].charnum = kSpr090_GreenGasBubble_Tiles[i];
    oam[64].flags = kSpr090_GreenGasBubble_Prop[i];
    v2 += 4;
  }
  Spr070_Pokey_Bank02SpriteEntry(k, 2, 0xF);
}

void Spr04C_ExplodingBlock(int32 k) { // 02e41f
  GenericGFXRtDraw1Tile16x16(k);
  if (!game_flags.sprites_locked()) {
    uint8 v1;
    v1 = 0;
    if ((++Sprite(k).table1570() & 0x40) != 0) {
      v1 = 4;
      if ((Sprite(k).table1570() & 4) != 0)
        v1 = -4;
    }
    Sprite(k).xspeed() = v1;
    UpdateNormalSpritePosition_X(k);
    CheckPlayerAndNormalSpriteCollisions(k);
    if ((uint8)(player.xpos() - GetSprXPos(k) + 96) < 0xC0 &&
        !Sprite(k).xoffscreen_flag())
      ShatterExplodingBlock(k);
  }
}

void ShatterExplodingBlock(int32 k) { // 02e463
  Sprite(k).spriteid() = Sprite(k).table00c2();
  InitializeNormalSpriteRAMTables(k);
  Sprite(k).yspeed() = -48;
  Sprite(k).table157c() = CheckPlayerPositionRelativeToSprite_Bank23_X(k);
  level.xpos() = GetSprXPos(k);
  level.ypos() = GetSprYPos(k);
  SpawnBrickPieces(0);
}

void Spr08F_ScalePlatform(int32 k) { // 02e495
  uint8 v1;
  v1 = Sprite(k).oamindex();
  Spr08F_ScalePlatform_Sub(k);
  Sprite(k).oamindex() = v1;
}

void Spr08F_ScalePlatform_Sub(int32 k) { // 02e4a5
  SubOffscreen_Bank02_Entry3(k);
  misc.scratch7e185e() = 0;
  uint16 old_x;
  old_x = GetSprXPos(k);
  uint16 old_y;
  old_y = GetSprYPos(k);
  SetSprYPos(k, PAIR16(Sprite(k).table151c(), Sprite(k).table1534()));
  SetSprXPos(k, PAIR16(Sprite(k).table1602(), Sprite(k).table00c2()));
  uint8 ret = Spr08F_ScalePlatform_02E524(k, 2);
  SetSprXPos(k, old_x);
  SetSprYPos(k, old_y);
  if (ret) {
    ++misc.scratch7e185e();
    Spr08F_ScalePlatform_02E559(k, 0xF8);
  }
  Sprite(k).oamindex() += 8;
  if (Spr08F_ScalePlatform_02E524(k, 0)) {
    ++misc.scratch7e185e();
    Spr08F_ScalePlatform_02E559(k, 8);
  }
  if (!misc.scratch7e185e()) {
    uint8 v1;
    v1 = 2;
    uint8 v2;
    v2 = Sprite(k).ypos_lo();
    if (v2 != Sprite(k).table1534()) {
      if ((int8)(Sprite(k).ypos_hi() -
                 ((v2 < Sprite(k).table1534()) + Sprite(k).table151c())) >= 0)
        v1 = -2;
      Spr08F_ScalePlatform_02E559(k, v1);
    }
  }
}

uint8 Spr08F_ScalePlatform_02E524(int32 k, uint8 j) { // 02e524
  if ((Sprite(k).ypos_lo() & 0xF) == 0 && Sprite(k).yspeed()) {
    if ((Sprite(k).yspeed() & 0x80) != 0)
      ++j;
    level.map16_to_generate() = kSpr08F_ScalePlatform_MushrmScaleTiles[j];
    level.xpos() = GetSprXPos(k);
    level.ypos() = GetSprYPos(k);
    GenerateTile();
  }
  Spr08F_ScalePlatform_Draw(k);
  Sprite(k).table1528() = 0;
  return SolidSpriteBlock(k);
}

void Spr08F_ScalePlatform_02E559(int32 k, uint8 a) { // 02e559
  if (!game_flags.sprites_locked()) {
    UpdateNormalSpritePosition_Y(k);
    Sprite(k).yspeed() = a;
    AddHiLo(&Sprite(k).table151c(), &Sprite(k).table1534(),
            -(int8)sprites.position_disp());
  }
}

void Spr08F_ScalePlatform_Draw(int32 k) { // 02e57e
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  int8 v2;
  v2 = drt.x - 8;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), drt.idx);
  oam[64].xpos = drt.x - 8;
  oam[65].xpos = v2 + 16;
  int8 v4;
  v4 = drt.y - 1;
  oam[64].ypos = drt.y - 1;
  oam[65].ypos = v4;
  oam[64].charnum = 0x80;
  oam[65].charnum = 0x80;
  int8 v5;
  v5 = sprites.tile_priority() | Sprite(k).table15f6();
  oam[64].flags = v5;
  oam[65].flags = v5 | 0x40;
  Spr070_Pokey_Bank02SpriteEntry(k, 2, 1);
}

void Spr052_MovingLedgeHole(int32 k) { // 02e5bc
  SubOffscreen_Bank02_Entry1(k);
  if (!game_flags.sprites_locked()) {
    ++Sprite(k).table1570();
    Sprite(k).xspeed() = ((Sprite(k).table1570() & 0x80) == 0) ? -16 : 16;
    UpdateNormalSpritePosition_X(k);
  }
  Spr052_MovingLedgeHole_Draw(k);
  Spr052_MovingLedgeHole_02E5F7(k);
  if (!player.disable_object_interaction_flag() ||
      player.disable_object_interaction_flag() - 1 == k) {
    uint8 v2;
    v2 = CheckPlayerToNormalSpriteCollision(k);
    player.disable_object_interaction_flag() = (v2 & 1) ? k + 1 : 0;
  }
}

void Spr052_MovingLedgeHole_02E5F7(int32 k) { // 02e5f7
  for (int i = SpritePool::LastIndex(); i >= 0; --i) {
    if (i != k && ((counters.global_frames() ^ i) & 3) == 0 &&
        Sprite(i).current_status() >= 8) {
      int32 v2 = Sprite(i).no_level_collision_flag();
      if (!v2 || v2 - 1 == k) {
        CollInfo ci;
        Hitbox::GetSpriteClippingB(i, &ci);
        Hitbox::GetSpriteClippingA(k, &ci);
        uint8 v4;
        v4 = Hitbox::CheckContactLegacy(&ci);
        Sprite(i).no_level_collision_flag() = (v4 & 1) ? k + 1 : 0;
      }
    }
  }
}

void Spr052_MovingLedgeHole_Draw(int32 k) { // 02e637
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  for (uint8 i = 3; (i & 0x80) == 0; --i) {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = kSpr052_MovingLedgeHole_XDisp[i] + drt.x;
    oam[64].ypos = drt.y;
    oam[64].charnum = kSpr052_MovingLedgeHole_Tiles[i];
    oam[64].flags = kSpr052_MovingLedgeHole_Prop[i];
    drt.idx += 4;
  }
  Spr070_Pokey_Bank02SpriteEntry(k, 2, 3);
}

void Spr01E_Lakitu_LakituFishingLineDraw(int32 k) { // 02e67a
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  Sprite(k).oamindex() = drt.idx + 8;
  int8 v2;
  v2 = drt.x - 13;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), (uint8)(drt.idx + 8));
  oam[64].xpos = drt.x - 13;
  misc.scratch7e185e() = v2 - 8;
  oam[65].xpos = v2 - 8;
  uint8 v4;
  v4 = drt.y + 2;
  oam[64].ypos = drt.y + 2;
  misc.scratch7e18b6() = v4;
  oam[65].ypos = v4 + 64;
  oam[64].charnum = -86;
  oam[65].charnum = 36;
  oam[64].flags = 53;
  oam[65].flags = 58;
  Spr070_Pokey_Bank02SpriteEntry(k, 2, 1);
  if (!Sprite(k).xoffscreen_flag()) {
    OamEnt *v5 = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    if ((uint8)(player.on_screen_pos_x() - v5[65].xpos + 12) < 0x18 &&
        (uint8)(player.on_screen_pos_y() - v5[65].ypos + 12) < 0x18) {
      Sprite(k).table151c() = 0;
      SpawnScoreSpriteAtPlayerPosition_LakituEntry();
    }
  }
  Sprite(k).oamindex() = 56;
  uint8 v6;
  v6 = 56;
  for (int8 i = 7; i >= 0; --i) {
    OamEnt *v8 = get_OamEnt(oam_state.buf(), v6);
    v8[64].xpos = misc.scratch7e185e();
    uint8 v9;
    v9 = misc.scratch7e18b6();
    v8[64].ypos = misc.scratch7e18b6();
    misc.scratch7e18b6() = v9 + 8;
    v8[64].charnum = -119;
    v8[64].flags = 53;
    v6 += 4;
  }
  Spr070_Pokey_Bank02SpriteEntry(k, 0, 7);
}

void Spr047_SwimmingAndJumpingCheepCheep(int32 k) { // 02e727
  GenericGFXRtDraw1Tile16x16(k);
  if (!game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry1(k);
    CheckPlayerAndNormalSpriteCollisions(k);
    HandleNormalSpriteLevelCollision(k);
    SprXXX_SuperKoopas_02EB3D(k, 0);
    switch (Sprite(k).table00c2() & 1) {
    case 0x00:
      Spr047_SwimmingAndJumpingCheepCheep_Swimming(k);
      break;
    case 0x01:
      Spr047_SwimmingAndJumpingCheepCheep_Jumping(k);
      break;
    default:
      break;
    }
  }
}

void Spr047_SwimmingAndJumpingCheepCheep_Swimming(int32 k) { // 02e74e
  Sprite(k).xspeed() =
      kSpr047_SwimmingAndJumpingCheepCheep_XSpeed[Sprite(k).table157c()];
  UpdateNormalSpritePosition_X(k);
  if (!Sprite(k).decrementing_table1540()) {
    uint8 v1;
    v1 = ++Sprite(k).table1570();
    if (v1 == 4) {
      ++Sprite(k).table00c2();
      Sprite(k).decrementing_table1540() = 0x80;
      Sprite(k).yspeed() = -96;
    } else {
      Sprite(k).table157c() ^= 1;
      Sprite(k).decrementing_table1540() = (v1 != 3) ? 64 : 32;
    }
  }
}

void Spr047_SwimmingAndJumpingCheepCheep_Jumping(int32 k) { // 02e788
  uint8 v1;
  v1 = Sprite(k).decrementing_table1540();
  if (v1) {
    if (v1 < 0x70) {
      Sprite(k).xspeed() = 0;
      UpdateNormalSpritePosition_Y(k);
      int8 v2;
      v2 = Sprite(k).yspeed();
      if (v2 <= 47)
        Sprite(k).yspeed() = v2 + 2;
    }
  } else {
    Sprite(k).ypos_lo() &= 0xF0;
    ++Sprite(k).table00c2();
    Sprite(k).table1570() = 0;
    Sprite(k).decrementing_table1540() = 32;
  }
}

void Spr048_DigginChuckRock(int32 k) { // 02e7bd
  uint8 v4;
  v4 = sprites.tile_priority();
  if (Sprite(k).decrementing_table1540())
    sprites.tile_priority() = 16;
  GenericGFXRtDraw1Tile16x16(k);
  sprites.tile_priority() = v4;
  if (!game_flags.sprites_locked() && Sprite(k).decrementing_table1540() < 8) {
    SprXXX_SuperKoopas_02EB3D(k, 0);
    SubOffscreen_Bank02_Entry1(k);
    HandleNormalSpriteGravity(k);
    if (!Sprite(k).decrementing_table1540()) {
      if ((Sprite(k).table1588() & 3) != 0)
        Sprite(k).xspeed() = -Sprite(k).xspeed();
      if ((Sprite(k).table1588() & 8) != 0)
        Sprite(k).yspeed() = 16;
      if ((Sprite(k).table1588() & 4) != 0) {
        uint8 v1;
        v1 = -32;
        if (Sprite(k).yspeed() >= 0x38)
          v1 = -48;
        Sprite(k).yspeed() = v1;
        uint8 v2;
        v2 = 8;
        int8 v3;
        v3 = Sprite(k).slope_surface_its_on();
        if (v3) {
          if (v3 < 0)
            v2 = -8;
          Sprite(k).xspeed() = v2;
        }
      }
    }
    CheckPlayerAndNormalSpriteCollisions(k);
  }
}

void Spr049_ShiftingPipe(int32 k) { // 02e845
  if ((Sprite(k).table1534() & 0x80) != 0) {
    Spr049_ShiftingPipe_Draw(k);
    SubOffscreen_Bank02_Entry1(k);
    if (!(Sprite(k).xoffscreen_flag() | game_flags.sprites_locked())) {
      if ((uint8)(player.xpos() - GetSprXPos(k) + 80) < 0xA0) {
        uint8 v2;
        v2 = Sprite(k).table00c2() & 3;
        if (++Sprite(k).table1570() == kSpr049_ShiftingPipe_DATA_02E839[v2]) {
          Sprite(k).table1570() = 0;
          ++Sprite(k).table00c2();
        } else {
          uint8 v3;
          v3 = kSpr049_ShiftingPipe_YSpeed[v2];
          Sprite(k).yspeed() = v3;
          if (v3) {
            if ((Sprite(k).ypos_lo() & 0xF) == 0)
              Spr049_ShiftingPipe_GrowingPipeGfx(k, v2);
          }
          UpdateNormalSpritePosition_Y(k);
        }
      }
    }
    SolidSpriteBlock(k);
  } else {
    uint16 old_y;
    old_y = GetSprYPos(k);
    SetSprYPos(k, old_y - Sprite(k).table1534());
    Spr049_ShiftingPipe_GrowingPipeGfx(k, 3);
    SetSprYPos(k, old_y);
    Sprite(k).table1534() -= 16;
  }
}

void Spr049_ShiftingPipe_GrowingPipeGfx(int32 k, uint8 j) { // 02e8ba
  misc.scratch7e185e() = kSpr049_ShiftingPipe_LeftTileToSpawn[j];
  misc.scratch7e18b6() = kSpr049_ShiftingPipe_RightTileToSpawn[j];
  level.map16_to_generate() = misc.scratch7e185e();
  level.xpos() = GetSprXPos(k);
  level.ypos() = GetSprYPos(k);
  GenerateTile();
  level.map16_to_generate() = misc.scratch7e18b6();
  level.xpos() = GetSprXPos(k) + 16;
  level.ypos() = GetSprYPos(k);
  GenerateTile();
}

void Spr049_ShiftingPipe_Draw(int32 k) { // 02e902
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 v2;
  v2 = drt.x;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), drt.idx);
  oam[64].xpos = drt.x;
  oam[65].xpos = v2 + 16;
  int8 v4;
  v4 = drt.y - 1;
  oam[64].ypos = drt.y - 1;
  oam[65].ypos = v4;
  oam[64].charnum = -92;
  oam[65].charnum = -90;
  int8 v5;
  v5 = sprites.tile_priority() | Sprite(k).table15f6();
  oam[64].flags = v5;
  oam[65].flags = v5;
  Spr070_Pokey_Bank02SpriteEntry(k, 2, 1);
}

void Spr04B_PipeLakitu(int32 k) { // 02e93d
  uint8 v3;

  if (Sprite(k).current_status() == 2) {
    Sprite(k).table1602() = 2;
    Spr04B_PipeLakitu_Draw(k);
    return;
  }
  Spr04B_PipeLakitu_Draw(k);
  if (game_flags.sprites_locked())
    return;
  Sprite(k).table1602() = 0;
  SubOffscreen_Bank02_Entry1(k);
  CheckPlayerAndNormalSpriteCollisions(k);
  uint8 v1;
  v1 = Sprite(k).table00c2();
  switch (v1) {
  case 0:
    if (!Sprite(k).decrementing_table1540()) {
      if ((uint8)(player.xpos() - GetSprXPos(k) + 19) >= 0x36)
        sub_2E980(k, 0x90);
    }
    return;
  case 1: {
    uint8 v2;
    v2 = Sprite(k).decrementing_table1540();
    if (!v2) {
      Sprite(k).table157c() = CheckPlayerPositionRelativeToSprite_Bank23_X(k);
      sub_2E980(k, 0xC);
      return;
    }
    if (v2 < 0x7C) {
      if (v2 < 0x50)
        Sprite(k).table157c() = (counters.global_frames() & 0x20) != 0;
      return;
    }
  LABEL_16:
    v3 = -8;
    goto LABEL_17;
  }
  case 2:
    if (!Sprite(k).decrementing_table1540()) {
      sub_2E980(k, 0x80);
      return;
    }
    goto LABEL_16;
  }
  if (v1 != 3) {
    if (v1 != 4) {
      Unreachable();
      return;
    }
    if (!Sprite(k).decrementing_table1540()) {
      sub_2E980(k, 0x50);
      Sprite(k).table00c2() = 0;
      return;
    }
    v3 = 8;
  LABEL_17:
    Sprite(k).yspeed() = v3;
    UpdateNormalSpritePosition_Y(k);
    return;
  }
  uint8 v4;
  v4 = Sprite(k).decrementing_table1540();
  if (v4) {
    if (v4 == 64) {
      MakeLakituThrowSpiny(k);
    } else if (v4 < 0x40) {
      ++Sprite(k).table1602();
    }
  } else {
    sub_2E980(k, 0x20);
  }
}

void sub_2E980(int32 k, uint8 a) { // 02e980
  Sprite(k).decrementing_table1540() = a;
  ++Sprite(k).table00c2();
}

void Spr04B_PipeLakitu_Draw(int32 k) { // 02e9ec
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 v2;
  v2 = drt.x;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), drt.idx);
  oam[64].xpos = drt.x;
  oam[65].xpos = v2;
  uint8 v4;
  v4 = drt.y;
  oam[64].ypos = drt.y;
  oam[65].ypos = v4 + 16;
  uint8 v5;
  v5 = Sprite(k).table1602();
  oam[64].charnum = kSpr04B_PipeLakitu_HeadTiles[v5];
  oam[65].charnum = kSpr04B_PipeLakitu_BodyTiles[v5];
  uint8 v6;
  v6 = Sprite(k).table157c();
  int8 v7;
  v7 = v6 & 1;
  uint8 v8;
  v8 = v6 >> 1;
  int8 v9;
  v9 = 0;
  if (v7)
    v9 = 0x80;
  int8 v10;
  v10 = ((uint8)((v8 >> 1) + v9) >> 1) ^ 0x5B;
  oam[64].flags = v10;
  oam[65].flags = v10;
  Spr070_Pokey_Bank02SpriteEntry(k, 2, 1);
}

void SetBabyYoshiDynamicGraphicsPointer(int32 k) { // 02ea25
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  uint16 r0w = oam[64].charnum;
  oam[64].charnum = 6;
  *(uint16 *)&graphics.dynamic_sprite_pointers_top_lo()[6] = 32 * r0w + 0x8500;
  *(uint16 *)&graphics.dynamic_sprite_pointers_bottom_lo()[6] =
      *(uint16 *)&graphics.dynamic_sprite_pointers_top_lo()[6] + 512;
}

void CheckIfBabyYoshiCanEatNormalSprite2(int32 k) { // 02ea4e
  for (int i = SpritePool::LastIndex(); i >= 0; --i) {
    if (i != Sprite(k).table160e() && !((counters.global_frames() ^ i) & 1) &&
        i != sprites.current_slotid()) {
      sprites.second_tracked_sprite_index() = i;
      if (Sprite(i).current_status() >= 8) {
        uint8 v2;
        v2 = Sprite(i).spriteid();
        if (v2 != 112 && v2 != 14 &&
            (v2 < 0x1D || !(extra_state.growing_yoshi_timer_ref() |
                            Sprite(i).property_bits1686() & 3)))
          CheckIfBabyYoshiCanEatNormalSprite_02EA8A(k, i);
      }
    }
  }
}

void CheckIfBabyYoshiCanEatNormalSprite_02EA8A(int32 k, uint8 j) { // 02ea8a
  CollInfo ci;
  Hitbox::GetSpriteClippingB(j, &ci);
  Hitbox::GetSpriteClippingA(k, &ci);
  if (Hitbox::CheckContactLegacy(&ci)) {
    if (Sprite(k).decrementing_table163e() &&
        (CheckIfBabyYoshiCanEatNormalSprite1(k),
         extra_state.growing_yoshi_timer_ref())) {
      Sprite(k).decrementing_table163e() = 0;
    } else {
      Sprite(k).decrementing_table163e() = 55;
      int32 v2 = sprites.second_tracked_sprite_index();
      Sprite(v2).table1632() = 55;
      Sprite(k).table160e() = v2;
      Sprite(k).table157c() = GetSprXPos(k) >= GetSprXPos(v2);
    }
  }
}

void Spr08E_WarpHole(int32 k) { // 02eada
  if (CheckPlayerToNormalSpriteCollision(k)) {
    player.xspeed() = 0;
    player.xpos() = GetSprXPos(k) + 10;
  }
}

void Spr08E_WarpHole_Return02EAF1() { // 02eaf1
  ;
}

void CheckPlayerToNormalSpriteColl_SpawnFeatherFromSuperKoopa(
    int32 k) { // 02eaf2
  int32 j = FindFreeNormalSpriteSlot_HighPriority();
  if (j >= 0) {
    Sprite(j).current_status() = 8;
    Sprite(j).spriteid() = 119;
    SetSprXPos(j, GetSprXPos(k));
    SetSprYPos(j, GetSprYPos(k));
    InitializeNormalSpriteRAMTables(j);
    Sprite(j).decrementing_table154c() = 48;
    Sprite(j).yspeed() = -48;
  }
}

void SprXXX_SuperKoopas(int32 k) { // 02eb31
  SprXXX_SuperKoopas_Draw(k);
  if (Sprite(k).current_status() == 2) {
    SprXXX_SuperKoopas_02EB3D(k, 4);
  } else if (!game_flags.sprites_locked()) {
    SubOffscreen_Bank02_Entry1(k);
    CheckPlayerAndNormalSpriteCollisions(k);
    UpdateNormalSpritePosition_X(k);
    UpdateNormalSpritePosition_Y(k);
    if (Sprite(k).spriteid() == 115) {
      switch (Sprite(k).table00c2()) {
      case 0x00:
        SprXXX_SuperKoopas_GroundedSuperKoopaState00_Running(k);
        break;
      case 0x01:
        SprXXX_SuperKoopas_GroundedSuperKoopaState01_Jumping(k);
        break;
      case 0x02:
        SprXXX_SuperKoopas_GroundedSuperKoopaState02_Flying(k);
        break;
      default:
        break;
      }
    } else {
      Sprite(k).xspeed() =
          kSprXXX_SuperKoopas_NonGroundedKoopaXSpeed[Sprite(k).table157c()];
      SprXXX_SuperKoopas_02EBF8(k);
      if ((counters.global_frames() & 1) == 0 &&
          !sign8(Sprite(k).yspeed() + 16))
        --Sprite(k).yspeed();
    }
  }
}

void SprXXX_SuperKoopas_02EB3D(int32 k, uint8 j) { // 02eb3d
  if ((counters.local_frames() & 4) != 0)
    ++j;
  Sprite(k).table1602() = j;
}

void SprXXX_SuperKoopas_GroundedSuperKoopaState00_Running(int32 k) { // 02eb8d
  uint8 r1;
  r1 = 0;
  uint8 r0;
  r0 = 0;
  uint8 v1;
  v1 = Sprite(k).table157c();
  uint8 v2;
  v2 = Sprite(k).xspeed();
  if (v2 != kSprXXX_SuperKoopas_MaxXSpeed[v1]) {
    uint8 v3;
    v3 = kSprXXX_SuperKoopas_XAcceleration[v1] + v2;
    if (!r1)
      Sprite(k).xspeed() = v3;
    ++r0;
  }
  if (++Sprite(k).table151c() == 48)
    SprXXX_SuperKoopas_02EBCA(k);
  else
    SprXXX_SuperKoopas_02EBB5(k, r0);
}

void SprXXX_SuperKoopas_02EBB5(int32 k, uint8 r0) { // 02ebb5
  uint8 v1;
  v1 = (counters.global_frames() & 4) != 0;
  if (!r0)
    v1 += 6;
  Sprite(k).table1602() = v1;
}

void SprXXX_SuperKoopas_02EBCA(int32 k) { // 02ebca
  ++Sprite(k).table00c2();
  Sprite(k).yspeed() = -48;
}

void SprXXX_SuperKoopas_GroundedSuperKoopaState01_Jumping(int32 k) { // 02ebd1
  uint8 v1;
  v1 = Sprite(k).yspeed() + 2;
  Sprite(k).yspeed() = v1;
  if (!sign8(v1 - 20))
    ++Sprite(k).table00c2();
  SprXXX_SuperKoopas_02EBB5(k, 0);
  ++Sprite(k).table1602();
}

void SprXXX_SuperKoopas_GroundedSuperKoopaState02_Flying(int32 k) { // 02ebe7
  Sprite(k).xspeed() = kSprXXX_SuperKoopas_MaxXSpeed[Sprite(k).table157c()];
  if (Sprite(k).yspeed())
    Sprite(k).yspeed()--;
  SprXXX_SuperKoopas_02EBF8(k);
}

void SprXXX_SuperKoopas_02EBF8(int32 k) { // 02ebf8
  Sprite(k).table1602() = ((counters.global_frames() & 4) != 0) ? 3 : 2;
}

void SprXXX_SuperKoopas_Draw(int32 k) { // 02ecde
  GetDrawInfoRes drt;
  uint8 v4;
  int8 v5;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r2;
  r2 = Sprite(k).table157c();
  uint8 r5;
  r5 = Sprite(k).table15f6() & 0xE;
  uint8 r3;
  r3 = 4 * Sprite(k).table1602();
  uint8 r4;
  r4 = 0;
  do {
    uint8 v2;
    v2 = r4 + r3;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].ypos = kSprXXX_SuperKoopas_YDisp[(uint8)(r4 + r3)] + drt.y;
    oam[64].charnum = kSprXXX_SuperKoopas_Tiles[v2];
    sprites.oamtile_size_buffer()[(drt.idx >> 2) + 64] =
        kSprXXX_SuperKoopas_TileSize[v2];
    if ((kSprXXX_SuperKoopas_Prop[v2] & 2) != 0) {
      if (Sprite(sprites.current_slotid()).table1534()) {
        v4 =
            kSprXXX_SuperKoopas_DATA_02ED39[(counters.local_frames() & 2) != 0];
      } else {
        v4 = 8;
        if (Sprite(sprites.current_slotid()).spriteid() >= 0x72)
          v4 = 4;
      }
      v5 = (kSprXXX_SuperKoopas_Prop[v2] | v4) & ~2;
    } else {
      v5 = r5 | kSprXXX_SuperKoopas_Prop[v2];
    }
    if (!(r2 & 1)) {
      v2 += 36;
      v5 |= 0x40;
    }
    oam[64].flags = sprites.tile_priority() | v5;
    oam[64].xpos = kSprXXX_SuperKoopas_XDisp[v2] + drt.x;
    drt.idx += 4;
  } while (++r4 != 4);
  Spr070_Pokey_Bank02SpriteEntry(k, 0xFF, 3);
}

void Spr061_SkullRaft_Init(int32 k) { // 02ed8a
  sprites.floating_skull_speed() = 0;
  ++Sprite(k).table00c2();
  uint8 r0;
  r0 = 2;
  do {
    int32 j = FindFreeNormalSpriteSlot_HighPriority();
    if (j >= 0) {
      Sprite(j).current_status() = 8;
      Sprite(j).spriteid() = 97;
      SetSprYPos(j, GetSprYPos(k));
      SetSprXPos(j, GetSprXPos(k) + kSpr061_SkullRaft_Init_XPosOffset[r0]);
      InitializeNormalSpriteRAMTables(j);
    }
  } while ((--r0 & 0x80) == 0);
}

void Spr061_SkullRaft(int32 k) { // 02edd8
  if (!Sprite(k).table00c2() ||
      (SubOffscreen_Bank02_Entry1(k), Sprite(k).current_status())) {
    GenericGFXRtDraw1Tile16x16(k);
    int8 v2;
    v2 = ((counters.local_frames() & 8) != 0) ? -30 : -32;
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
    oam[64].charnum = v2;
    if (oam[64].ypos < 0xF0)
      oam[64].ypos += 3;
    if (!game_flags.sprites_locked()) {
      uint8 r0;
      r0 = 0;
      for (int i = SpritePool::LastIndex(); i >= 0; --i) {
        if (Sprite(i).current_status() && Sprite(i).spriteid() == 97 &&
            (Sprite(i).table1588() & 0xF) != 0)
          r0 = Sprite(i).table1588() & 0xF;
      }
      Sprite(k).xspeed() = sprites.floating_skull_speed();
      if (!sign8(Sprite(k).yspeed() - 32))
        Sprite(k).yspeed() = 32;
      HandleNormalSpriteGravity(k);
      if ((Sprite(k).table1588() & 4) != 0)
        Sprite(k).yspeed() = 16;
      if (CheckPlayerToNormalSpriteCollision(k) &&
          (player.yspeed() & 0x80) == 0) {
        sprites.floating_skull_speed() = 12;
        OamEnt *v5 = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
        ++v5[64].ypos;
        misc.player_on_solid_sprite() = 1;
        player.in_air_flag() = 0;
        uint8 r1;
        r1 = player.riding_yoshi_flag() ? 44 : 28;
        player.ypos() = GetSprYPos(k) - r1;
        if ((player.blocked_flags() & 1) == 0)
          player.xpos() += (int8)sprites.position_disp();
      }
    }
  } else {
    for (int j = SpritePool::LastIndex(); j >= 0; --j) {
      if (Sprite(j).spriteid() == 97)
        Sprite(j).current_status() = 0;
    }
  }
}

void Spr06A_CoinGameCloud(int32 k) { // 02eeb5
  if (!Sprite(k).table00c2()) {
    ++Sprite(k).table00c2();
    counters.pink_berry_cloud_coins() = 0;
  }
  if (!game_flags.sprites_locked()) {
    if ((counters.local_frames() & 0x7F) == 0 && Sprite(k).table1570() < 0xB) {
      ++Sprite(k).table1570();
      Spr06A_CoinGameCloud_02EF67(k);
    }
    if ((counters.local_frames() & 1) == 0) {
      uint16 r0w = GetSprYPos(k);
      uint16 r2w = 0x110;
      bool v1;
      v1 = r0w >= r2w;
      if (Sprite(k).table1570() >= 0xB) {
        SubOffscreen_Bank02_Entry1(k);
        v1 = 1;
      }
      uint8 v2;
      v2 = Sprite(k).yspeed();
      if (v2 != kSpr06A_CoinGameCloud_MaxYSpeed[v1])
        Sprite(k).yspeed() = kSpr06A_CoinGameCloud_Acceleration[v1] + v2;
    }
    UpdateNormalSpritePosition_Y(k);
    Sprite(k).xspeed() = 8;
    UpdateNormalSpritePosition_X(k);
  }
  uint8 v4;
  v4 = Sprite(k).oamindex();
  Sprite(k).oamindex() = v4 + 4;
  GenericGFXRtDraw1Tile16x16(k);
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  oam[64].charnum = 96;
  oam[64].flags = (8 * counters.local_frames()) & 0xC0 | 0x30;
  Sprite(k).oamindex() = v4;
  GetDrawInfoRes drt;
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  oam = get_OamEnt(oam_state.buf(), Sprite(k).oamindex());
  oam[64].xpos = drt.x + 4;
  oam[64].ypos = drt.y + 4;
  oam[64].charnum = 77;
  oam[64].flags = 57;
  Spr070_Pokey_Bank02SpriteEntry(k, 0, 0);
}

void Spr06A_CoinGameCloud_02EF67(int32 k) { // 02ef67
  if (counters.pink_berry_cloud_coins() < 0xA) {
    if (Sprite(k).table1570() < 0xB) {
      uint8 v2;
      v2 = 7;
      while (ExtSprite(v2).spriteid()) {
        if ((--v2 & 0x80) != 0)
          return;
      }
      ExtSprite(v2).spriteid() = 10;
      SetHiLo(&ExtSprite(v2).xpos_hi(), &ExtSprite(v2).xpos_lo(),
              GetSprXPos(k) + 4);
      SetHiLo(&ExtSprite(v2).ypos_hi(), &ExtSprite(v2).ypos_lo(),
              GetSprYPos(k));
      ExtSprite(v2).yspeed() = -48;
      ExtSprite(v2).xspeed() = 0;
      ExtSprite(v2).table1765() = 0;
    }
  } else {
    uint8 v1;
    v1 = 11;
    while (Sprite(v1).current_status()) {
      if (--v1 == 9) {
        v1 = FindFreeNormalSpriteSlot_HighPriority();
        if ((v1 & 0x80) != 0)
          return;
        break;
      }
    }
    Sprite(v1).current_status() = 8;
    Sprite(v1).spriteid() = 120;
    SetSprXPos(v1, GetSprXPos(k));
    SetSprYPos(v1, GetSprYPos(k));
    InitializeNormalSpriteRAMTables(v1);
    Sprite(v1).yspeed() = -32;
    ++Sprite(v1).table157c();
  }
}

void Spr086_Wiggler_Init(int32 k) { // 02eff2
  Spr086_Wiggler_Init_GetWigglerSegmentPosIndex(k);
  uint8 *v2;
  v2 = g_ram + 0x10000 + extra_state.spr86_wiggler_segment_pos_ptr_ref().addr;
  for (int i = 126; i >= 0; i -= 2) {
    v2[i] = Sprite(k).xpos_lo();
    v2[i + 1] = Sprite(k).ypos_lo();
  }
  Sprite(k).table157c() = CheckPlayerPositionRelativeToSprite_Bank23_X(k);
}

void Spr086_Wiggler_Init_GetWigglerSegmentPosIndex(uint8 k) { // 02f011
  extra_state.spr86_wiggler_segment_pos_ptr_ref().addr =
      PAIR16(kSpr086_Wiggler_Init_WigglerSegmentTablePointerHi[k & 3],
             kSpr086_Wiggler_Init_WigglerSegmentTablePointerLo[k & 3]) +
      0x9a7b;
  extra_state.spr86_wiggler_segment_pos_ptr_ref().bank = 127;
}

void Spr086_Wiggler(int32 k) { // 02f035
  GetDrawInfoRes drt;

  Spr086_Wiggler_Init_GetWigglerSegmentPosIndex(k);
  if (!game_flags.sprites_locked()) {
    CheckNormalSpriteToNormalSpriteCollision(k);
    uint8 v1;
    v1 = Sprite(k).decrementing_table1540();
    if (v1) {
      uint8 v2;
      if (v1 == 1)
        v2 = 8;
      else
        v2 = v1 & 0xE;
      Sprite(k).table15f6() = v2 | Sprite(k).table15f6() & 0xF1;
    } else {
      UpdateNormalSpritePosition_X(k);
      UpdateNormalSpritePosition_Y(k);
      SubOffscreen_Bank02_Entry1(k);
      ++Sprite(k).table1570();
      if (Sprite(k).table151c()) {
        ++Sprite(k).table1570();
        if ((++Sprite(k).table1534() & 0x3F) == 0)
          Sprite(k).table157c() =
              CheckPlayerPositionRelativeToSprite_Bank23_X(k);
      }
      uint8 v3;
      v3 = Sprite(k).table157c();
      if (Sprite(k).table151c())
        v3 += 2;
      Sprite(k).xspeed() = kSpr086_Wiggler_XSpeed[v3];
      ++Sprite(k).yspeed();
      HandleNormalSpriteLevelCollision(k);
      if ((Sprite(k).table1588() & 3) != 0 ||
          (Sprite(k).table1588() & 4) == 0) {
        if (!Sprite(k).decrementing_table15ac()) {
          Sprite(k).table157c() ^= 1;
          Sprite(k).table1602() = 0;
          Sprite(k).decrementing_table15ac() = 8;
        }
      } else {
        SetNormalSpriteYSpeedBasedOnSlope(k);
      }
      Spr086_Wiggler_02F0DB(k);
      uint8 v4;
      v4 = Sprite(k).table1602();
      Sprite(k).table1602() = v4 + 1;
      if ((v4 & 7) == 0)
        Sprite(k).table00c2() =
            Sprite(k).table157c() | (2 * Sprite(k).table00c2());
    }
  }
  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(k)).idx == 0xff)
    return;
  uint8 r3;
  r3 = Sprite(k).table1570();
  uint8 r7;
  r7 = Sprite(k).table15f6();
  uint8 r8;
  r8 = Sprite(k).table151c();
  uint8 r2;
  r2 = Sprite(k).table00c2();
  uint8 v6;
  v6 = drt.idx + 4;
  uint8 v7;
  v7 = 0;
  uint8 ka;
  do {
    ka = v7;
    uint8 r6;
    r6 = (v7 + (r3 >> 3)) & 3;
    uint8 v24;
    v24 = v6;
    uint8 v8;
    v8 = kSpr086_Wiggler_DATA_02F103[v7];
    if (r8)
      v8 = (v8 >> 1) & 0xFE;
    uint8 *v9;
    v9 = g_ram + 0x10000 +
         extra_state.spr86_wiggler_segment_pos_ptr_ref().addr + v8;
    get_OamEnt(oam_state.buf(), v24)[64].xpos =
        v9[0] - mirror.current_layer1_xpos();
    int8 v10;
    v10 =
        v9[1] - mirror.current_layer1_ypos() - kSpr086_Wiggler_WigglerYDisp[r6];
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v24);
    oam[64].ypos = v10;
    uint8 v12;
    v12 = -116;
    if (v7)
      v12 = kSpr086_Wiggler_WigglerTiles[r6];
    oam[64].charnum = v12;
    int8 v13;
    v13 = sprites.tile_priority() | r7;
    int8 v14;
    v14 = r2 & 1;
    r2 >>= 1;
    if (!v14)
      v13 |= 0x40;
    oam[64].flags = v13;
    sprites.oamtile_size_buffer()[(v24 >> 2) + 64] = 2;
    v6 = v24 + 4;
    ++v7;
  } while (ka != 4);
  uint8 v15;
  v15 = Sprite(sprites.current_slotid()).oamindex();
  OamEnt *v16 = get_OamEnt(oam_state.buf(), v15);
  int32 v17 = sprites.current_slotid();
  uint8 flags;
  if (r8) {
    v16[64].xpos =
        kSpr086_Wiggler_EyeXDisp[Sprite(sprites.current_slotid()).table157c()] +
        v16[65].xpos;
    v16[64].ypos = v16[65].ypos;
    v16[64].charnum = -120;
    flags = v16[65].flags;
  } else {
    v16[64].xpos = kSpr086_Wiggler_FlowerXDisp[Sprite(sprites.current_slotid())
                                                   .table157c()] +
                   v16[65].xpos;
    v16[64].ypos = v16[65].ypos - 8;
    v16[64].charnum = -104;
    flags = v16[65].flags & 0xF1 | 0xA;
  }
  get_OamEnt(oam_state.buf(), v15)[64].flags = flags;
  sprites.oamtile_size_buffer()[(v15 >> 2) + 64] = 0;
  Spr070_Pokey_Bank02SpriteEntry(v17, 0xFF, 5);
  if ((uint16)(GetSprXPos(v17) - player.xpos() + 80) < 0xA0 &&
      Sprite(v17).current_status() == 8) {
    uint8 r0;
    r0 = 4;
    uint8 v19;
    v19 = Sprite(v17).oamindex();
    do {
      OamEnt *v20 = get_OamEnt(oam_state.buf(), v19);
      if ((uint8)(v20[65].xpos - player.on_screen_pos_x() + 12) < 0x18) {
        uint8 v21;
        v21 = v20[65].ypos - player.on_screen_pos_y() - 16;
        if (player.riding_yoshi_flag())
          v21 -= 16;
        if ((uint8)(v21 + 12) < 0x18) {
          if (timers.star_power()) {
            Sprite(v17).current_status() = 2;
            Sprite(v17).yspeed() = -48;
            uint8 v23;
            v23 = ++player.star_kill_count();
            if (player.star_kill_count() >= 9) {
              v23 = 9;
              player.star_kill_count() = 9;
            }
            GivePoints(v17, v23);
            if (player.star_kill_count() < 8)
              AudioManager::PlaySfx1(
                  kSpr086_Wiggler_StompSounds[player.star_kill_count() - 1]);
            return;
          }
          if (!(HIBYTE(player.on_screen_pos_y()) |
                Sprite(v17).decrementing_table154c())) {
            Sprite(v17).decrementing_table154c() = 8;
            if (!counters.consecutive_enemies_stomped() &&
                sign8(player.yspeed() - 8)) {
              DamagePlayer_Hurt();
            } else {
              AudioManager::PlaySfx1(3);
              BoostMarioSpeed();
              if (!(Sprite(v17).table15d0() | Sprite(v17).table151c())) {
                SpawnContactEffectFromAbove(v17);
                uint8 v22;
                v22 = counters.consecutive_enemies_stomped()++;
                GivePoints(v17, v22);
                Sprite(v17).decrementing_table1540() = 64;
                ++Sprite(v17).table151c();
                Spr086_Wiggler_02F2D7(v17);
              }
            }
            return;
          }
        }
      }
      v19 += 4;
    } while ((--r0 & 0x80) == 0);
  }
}

void Spr086_Wiggler_02F0DB(int32 k) { // 02f0db
  uint8 *v2;
  v2 = g_ram + 0x10000 + extra_state.spr86_wiggler_segment_pos_ptr_ref().addr;
  memmove(v2 + 2, v2, 0x7E);
  v2[0] = Sprite(k).xpos_lo();
  v2[1] = Sprite(k).ypos_lo();
}

void Spr086_Wiggler_02F2D7(int32 k) { // 02f2d7
  uint8 j = 7;
  while (ExtSprite(j).spriteid()) {
    if ((--j & 0x80) != 0)
      return;
  }
  ExtSprite(j).spriteid() = 14;
  ExtSprite(j).table1765() = 1;
  SetHiLo(&ExtSprite(j).xpos_hi(), &ExtSprite(j).xpos_lo(), GetSprXPos(k));
  SetHiLo(&ExtSprite(j).ypos_hi(), &ExtSprite(j).ypos_lo(), GetSprYPos(k));
  ExtSprite(j).yspeed() = -48;
  ExtSprite(j).xspeed() = -Sprite(k).xspeed();
}

void Spr08A_Bird(int32 k) { // 02f317
  if (Sprite(k).decrementing_table15ac())
    Sprite(k).table1602() = 4;
  Spr08A_Bird_Draw(k);
  UpdateNormalSpritePosition_X(k);
  UpdateNormalSpritePosition_Y(k);
  Sprite(k).yspeed() += 3;
  uint8 v1;
  v1 = Sprite(k).table00c2();
  if (v1) {
    if (v1 == 1) {
      Sprite(k).yspeed() = 0;
      Sprite(k).xspeed() = 0;
      Sprite(k).table1602() = 0;
      uint8 v2;
      v2 = Sprite(k).decrementing_table1540();
      if (v2) {
        if (v2 < 8)
          ++Sprite(k).table1602();
      } else if (Sprite(k).table1570()) {
        --Sprite(k).table1570();
        Sprite(k).decrementing_table1540() = GetRand() & 0x15 | 0xA;
      } else {
        Sprite(k).table00c2() = 0;
        if ((GetRand() & 1) != 0)
          Sprite(k).table1570() = (GetRand() & 3) + 2;
        else
          Spr08A_Bird_02F3C1(k);
      }
    } else {
      Unreachable();
    }
  } else {
    Sprite(k).xspeed() = kSpr08A_Bird_XSpeed[Sprite(k).table157c()];
    Sprite(k).table1602() = 0;
    if ((Sprite(k).yspeed() & 0x80) == 0 && Sprite(k).ypos_lo() >= 0xE8) {
      Sprite(k).ypos_lo() &= 0xF8;
      Sprite(k).yspeed() = -16;
      if ((uint8)(Sprite(k).xpos_lo() + 48) < 0x60) {
        if (!Sprite(k).decrementing_table154c()) {
          Spr08A_Bird_02F3C1(k);
          Sprite(k).decrementing_table154c() = 16;
        }
      } else if (Sprite(k).table1570()) {
        --Sprite(k).table1570();
      } else {
        ++Sprite(k).table00c2();
        Sprite(k).table1570() = kSpr08A_Bird_DATA_02F33C[GetRand() & 3];
      }
    }
  }
}

void Spr08A_Bird_02F3C1(int32 k) { // 02f3c1
  Sprite(k).table157c() ^= 1;
  Sprite(k).decrementing_table15ac() = 10;
  Sprite(k).table1570() = (GetRand() & 3) + 2;
}

void Spr08A_Bird_Draw(int32 k) { // 02f3ea
  uint8 r2;
  r2 = kSpr08A_Bird_Direction[Sprite(k).table157c()] |
       kSpr08A_Bird_Palette[k & 3];
  uint8 v1;
  v1 = kSpr08A_Bird_BirdOAMIndex[k & 3];
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v1);
  oam->xpos = Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
  oam->ypos = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
  oam->charnum = kSpr08A_Bird_Tiles[Sprite(k).table1602()];
  oam->flags = r2;
  sprites.oamtile_size_buffer()[v1 >> 2] = 0;
}

void Spr08B_FireplaceSmoke(int32 k) { // 02f434
  ++Sprite(k).table1570();
  uint8 v1;
  v1 = 4;
  if ((Sprite(k).table1570() & 0x40) != 0)
    v1 = -2;
  Sprite(k).xspeed() = v1;
  Sprite(k).yspeed() = -4;
  UpdateNormalSpritePosition_Y(k);
  if (!Sprite(k).decrementing_table1540())
    UpdateNormalSpritePosition_X(k);
  Spr08B_FireplaceSmoke_Draw(k);
  if ((uint8)(Sprite(k).ypos_lo() - mirror.current_layer1_ypos()) == 0xF0)
    Sprite(k).current_status() = 0;
}

void Spr08B_FireplaceSmoke_Draw(int32 k) { // 02f47c
  if ((counters.local_frames() & 0xF) == 0)
    ++Sprite(k).table151c();
  uint8 r0;
  r0 = kSpr08B_FireplaceSmoke_DATA_02F463[Sprite(k).table151c()];
  uint8 v1;
  v1 = Sprite(k).oamindex();
  int8 v4;
  v4 = Sprite(k).xpos_lo() - mirror.current_layer1_xpos();
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v1);
  oam[64].xpos = v4 - r0;
  oam[65].xpos = r0 + v4;
  int8 v3;
  v3 = Sprite(k).ypos_lo() - mirror.current_layer1_ypos();
  oam[64].ypos = v3;
  oam[65].ypos = v3;
  oam[64].charnum = -59;
  oam[65].charnum = -59;
  oam[64].flags = 5;
  oam[65].flags = 69;
  v1 >>= 2;
  sprites.oamtile_size_buffer()[v1 + 64] = 2;
  sprites.oamtile_size_buffer()[v1 + 65] = 2;
}

void Spr08C_SideExitAndFireplace(int32 k) { // 02f4d5
  game_flags.side_exits() = 1;
  if ((Sprite(k).xpos_lo() & 0x10) == 0) {
    Spr08C_SideExitAndFireplace_Draw(k);
    Spr08C_SideExitAndFireplace_SmokeSpawn();
  }
}

void Spr08C_SideExitAndFireplace_Draw(int32 k) { // 02f4eb
  uint8 v1;
  v1 = Sprite(k).oamindex() + 8;
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v1);
  oam[64].xpos = -72;
  oam[65].xpos = -72;
  oam[64].ypos = -80;
  oam[65].ypos = -72;
  if ((counters.global_frames() & 3) == 0 && (GetRand() & 3) == 0)
    ++Sprite(k).table00c2();
  uint8 v3;
  v3 = Sprite(k).table00c2() & 1;
  OamEnt *v4 = get_OamEnt(oam_state.buf(), v1);
  v4[64].charnum = kSpr08C_SideExitAndFireplace_TopTile[v3];
  v4[65].charnum = kSpr08C_SideExitAndFireplace_BottomTile[v3];
  v4[64].flags = 53;
  v4[65].flags = 53;
  uint8 v5;
  v5 = v1 >> 2;
  sprites.oamtile_size_buffer()[v5 + 64] = 0;
  sprites.oamtile_size_buffer()[v5 + 65] = 0;
}

void Spr08C_SideExitAndFireplace_SmokeSpawn() { // 02f53e
  if ((counters.local_frames() & 0x3F) == 0)
    Spr08C_SideExitAndFireplace_SmokeSpawn_CheckEmptySlot();
}

void Spr08C_SideExitAndFireplace_SmokeSpawn_CheckEmptySlot() { // 02f548
  int32 j = SpritePool::AllocateSlot(true);
  if (j < 0)
    return;
  Sprite(j).spriteid() = -117;
  Sprite(j).current_status() = 8;
  InitializeNormalSpriteRAMTables(j);
  SetSprXYPos(j, 0xbb, 0xe0);
  Sprite(j).decrementing_table1540() = 32;
}

void Spr08D_GhostHouseDoor(int32 k) { // 02f5d0
  if ((uint8)mirror.current_layer1_xpos() < 0x46) {
    uint8 v0;
    v0 = 9;
    uint8 v1;
    v1 = -96;
    do {
      uint8 r2;
      r2 = 0;
      uint8 v2;
      v2 = kSpr08D_GhostHouseDoor_DATA_02F59E[v0];
      uint8 r0;
      r0 = v2 - mirror.current_layer1_xpos();
      if (kSpr08D_GhostHouseDoor_DATA_02F5A8[v0] !=
          (uint8)((v2 < (uint8)mirror.current_layer1_xpos()) +
                  HIBYTE(mirror.current_layer1_xpos())))
        ++r2;
      OamEnt *oam;
      oam = get_OamEnt(oam_state.buf(), v1);
      oam[64].xpos = r0;
      oam[64].ypos = kSpr08D_GhostHouseDoor_YDisp[v0];
      oam[64].charnum = kSpr08D_GhostHouseDoor_Tile[v0];
      oam[64].flags = kSpr08D_GhostHouseDoor_Prop[v0];
      sprites.oamtile_size_buffer()[(v1 >> 2) + 64] = r2 | 2;
      v1 += 4;
      --v0;
    } while ((v0 & 0x80) == 0);
  }
}

void DrawNoYoshiSign() { // 02f639
  uint8 v0;
  v0 = 7;
  uint8 v1;
  v1 = -80;
  do {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v1);
    oam[64].xpos = kDrawNoYoshiSign_XDisp[v0] - 64;
    oam[64].ypos = kDrawNoYoshiSign_YDisp[v0] + 112;
    oam[64].charnum = kDrawNoYoshiSign_Tiles[v0];
    oam[64].flags = kDrawNoYoshiSign_Prop[v0];
    sprites.oamtile_size_buffer()[(v1 >> 2) + 64] = 2;
    v1 += 4;
    --v0;
  } while ((v0 & 0x80) == 0);
}

void DrawBigCastleGate() { // 02f66e
  uint8 v0;
  v0 = timers.no_yoshi_intro_door_timer();
  if (timers.no_yoshi_intro_door_timer())
    --timers.no_yoshi_intro_door_timer();
  if (v0 == 0xB0)
    AudioManager::PlaySfx3(15);
  if (v0 == 1)
    AudioManager::PlaySfx3(16);
  if (v0 >= 0x30) {
    if (v0 < 0x81)
      v0 = 48;
    else
      v0 = -(int8)(v0 + 79);
  }
  DrawBigCastleGate_DrawBigCastleGate(v0);
}

void DrawBigCastleGate_DrawBigCastleGate(uint8 r0) { // 02f6b8
  uint8 v0;
  v0 = 11;
  uint8 v1;
  v1 = -80;
  do {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), v1);
    oam->xpos = kDrawBigCastleGate_XDisp[v0] - 72;
    oam->ypos =
        kDrawBigCastleGate_YDisp[v0] + 80 - mirror.current_layer1_ypos() - r0;
    oam->charnum = -91;
    oam->flags = 33;
    sprites.oamtile_size_buffer()[v1 >> 2] = 2;
    v1 += 4;
    --v0;
  } while ((v0 & 0x80) == 0);
}

void DrawGhostHouseEntranceDoor() { // 02f759
  uint8 v0;
  v0 = timers.no_yoshi_intro_door_timer();
  if (timers.no_yoshi_intro_door_timer())
    --timers.no_yoshi_intro_door_timer();
  if (v0 == 118)
    AudioManager::PlaySfx3(15);
  if (v0 == 8)
    AudioManager::PlaySfx3(16);
  uint8 r3;
  r3 = kDrawGhostHouseEntranceDoor_AnimationFrame[v0 >> 3];
  uint8 v1;
  v1 = 7;
  uint8 r0;
  r0 = -72 - mirror.current_layer1_xpos();
  uint8 r1;
  r1 = 96 - mirror.current_layer1_ypos();
  do {
    uint8 r2;
    r2 = v1;
    uint8 v2;
    v2 = kDrawGhostHouseEntranceDoor_OAMIndexes[v1];
    uint8 v3;
    v3 = v1 + 8 * r3;
    uint8 v5;
    if ((v2 & 0x80) != 0) {
      OamEnt *oam;
      oam = get_OamEnt(oam_state.buf(), v2);
      oam->xpos = kDrawGhostHouseEntranceDoor_XDisp[v3] + r0;
      oam->charnum = kDrawGhostHouseEntranceDoor_Tiles[v3];
      v5 = r2;
      int v9;
      v9 = r2;
      oam->ypos = kDrawGhostHouseEntranceDoor_YDisp[r2] + r1;
      uint8 v10;
      v10 = kDrawGhostHouseEntranceDoor_Prop[v9];
      if (r3 >= 3)
        v10 ^= 0x40;
      oam->flags = v10;
      sprites.oamtile_size_buffer()[v2 >> 2] = 2;
    } else {
      OamEnt *v4 = get_OamEnt(oam_state.buf(), v2);
      v4[64].xpos = kDrawGhostHouseEntranceDoor_XDisp[v3] + r0;
      v4[64].charnum = kDrawGhostHouseEntranceDoor_Tiles[v3];
      v5 = r2;
      int v6;
      v6 = r2;
      v4[64].ypos = kDrawGhostHouseEntranceDoor_YDisp[r2] + r1;
      uint8 v7;
      v7 = kDrawGhostHouseEntranceDoor_Prop[v6];
      if (r3 >= 3)
        v7 ^= 0x40;
      v4[64].flags = v7;
      sprites.oamtile_size_buffer()[(v2 >> 2) + 64] = 2;
    }
    v1 = v5 - 1;
  } while ((v1 & 0x80) == 0);
}

void ProcessClusterSprites() { // 02f810
  for (uint8 i = 19; (i & 0x80) == 0; --i) {
    sprites.current_slotid() = i;
    uint8 v2;
    v2 = ClusterSprite(i).spriteid();
    if (v2)
      ProcessClusterSprites_02F821(i, v2);
  }
}

void ProcessClusterSprites_Return02F820(uint8 k) { // 02f820
  ;
}

void ClusterSprite::Update(uint8 id) {
  switch (id) {
  case 0x00:
    ProcessClusterSprites_Return02F820(index);
    break;
  case 0x01:
    ClusterSpr01_1up(index);
    break;
  case 0x02: /* NULL in legacy table */
    break;
  case 0x03:
  case 0x08:
    ClusterSpr03_BooCeiling(index);
    break;
  case 0x04:
    ClusterSpr04_BooRing(index);
    break;
  case 0x05:
    ClusterSpr05_CandleFlame(index);
    break;
  case 0x06:
    ClusterSpr06_SumoBroFlame(index);
    break;
  case 0x07:
    ClusterSpr07_ReappearingBoo(index);
    break;
  default:
    break;
  }
}

void ProcessClusterSprites_02F821(uint8 k, uint8 a) { // 02f821
  ClusterSprite(k).Update(a);
}

void ClusterSpr07_ReappearingBoo(uint8 k) { // 02f83d
  uint8 v6;

  uint8 v1;
  v1 = sprites.disappearing_boo_frame_counter();
  misc.scratch7e185e() = sprites.disappearing_boo_frame_counter();
  if (!k) {
    --sprites.disappearing_boo_frame_counter();
    if (!v1) {
      ++boo_ring.boo_ring_index();
      sprites.disappearing_boo_frame_counter() = -1;
    }
  }
  if (!v1) {
    if (timers.disappearing_sprite()) {
      ClusterSprite(k).spriteid() = 0;
      boo_ring.boo_ring_index() = 0;
      return;
    }
    uint8 r0;
    r0 = ClusterSprite(k).table1e66();
    uint8 r1;
    r1 = ClusterSprite(k).table1e52();
    if ((boo_ring.boo_ring_index() & 1) == 0) {
      r0 = ClusterSprite(k).table1e8e();
      r1 = ClusterSprite(k).table1e7a();
    }
    SetHiLo(&ClusterSprite(k).xpos_hi(), &ClusterSprite(k).xpos_lo(),
            mirror.current_layer1_xpos() + r0);
    SetHiLo(&ClusterSprite(k).ypos_hi(), &ClusterSprite(k).ypos_lo(),
            mirror.current_layer1_ypos() + r1);
  }
  uint8 r0;
  r0 = counters.local_frames() + 4 * k;
  if (!(game_flags.sprites_locked() | r0 & 7)) {
    uint8 v3;
    v3 = (uint8)(r0 & 0x20) >> 5;
    SetHiLo(&ClusterSprite(k).ypos_hi(), &ClusterSprite(k).ypos_lo(),
            PAIR16(ClusterSprite(k).ypos_hi(), ClusterSprite(k).ypos_lo()) +
                PAIR16(kClusterSpr07_ReappearingBoo_DATA_02F839[v3],
                       kClusterSpr07_ReappearingBoo_DATA_02F837[v3]));
  }
  if (misc.scratch7e185e() >= 0x20) {
    uint8 v5;
    if (misc.scratch7e185e() >= 0x40) {
      if (misc.scratch7e185e() < 0xE0) {
        ClusterSpr04_BooRing_02FBB0(k);
        v6 = 8;
        goto LABEL_19;
      }
      v5 = ((misc.scratch7e185e() - ((misc.scratch7e185e() < 0xE0) - 32)) ^
            0x1F) +
           1;
    } else {
      v5 = misc.scratch7e185e() - ((misc.scratch7e185e() < 0x40) + 31);
    }
    v6 = v5 >> 2;
  LABEL_19:
    sprites.big_boo_boss_palette_index() = v6;
    if (!k)
      FadingBooPaletteAnimation();
    ClusterSpr03_BooCeiling_DrawClusterSpriteBoo(k, 0xF);
  }
}

void ClusterSpr06_SumoBroFlame(uint8 k) { // 02f91c
  uint8 v1;
  v1 = ClusterSprite(k).table0f4a();
  if (v1) {
    if (!game_flags.sprites_locked())
      --ClusterSprite(k).table0f4a();
    misc.scratch7e185e() = 2 * kClusterSpr06_SumoBroFlame_DATA_02F90C[v1 >> 3];
    ClusterSpr06_SumoBroFlame_CheckPlayerContact(k);
    ClusterSpr06_SumoBroFlame_02F940(k);
  } else {
    ClusterSprite(k).spriteid() = 0;
  }
}

void ClusterSpr06_SumoBroFlame_02F940(uint8 k) { // 02f940
  Sprite(0).oamindex() = kClusterSpriteOAMIndexes[(uint8)(2 * k)];
  SetSprXPos(0, PAIR16(ClusterSprite(k).xpos_hi(), ClusterSprite(k).xpos_lo()));
  SetSprYPos(0, PAIR16(ClusterSprite(k).ypos_hi(), ClusterSprite(k).ypos_lo()));
  GetDrawInfoRes drt;

  if ((drt = GetDrawInfo_Bank23_ReturnsTwice(0)).idx == 0xff)
    return;
  int8 v2;
  v2 = 1;
  do {
    OamEnt *oam;
    oam = get_OamEnt(oam_state.buf(), drt.idx);
    oam[64].xpos = drt.x;
    uint8 v4;
    v4 = misc.scratch7e185e() | v2;
    int8 v5;
    v5 = kClusterSpr06_SumoBroFlame_DATA_02F8FC[v4];
    if (v5 >= 0) {
      oam[64].ypos = drt.y + v5;
      oam[64].charnum = kClusterSpr06_SumoBroFlame_Tiles[v4];
      oam[64].flags =
          sprites.tile_priority() | (16 * (counters.local_frames() & 4)) | 5;
    }
    drt.idx += 4;
  } while ((int8)--v2 >= 0);
  FinishOAMWrite(0, 2, 1);
}

void ClusterSpr06_SumoBroFlame_02F9A6(uint8 k) { // 02f9a6
  ClusterSprite(k).spriteid() = 0;
}

void ClusterSpr06_SumoBroFlame_CheckPlayerContact(uint8 k) { // 02f9ae
  CollInfo ci;
  if (((counters.global_frames() ^ k) & 3) == 0 &&
      ClusterSprite(k).table0f4a() >= 0x10) {
    SetHiLo(&ci.r10, &ci.r4,
            PAIR16(ClusterSprite(k).xpos_hi(), ClusterSprite(k).xpos_lo()) + 2);
    ci.r6 = 12;
    SetHiLo(&ci.r11, &ci.r5,
            PAIR16(ClusterSprite(k).ypos_hi(), ClusterSprite(k).ypos_lo()) +
                kClusterSpr06_SumoBroFlame_DATA_02F9AA[misc.scratch7e185e()]);
    ci.r7 = 20;
    Hitbox::GetMarioClipping(&ci);
    if (Hitbox::CheckContactLegacy(&ci)) {
      if (timers.star_power())
        ClusterSpr06_SumoBroFlame_02F9A6(k);
      else
        ClusterSpr06_SumoBroFlame_02F9F5();
    }
  }
}

void ClusterSpr06_SumoBroFlame_02F9F5() { // 02f9f5
  if (player.riding_yoshi_flag())
    CheckMarioToExtendedSpriteColl_LoseYoshi();
  else
    DamagePlayer_Hurt();
}

void ClusterSpr05_CandleFlame(uint8 k) { // 02fa16
  if (!game_flags.sprites_locked() &&
      (kClusterSpr05_CandleFlame_DATA_02FA02[GetRand() & 7] &
       counters.global_frames()) == 0)
    ++ClusterSprite(k).table0f4a();
  uint8 v1;
  v1 = kClusterSpr05_CandleFlame_OAMIndex[k];
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v1);
  oam[64].xpos = ClusterSprite(k).xpos_lo() - mirror.current_layer2_xpos();
  oam[64].ypos = ClusterSprite(k).ypos_lo() - mirror.current_layer2_ypos();
  uint8 v3;
  v3 = ClusterSprite(k).table0f4a() & 3;
  oam[64].charnum = kClusterSpr05_CandleFlame_Tiles[v3];
  oam[64].flags = kClusterSpr05_CandleFlame_Prop[v3];
  sprites.oamtile_size_buffer()[(v1 >> 2) + 64] = 2;
  if (oam[64].xpos >= 0xF0) {
    get_OamEnt(oam_state.buf(), 0)[123] = oam[64];
    sprites.oamtile_size_buffer()[123] = 3;
  }
}

void ClusterSpr04_BooRing(uint8 k) { // 02fa98
  uint8 v1;
  v1 = ClusterSprite(k).table0f86();
  if (*(&boo_ring.boo_ring1_offscreen_flag() + v1)) {
    ClusterSprite(k).spriteid() = 0;
  } else {
    if (!game_flags.sprites_locked()) {
      int8 v2;
      v2 = ClusterSprite(k).table0f4a();
      if (v2) {
        SetHiLo((&boo_ring.boo_ring1_angle_hi() + v1),
                (&boo_ring.boo_ring1_angle_lo() + v1),
                PAIR16(*(&boo_ring.boo_ring1_angle_hi() + v1),
                       *(&boo_ring.boo_ring1_angle_lo() + v1)) +
                        (int8)v2 &
                    0x1ff);
        uint16 r0w = PAIR16(*(&boo_ring.boo_ring1_center_xpos_hi() + v1),
                            *(&boo_ring.boo_ring1_center_xpos_lo() + v1));
        if ((uint16)(r0w - mirror.current_layer1_xpos() + 128) >= 0x200) {
          *(&boo_ring.boo_ring1_offscreen_flag() + v1) = 1;
          sprites.load_status()[*(
              &boo_ring.boo_ring_unused_ring1_level_list_index() + v1)] = 0;
          --boo_ring.boo_ring_index();
        }
      }
    }
    uint16 r0w =
        PAIR16(*(&boo_ring.boo_ring1_angle_hi() + v1),
               *(&boo_ring.boo_ring1_angle_lo() + v1)) +
            kClusterSpr04_BooRing_DATA_02FA84[ClusterSprite(k).table0f72()] &
        0x1ff;
    uint16 r2w = (r0w + 128) & 0x1FF;
    uint16 r4w = kCircleCoordinates[(uint8)r0w];
    uint16 r6;
    r6 = kCircleCoordinates[(uint8)(r0w + 0x80)];
    uint8 v6;
    v6 = 80;
    if (r4w < 256) {
      uint16 mult = Mult8x8(r4w, v6);
      uint8 t;
      t = mult;
      v6 = (mult >> 8) + (t >> 7);
    }
    r4w = ((r0w >> 8) & 1) ? -v6 : v6;
    uint8 v8;
    v8 = 80;
    if (r6 < 256) {
      uint16 mult = Mult8x8(r6, v8);
      uint8 t;
      t = mult;
      v8 = (mult >> 8) + (t >> 7);
    }
    uint8 yy = ((r2w >> 8) & 1) ? -v8 : v8;
    uint8 v11;
    v11 = ClusterSprite(k).table0f86();
    SetHiLo(&ClusterSprite(k).xpos_hi(), &ClusterSprite(k).xpos_lo(),
            PAIR16(*(&boo_ring.boo_ring1_center_xpos_hi() + v11),
                   *(&boo_ring.boo_ring1_center_xpos_lo() + v11)) +
                (int8)r4w);
    SetHiLo(&ClusterSprite(k).ypos_hi(), &ClusterSprite(k).ypos_lo(),
            PAIR16(*(&boo_ring.boo_ring1_center_ypos_hi() + v11),
                   *(&boo_ring.boo_ring1_center_ypos_lo() + v11)) +
                (int8)yy);
    ClusterSpr03_BooCeiling_02FC8D(k);
    ClusterSpr04_BooRing_02FBB0(k);
  }
}

void ClusterSpr04_BooRing_02FBB0(uint8 k) { // 02fbb0
  if (((counters.global_frames() ^ k) & 3) == 0)
    CheckPlayerToEnemyClusterSpriteCollision(k);
}

void ClusterSpr03_BooCeiling(uint8 k) { // 02fbc7
  if (!k) {
    if (!(game_flags.sprites_locked() | counters.global_frames() & 7)) {
      uint8 v1;
      v1 = GetRand() & 0x1F;
      if (v1 >= 0x14)
        v1 -= (v1 < 0x14) + 20;
      uint8 v2;
      v2 = v1;
      if (!ClusterSprite(v1).table0f86()) {
        ++ClusterSprite(v1).table0f86();
        ClusterSprite(v1).table0f9a() = 32;
        uint16 xpos;
        xpos = (uint8)(ClusterSprite(v2).xpos_lo() -
                       mirror.current_layer1_xpos()) +
               mirror.current_layer1_xpos();
        SetHiLo(&ClusterSprite(v2).xpos_hi(), &ClusterSprite(v2).xpos_lo(),
                xpos);
        SetSprXPos(0, xpos);
        uint16 ypos;
        ypos = (uint8)(ClusterSprite(v2).ypos_lo() -
                       mirror.current_layer1_ypos()) +
               mirror.current_layer1_ypos();
        SetHiLo(&ClusterSprite(v2).ypos_hi(), &ClusterSprite(v2).ypos_lo(),
                ypos);
        SetSprYPos(0, ypos);
        ClusterSprite(v2).table0f72() = ypos & ~3;
        PointU8 pt;
        pt = AimTowardsPlayer_Bank23(0, 0x10);
        ClusterSprite(v2).table1e52() = pt.y + 9;
        ClusterSprite(v2).table1e66() = pt.x;
      }
    }
    k = sprites.current_slotid();
  }
  if (!game_flags.sprites_locked() && ClusterSprite(k).table0f9a())
    --ClusterSprite(k).table0f9a();
  if (ClusterSprite(k).table0f86()) {
    if (!game_flags.sprites_locked()) {
      if (!ClusterSprite(k).table0f9a()) {
        UpdateClusterSpritePosition_X(k);
        UpdateClusterSpritePosition_Y(k);
        if (((counters.global_frames() ^ k) & 3) == 0) {
          CheckPlayerToEnemyClusterSpriteCollision(k);
          if (!sign8(ClusterSprite(k).table1e52() + 31))
            --ClusterSprite(k).table1e52();
        }
      }
      if ((ClusterSprite(k).ypos_lo() & 0xFC) == ClusterSprite(k).table0f72() &&
          (ClusterSprite(k).table1e52() & 0x80) != 0) {
        ClusterSprite(k).table0f86() = 0;
        ClusterSprite(k).table1e66() = 0;
      }
    }
    ClusterSpr03_BooCeiling_02FC8D(k);
  } else {
    ClusterSpr03_BooCeiling_02FCE2(k);
  }
}

void ClusterSpr03_BooCeiling_02FC8D(uint8 k) { // 02fc8d
  uint16 r0w = PAIR16(ClusterSprite(k).xpos_hi(), ClusterSprite(k).xpos_lo());
  if ((uint16)(r0w - mirror.current_layer1_xpos() + 64) < 0x180) {
    ClusterSpr03_BooCeiling_DrawClusterSpriteBoo(k, 2);
    uint16 ypos;
    ypos = PAIR16(ClusterSprite(k).ypos_hi(), ClusterSprite(k).ypos_lo());
    uint16 xpos;
    xpos = PAIR16(ClusterSprite(k).xpos_hi(), ClusterSprite(k).xpos_lo());
    if ((uint16)(ypos + 16 - mirror.current_layer1_ypos()) >> 8) {
      get_OamEnt(oam_state.buf(), kClusterSpriteOAMIndexes[k])[64].ypos = 0xf0;
    } else if ((uint16)(xpos - mirror.current_layer1_xpos()) >> 8) {
      sprites.oamtile_size_buffer()[(kClusterSpriteOAMIndexes[k] >> 2) + 64] =
          3;
    }
  }
}

void ClusterSpr03_BooCeiling_02FCE2(uint8 k) { // 02fce2
  if (!game_flags.sprites_locked() && ClusterSprite(k).spriteid() != 8) {
    if (!ClusterSprite(k).table0f9a() && (counters.global_frames() & 1) == 0) {
      uint8 v1;
      v1 = ClusterSprite(k).table0f4a() & 1;
      uint8 v2;
      v2 = kClusterSpr03_BooCeiling_DATA_02FBBB[v1] +
           ClusterSprite(k).table1e66();
      ClusterSprite(k).table1e66() = v2;
      if (v2 == kClusterSpr03_BooCeiling_DATA_02FBBD[v1]) {
        ++ClusterSprite(k).table0f4a();
        ClusterSprite(k).table0f9a() = misc.random_byte1() | 0x3F;
      }
    }
    UpdateClusterSpritePosition_X(k);
    if (((counters.global_frames() ^ k) & 3) == 0) {
      int8 v3;
      v3 = (((counters.global_frames() + 8 * k) & 0x40) != 0) ? -1 : 1;
      AddHiLo(&ClusterSprite(k).ypos_hi(), &ClusterSprite(k).ypos_lo(), v3);
    }
  }
  ClusterSpr03_BooCeiling_DrawClusterSpriteBoo(k, 0xE);
}

void ClusterSpr03_BooCeiling_DrawClusterSpriteBoo(uint8 k, uint8 a) { // 02fd48
  uint8 r2;
  r2 = a;
  uint8 v2;
  v2 = kClusterSpriteOAMIndexes[k];
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v2);
  oam[64].xpos = ClusterSprite(k).xpos_lo() - mirror.current_layer1_xpos();
  oam[64].ypos = ClusterSprite(k).ypos_lo() - mirror.current_layer1_ypos();
  uint8 r0;
  r0 = (counters.local_frames() & 8) != 0;
  oam[64].charnum = kClusterSpr03_BooCeiling_BooCeilingTiles[r0 + 2 * (k & 3)];
  int8 v4;
  v4 = (!__CFSHL__(ClusterSprite(k).table1e66(), 1)) ? 0x40 : 0;
  oam[64].flags = r2 | v4 | 0x31;
  sprites.oamtile_size_buffer()[(v2 >> 2) + 64] = 2;
  if (ClusterSprite(k).spriteid() == 8) {
    uint8 v5;
    v5 = kClusterSpriteOAMIndexes[k];
    r0 = (counters.local_frames() & 4) != 0;
    OamEnt *v6 = get_OamEnt(oam_state.buf(), v5);
    v6[64].charnum = kClusterSpr03_BooCeiling_BatCeilingTiles[(uint8)(
        r0 | (2 * ClusterSprite(k).table0f86()))];
    v6[64].flags = 55;
  }
}

void ClusterSpr01_1up(uint8 k) { // 02fdbc
  UpdateClusterSpritePosition_Y(k);
  if (sign8(ClusterSprite(k).table1e52() - 64))
    ClusterSprite(k).table1e52() += 3;
  if (ClusterSprite(k).ypos_hi() && ClusterSprite(k).ypos_lo() >= 0x80) {
    ClusterSprite(k).ypos_lo() &= 0xF0;
    ClusterSprite(k).table1e52() = 0;
  }
  if ((counters.global_frames() ^ k) & 1) {
    if (!ClusterSprite(k).table1e52()) {
      ClusterSprite(k).xpos_lo() += ClusterSprite(k).table1e66();
      if (((ClusterSprite(k).table1e66() ^ ClusterSprite(k).xpos_lo()) &
           0x80) != 0 &&
          (uint8)(ClusterSprite(k).xpos_lo() + 32) < 0x30) {
        ClusterSprite(k).table1e66() = -ClusterSprite(k).table1e66();
      }
    }
    if ((uint8)(player.xpos() - ClusterSprite(k).xpos_lo() + 12) < 0x1E) {
      uint8 v1;
      v1 = 32;
      if (!player.ducking_flag() && player.current_power_up())
        v1 = 48;
      if ((uint8)(player.ypos() - ClusterSprite(k).ypos_lo() + 32) < v1) {
        ClusterSprite(k).spriteid() = 0;
        ClusterSpr01_1up_SpawnScoreSprite(k);
        if (!--counters.remaining_bonus_game1ups())
          timers.bonus_game_end() = 88;
      }
    }
  }
  uint8 v2;
  v2 = kClusterSpr01_1up_OAMIndex[k];
  OamEnt *oam;
  oam = get_OamEnt(oam_state.buf(), v2);
  oam->xpos = ClusterSprite(k).xpos_lo() - mirror.current_layer1_xpos();
  oam->ypos = ClusterSprite(k).ypos_lo() - mirror.current_layer1_ypos();
  oam->charnum = 36;
  oam->flags = 58;
  sprites.oamtile_size_buffer()[v2 >> 2] = 2;
}

void CheckPlayerToEnemyClusterSpriteCollision(uint8 k) { // 02fe71
  uint16 r2w = 20;
  uint16 r0w = PAIR16(ClusterSprite(k).xpos_hi(), ClusterSprite(k).xpos_lo());
  if ((uint16)(player.xpos() - r0w + 10) < r2w) {
    r2w = PAIR16(ClusterSprite(k).ypos_hi(), ClusterSprite(k).ypos_lo()) + 3;
    uint16 r4w = player.current_power_up() ? 32 : 20;
    if ((uint16)(player.ypos() - r2w + 28) < r4w)
      ClusterSpr06_SumoBroFlame_02F9F5();
  }
}

void ClusterSpr01_1up_SpawnScoreSprite(uint8 k) { // 02ff6c
  uint8 v1;
  v1 = CheckAvailableScoreSpriteSlot();
  ScoreSprite(v1).spriteid() = 13;
  SetHiLo(&ScoreSprite(v1).ypos_hi(), &ScoreSprite(v1).ypos_lo(),
          PAIR16(ClusterSprite(k).ypos_hi(), ClusterSprite(k).ypos_lo()) - 8);
  SetHiLo(&ScoreSprite(v1).xpos_hi(), &ScoreSprite(v1).xpos_lo(),
          PAIR16(ClusterSprite(k).xpos_hi(), ClusterSprite(k).xpos_lo()));
  ScoreSprite(v1).yspeed() = 48;
}

void UpdateClusterSpritePosition_X(uint8 k) { // 02ff98
  UpdateClusterSpritePosition_Y(k + 20);
}

void UpdateClusterSpritePosition_Y(uint8 k) { // 02ffa3
  uint16 t;
  t = (uint8)(16 * ClusterSprite(k).table1e52()) + ClusterSprite(k).table1e7a();
  ClusterSprite(k).table1e7a() = t;
  AddHiLo(&ClusterSprite(k).ypos_hi(), &ClusterSprite(k).ypos_lo(),
          (t >> 8) + ((int8)ClusterSprite(k).table1e52() >> 4));
}
