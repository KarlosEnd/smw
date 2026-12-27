#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for Boo ring cluster sprite (04) state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct BooRingState_t {
    uint8& boo_ring1_angle_lo() { return cluster_spr04_boo_ring1_angle_lo; }
    uint8& boo_ring2_angle_lo() { return cluster_spr04_boo_ring2_angle_lo; }
    uint8& boo_ring1_angle_hi() { return cluster_spr04_boo_ring1_angle_hi; }
    uint8& boo_ring1_center_xpos_lo() { return cluster_spr04_boo_ring1_center_xpos_lo; }
    uint8& boo_ring2_center_xpos_lo() { return cluster_spr04_boo_ring2_center_xpos_lo; }
    uint8& boo_ring1_center_xpos_hi() { return cluster_spr04_boo_ring1_center_xpos_hi; }
    uint8& boo_ring2_center_xpos_hi() { return cluster_spr04_boo_ring2_center_xpos_hi; }
    uint8& boo_ring1_center_ypos_lo() { return cluster_spr04_boo_ring1_center_ypos_lo; }
    uint8& boo_ring2_center_ypos_lo() { return cluster_spr04_boo_ring2_center_ypos_lo; }
    uint8& boo_ring1_center_ypos_hi() { return cluster_spr04_boo_ring1_center_ypos_hi; }
    uint8& boo_ring2_center_ypos_hi() { return cluster_spr04_boo_ring2_center_ypos_hi; }
    uint8& boo_ring1_offscreen_flag() { return cluster_spr04_boo_ring1_offscreen_flag; }
    uint8& boo_ring2_offscreen_flag() { return cluster_spr04_boo_ring2_offscreen_flag; }
    uint8& boo_ring_unused_ring1_level_list_index() { return cluster_spr04_boo_ring_unused_ring1_level_list_index; }
    uint8& boo_ring_index() { return cluster_spr04_boo_ring_index; }
};

extern BooRingState_t boo_ring;
