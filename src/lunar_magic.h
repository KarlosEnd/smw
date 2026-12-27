#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for Lunar Magic state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct LunarMagic_t {
    uint8& var13CD() { return lm_var13CD; }
    uint16& word_7E145E() { return lm_word_7E145E; }
    LongPtr& ptr0() { return lm_ptr0; }
    uint8& var3() { return lm_var3; }
    uint8& var4() { return lm_var4; }
    LongPtr& level_info() { return lm_level_info; }
    uint8& var9() { return lm_var9; }
    uint8& varA() { return lm_varA; }
    uint8& varB() { return lm_varB; }
    uint16& varC() { return lm_varC; }
    uint16& varE() { return lm_varE; }
    LongPtr& ptr10() { return lm_ptr10; }
    LongPtr& ptr16() { return lm_ptr16; }
    uint8& var19() { return lm_var19; }
    uint8& var1a() { return lm_var1a; }
    uint8& var1b() { return lm_var1b; }
    uint8& var1c() { return lm_var1c; }
    uint8& exanim_setting() { return lm_exanim_setting; }
    uint16& custom_triggers() { return lm_custom_triggers; }
    uint16* ptrs_to_sprites_per_screen() { return lm_ptrs_to_sprites_per_screen; }
    uint16* screen_sprite_data() { return lm_screen_sprite_data; }
    uint16& level_height() { return lm_level_height; }
    uint16& level_height_minus_16() { return lm_level_height_minus_16; }
    uint16& var8325() { return lm_var8325; }
    uint16& var8323() { return lm_var8323; }
    uint16& var8321() { return lm_var8321; }
    uint16& var831f() { return lm_var831f; }
    uint8* exanim_manual_triggers() { return lm_exanim_manual_triggers; }
    uint16* exanim_frame_ctr() { return lm_exanim_frame_ctr; }
    uint32& one_shot_triggers() { return lm_one_shot_triggers; }
    uint16& vram_dma_dst0() { return lm_vram_dma_dst0; }
    uint16& vram_dma_dst1() { return lm_vram_dma_dst1; }
    uint16& vram_dma_dst2() { return lm_vram_dma_dst2; }
    uint16& vram_dma_dst3() { return lm_vram_dma_dst3; }
    uint16& vram_dma_dst4() { return lm_vram_dma_dst4; }
    uint16& vram_dma_dst5() { return lm_vram_dma_dst5; }
    uint8& vram_dma_size0() { return lm_vram_dma_size0; }
    uint8& vram_dma_size1() { return lm_vram_dma_size1; }
    uint8& vram_dma_size2() { return lm_vram_dma_size2; }
    uint8& vram_dma_size3() { return lm_vram_dma_size3; }
    uint8& vram_dma_size4() { return lm_vram_dma_size4; }
    uint8& vram_dma_size5() { return lm_vram_dma_size5; }
    uint16& vram_dma_src0() { return lm_vram_dma_src0; }
    uint16& vram_dma_src1() { return lm_vram_dma_src1; }
    uint16& vram_dma_src2() { return lm_vram_dma_src2; }
    uint16& vram_dma_src3() { return lm_vram_dma_src3; }
    uint16& vram_dma_src4() { return lm_vram_dma_src4; }
    uint16& vram_dma_src5() { return lm_vram_dma_src5; }
    uint16& vram_dma_dst6() { return lm_vram_dma_dst6; }
    uint16& vram_dma_dst7() { return lm_vram_dma_dst7; }
    uint16& vram_dma_dst8() { return lm_vram_dma_dst8; }
    uint16& vram_dma_dst9() { return lm_vram_dma_dst9; }
    uint16& vram_dma_dst10() { return lm_vram_dma_dst10; }
    uint16& vram_dma_dst11() { return lm_vram_dma_dst11; }
    uint8& vram_dma_size6() { return lm_vram_dma_size6; }
    uint8& vram_dma_size7() { return lm_vram_dma_size7; }
    uint8& vram_dma_size8() { return lm_vram_dma_size8; }
    uint8& vram_dma_size9() { return lm_vram_dma_size9; }
    uint8& vram_dma_size10() { return lm_vram_dma_size10; }
    uint8& vram_dma_size11() { return lm_vram_dma_size11; }
    uint16& vram_dma_src6() { return lm_vram_dma_src6; }
    uint16& vram_dma_src7() { return lm_vram_dma_src7; }
    uint16& vram_dma_src8() { return lm_vram_dma_src8; }
    uint16& vram_dma_src9() { return lm_vram_dma_src9; }
    uint16& vram_dma_src10() { return lm_vram_dma_src10; }
    uint16& vram_dma_src11() { return lm_vram_dma_src11; }
    uint16& vram_dma_dst12() { return lm_vram_dma_dst12; }
    uint16& vram_dma_dst13() { return lm_vram_dma_dst13; }
    uint16& vram_dma_dst14() { return lm_vram_dma_dst14; }
    uint16& vram_dma_dst15() { return lm_vram_dma_dst15; }
    uint8& vram_dma_size12() { return lm_vram_dma_size12; }
    uint8& vram_dma_size13() { return lm_vram_dma_size13; }
    uint8& vram_dma_size14() { return lm_vram_dma_size14; }
    uint8& vram_dma_size15() { return lm_vram_dma_size15; }
    uint16& vram_dma_src12() { return lm_vram_dma_src12; }
    uint16& vram_dma_src13() { return lm_vram_dma_src13; }
    uint16& vram_dma_src14() { return lm_vram_dma_src14; }
    uint16& vram_dma_src15() { return lm_vram_dma_src15; }
    uint16& vram_dma_dst16() { return lm_vram_dma_dst16; }
    uint16& vram_dma_dst17() { return lm_vram_dma_dst17; }
    uint16& vram_dma_dst18() { return lm_vram_dma_dst18; }
    uint16& vram_dma_dst19() { return lm_vram_dma_dst19; }
    uint8& vram_dma_size16() { return lm_vram_dma_size16; }
    uint8& vram_dma_size17() { return lm_vram_dma_size17; }
    uint8& vram_dma_size18() { return lm_vram_dma_size18; }
    uint8& vram_dma_size19() { return lm_vram_dma_size19; }
    uint16& vram_dma_src16() { return lm_vram_dma_src16; }
    uint16& vram_dma_src17() { return lm_vram_dma_src17; }
    uint16& vram_dma_src18() { return lm_vram_dma_src18; }
    uint16& vram_dma_src19() { return lm_vram_dma_src19; }
    uint16& vram_upload_enable_0() { return lm_vram_upload_enable_0; }
    uint16& vram_upload_enable_6() { return lm_vram_upload_enable_6; }
    uint16& vram_upload_enable_12() { return lm_vram_upload_enable_12; }
    uint16& vram_upload_enable_16() { return lm_vram_upload_enable_16; }
    uint16* L1_colbuf() { return lm_L1_colbuf; }
    uint16* L2_colbuf() { return lm_L2_colbuf; }
    uint16* tilebuf3() { return lm_tilebuf3; }
    uint16* arr1830b() { return lm_arr1830b; }
    uint8* arr1831b() { return lm_arr1831b; }
    uint16* arr1831f() { return lm_arr1831f; }
    uint16* arr_7FBC00() { return lm_arr_7FBC00; }
    uint16* arr_7FC300() { return lm_arr_7FC300; }
    uint16& var18327() { return lm_var18327; }
    uint8& var_0045() { return lm_var_0045; }
    uint16& var_0046() { return lm_var_0046; }
    uint16& var_0048() { return lm_var_0048; }
    uint16& var_004A() { return lm_var_004A; }
    uint16& var_004C() { return lm_var_004C; }
    uint16& var_004E() { return lm_var_004E; }
    uint16& var_0050() { return lm_var_0050; }
    uint16& var_0052() { return lm_var_0052; }
    uint8& var_0054() { return lm_var_0054; }
    uint8* state_array() { return lm_state_array; }
    uint16& title_screen_var() { return lm_title_screen_var; }
    uint8& timer_var() { return lm_timer_var; }
};

extern LunarMagic_t lm;
