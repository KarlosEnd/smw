#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for graphics/VRAM streaming state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct Graphics_t {
    uint8& stripe_image_to_upload() { return graphics_stripe_image_to_upload; }
    uint16& tile_anim_source_address1() { return graphics_tile_anim_source_address1; }
    uint16& tile_anim_source_address2() { return graphics_tile_anim_source_address2; }
    uint16& tile_anim_source_address3() { return graphics_tile_anim_source_address3; }
    uint16& tile_anim_vramaddress1() { return graphics_tile_anim_vramaddress1; }
    uint16& tile_anim_vramaddress2() { return graphics_tile_anim_vramaddress2; }
    uint16& tile_anim_vramaddress3() { return graphics_tile_anim_vramaddress3; }
    uint8* dynamic_sprite_pointers_top_lo() { return graphics_dynamic_sprite_pointers_top_lo; }
    uint8* dynamic_sprite_pointers_bottom_lo() { return graphics_dynamic_sprite_pointers_bottom_lo; }
    uint16& dynamic_sprite_tile7() { return graphics_dynamic_sprite_tile7; }
    uint8& level_sprite_graphics_setting() { return graphics_level_sprite_graphics_setting; }
    uint8* mode7_tile_buffer() { return graphics_mode7_tile_buffer; }
    uint8* _3_bppto4_bppbuffer() { return graphics_3_bppto4_bppbuffer; }
    uint8* decompressedgfx32() { return graphics_decompressedgfx32; }
    uint8* decompressedgfx33() { return graphics_decompressedgfx33; }
    uint8* graphic_decompression_buffer() { return graphics_graphic_decompression_buffer; }
    uint8* decompressed_loading_letters() { return graphics_decompressed_loading_letters; }
};

extern Graphics_t graphics;
