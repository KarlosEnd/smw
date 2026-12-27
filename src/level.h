#pragma once

#include "types.h"
#include "variables.h"

// Proxy object that acts as a singleton for loading levels and processing Map16 blocks
struct LevelLoader_t {
    uint8& sub_scr_pos() { return blocks_sub_scr_pos; }
    uint8& size_or_type() { return blocks_size_or_type; }
    uint8& object_number() { return blocks_object_number; }
    uint16& ypos() { return blocks_ypos; }
    uint16& xpos() { return blocks_xpos; }
    uint8& map16_to_generate() { return blocks_map16_to_generate; }
    
    uint8& give_life_in_bonus_flags_row1() { return blocks_give_life_in_bonus_flags_row1; }
    uint8& give_life_in_bonus_flags_row2() { return blocks_give_life_in_bonus_flags_row2; }
    uint8& give_life_in_bonus_flags_row3() { return blocks_give_life_in_bonus_flags_row3; }
    uint8& give_life_in_bonus_flags_row4() { return blocks_give_life_in_bonus_flags_row4; }
    uint8& give_life_in_bonus_flags_row5() { return blocks_give_life_in_bonus_flags_row5; }
    
    uint8& note_block_bounce_flag() { return blocks_note_block_bounce_flag; }
    uint8& lowest_number_solid_map16_tile_for_sprites() { return blocks_lowest_number_solid_map16_tile_for_sprites; }
    uint8& highest_number_solid_map16_tile_for_sprites() { return blocks_highest_number_solid_map16_tile_for_sprites; }
    uint8& currently_processed_map16_tile_lo() { return blocks_currently_processed_map16_tile_lo; }
    uint8& copy_of_currently_processed_map16_tile_lo1() { return blocks_copy_of_currently_processed_map16_tile_lo1; }
    uint8& multi_coin_block_timer() { return blocks_multi_coin_block_timer; }
    uint8& copy_of_currently_processed_map16_tile_lo2() { return blocks_copy_of_currently_processed_map16_tile_lo2; }
    
    uint8& screen_to_place_current_object() { return blocks_screen_to_place_current_object; }
    uint8& screen_to_place_next_object() { return blocks_screen_to_place_next_object; }
    
    uint16& layer1_vramupload_address() { return blocks_layer1_vramupload_address; }
    uint16* layer1_tiles_to_upload_buffer() { return blocks_layer1_tiles_to_upload_buffer; }
    uint16& layer2_vramupload_address() { return blocks_layer2_vramupload_address; }
    uint16* layer2_tiles_to_upload_buffer() { return blocks_layer2_tiles_to_upload_buffer; }
    
    uint8* layer2_tiles_lo() { return blocks_layer2_tiles_lo; }
    uint8* layer2_tiles_hi() { return blocks_layer2_tiles_hi; }
    uint8* map16_table_lo() { return blocks_map16_table_lo; }
    uint8* map16_table_hi() { return blocks_map16_table_hi; }

    // ----------------------------------------------------
    // OOP behavior methods (implemented in oop_facade.cpp)
    // ----------------------------------------------------
    void ProcessExtendedObject();
    void ProcessTilesetObject();
    void GenerateTile();
};

extern LevelLoader_t level;
