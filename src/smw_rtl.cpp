#include "smw_rtl.h"
#include "variables.h"
#include "misc_state.h"
#include <time.h>
#include "common_cpu_infra.h"
#include "snes/snes.h"
#include "funcs.h"
#include "sprite.h"
#include "player.h"
#include "level.h"
#include "overworld.h"
#include "camera.h"
#include "yoshi.h"
#include "graphics.h"
#include "palettes.h"
#include "io.h"
#include "bowser_battle.h"
#include "mirror.h"
#include "scroll_sprites.h"
#include "timers.h"
#include "game_flags.h"
#include "counters.h"
#include "misc_state.h"
#include "sprite_state.h"
#include "lunar_magic.h"
#include "players.h"
#include "spotlight.h"
#include "boo_ring.h"
#include "bowser_clown_car.h"
#include "switch_block.h"
#include "pointers.h"
#include "event_system.h"
#include "render_manager.h"
#include "stripe_uploader.h"
#include "oam_buffer.h"
#include "extra_state.h"

Player_t player;
LevelLoader_t level;
Overworld_t overworld;
Camera_t camera;
Yoshi_t yoshi;
Graphics_t graphics;
Palettes_t palettes;
Io_t io;
BowserBattle_t bowserbattle;
Mirror_t mirror;
ScrollSprites_t scroll_sprites;
Timers_t timers;
GameFlags_t game_flags;
Counters_t counters;
MiscState_t misc;
SpriteState_t sprites;
LunarMagic_t lm;
PlayersArray_t players;
SpotlightState_t sprc6;
BooRingState_t boo_ring;
BowserClownCarState_t bowser_clown_car;
SwitchBlockEvent_t switch_block;
GamePointers_t pointers;
StripeUploader_t stripe_uploader;
OamBuffer_t oam_state;
ExtraState_t extra_state;


const uint8 *ptr_layer1_data;
const uint8 *ptr_layer2_data;
uint8 ptr_layer2_is_bg;

uint8 *ptr_lo_map16_data;
uint8 *ptr_lo_map16_data_bak;

bool g_lunar_magic;


void AddSprXPos(int32 k, uint16 x) {
  Sprite(k).add_xpos(x);
}

void AddSprYPos(int32 k, uint16 y) {
  Sprite(k).add_ypos(y);
}

void AddSprXYPos(int32 k, uint16 x, uint16 y) {
  Sprite(k).add_xypos(x, y);
}

uint16 GetSprXPos(int32 k) {
  return Sprite(k).xpos();
}

uint16 GetSprYPos(int32 k) {
  return Sprite(k).ypos();
}

void SetSprXPos(int32 k, uint16 x) {
  Sprite(k).set_xpos(x);
}

void SetSprYPos(int32 k, uint16 y) {
  Sprite(k).set_ypos(y);
}

void SetSprXYPos(int32 k, uint16 x, uint16 y) {
  Sprite(k).set_xypos(x, y);
}

void SmwSavePlaythroughSnapshot() {
  char buf[128];
  snprintf(buf, sizeof(buf), "playthrough/%d_%d_%d.sav", overworld.level_number_lo(), misc.exit_level_action(), (int)time(NULL));
  RtlSaveSnapshot(buf, false);
}

void UploadOAMBuffer() {  // 008449
  RenderManager::UploadOAM();
}


void SmwDrawPpuFrame(void) {
  if (!g_ppu || !g_dma || !g_snes)
    return;
  SimpleHdma hdma_chans[3];

  Dma *dma = g_dma;

  dma_startDma(dma, mirror.hdmaenable(), true);

  SimpleHdma_Init(&hdma_chans[0], &dma->channel[5]);
  SimpleHdma_Init(&hdma_chans[1], &dma->channel[6]);
  SimpleHdma_Init(&hdma_chans[2], &dma->channel[7]);

  int trigger = g_snes->vIrqEnabled ? g_snes->vTimer + 1 : -1;

  for (int i = 0; i <= 224; i++) {
    ppu_runLine(g_ppu, i);
    SimpleHdma_DoLine(&hdma_chans[0]);
    SimpleHdma_DoLine(&hdma_chans[1]);
    SimpleHdma_DoLine(&hdma_chans[2]);
    //    dma_doHdma(snes->dma);
    if (i == trigger) {
      SmwVectorIRQ();
      trigger = g_snes->vIrqEnabled ? g_snes->vTimer + 1 : -1;
    }
  }
}

void SmwRunOneFrameOfGame(void) {
  if (*(uint16 *)extra_state.reset_sprites_y_function_in_ram_ref() == 0)
    SmwVectorReset();
  SmwRunOneFrameOfGame_Internal();
  SmwVectorNMI();
  EventSystem::EmitFrameUpdate();
}


void LoadStripeImage_UploadToVRAM(const uint8 *pp) {  // 00871e
  while (1) {
    if ((*pp & 0x80) != 0)
      break;
    uint16 vram_addr = pp[0] << 8 | pp[1];
    if (g_lunar_magic)
      vram_addr = LmHook_LoadStripeImage(vram_addr);

    uint8 vmain = __CFSHL__(pp[2], 1);
    uint8 fixed_addr = (uint8)(pp[2] & 0x40) >> 3;
    uint16 num = (swap16(WORD(pp[2])) & 0x3FFF) + 1;
    pp += 4;

    if (fixed_addr) {
      if (vram_addr != 0xffff) {
        uint16 *dst = g_ppu->vram + vram_addr;
        uint16 src_data = WORD(*pp);
        int ctr = (num + 1) >> 1;
        if (vmain) {
          for (int i = 0; i < ctr; i++)
            dst[i * 32] = src_data;
        } else {
          // uhm...?
          uint8 *dst_b = (uint8 *)dst;
          for (int i = 0; i < num; i++)
            dst_b[i + ((i & 1) << 1)] = src_data;
          for (int i = 0; i < num; i += 2)
            dst_b[i + 1] = src_data >> 8;
        }
      }
      pp += 2;
    } else {
      if (vram_addr != 0xffff) {
        uint16 *dst = g_ppu->vram + vram_addr;
        uint16 *src; src = (uint16 *)pp;
        if (vmain) {
          for (int i = 0; i < (num >> 1); i++)
            dst[i * 32] = src[i];
        } else {
          for (int i = 0; i < (num >> 1); i++)
            dst[i] = src[i];
        }
      }
      pp += num;
    }
  }
}

