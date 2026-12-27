#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for switch block event state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct SwitchBlockEvent_t {
    uint8& block_event_oam_index() { return switch_block_event_oam_index; }
    uint8& block_event_blocks_thrown_ctr() { return switch_block_event_blocks_thrown_ctr; }
    uint8& block_event_wait_counter() { return switch_block_event_wait_counter; }
    uint8& block_event_ejection_counter() { return switch_block_event_ejection_counter; }
};

extern SwitchBlockEvent_t switch_block;
