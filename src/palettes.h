#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for palette mirror/upload state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct Palettes_t {
    uint8& palette_upload_table_index() { return palettes_palette_upload_table_index; }
    uint8& dynamic_palette_upload_index() { return palettes_dynamic_palette_upload_index; }
    uint8& dynamic_palette_bytes_to_upload() { return palettes_dynamic_palette_bytes_to_upload; }
    uint8& dynamic_palette_cgramaddress() { return palettes_dynamic_palette_cgramaddress; }
    uint8* dynamic_palette_colors() { return palettes_dynamic_palette_colors; }
    uint16& background_color() { return palettes_background_color; }
    uint16* palette_mirror() { return palettes_palette_mirror; }
    uint16& copy_of_background_color() { return palettes_copy_of_background_color; }
    uint16* copy_of_palette_mirror() { return palettes_copy_of_palette_mirror; }
    uint8& level_end_color_fade_direction() { return palettes_level_end_color_fade_direction; }
    uint8& lightning_flash_color_index() { return palettes_lightning_flash_color_index; }
};

extern Palettes_t palettes;
