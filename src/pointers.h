#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for game RAM pointer variables.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct GamePointers_t {
    uint16& player_palette() { return pointer_player_palette; }
    uint16* map16_tiles() { return pointer_map16_tiles; }
    uint8& current_overworld_process() { return pointer_current_overworld_process; }
    uint8& overworld_event_process() { return pointer_overworld_event_process; }
    uint8& display_overworld_prompt() { return pointer_display_overworld_prompt; }
};

extern GamePointers_t pointers;
