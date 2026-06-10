$replacements = @{
    '\bblocks_sub_scr_pos\b' = 'level.sub_scr_pos()'
    '\bblocks_size_or_type\b' = 'level.size_or_type()'
    '\bblocks_object_number\b' = 'level.object_number()'
    '\bblocks_ypos\b' = 'level.ypos()'
    '\bblocks_xpos\b' = 'level.xpos()'
    '\bblocks_map16_to_generate\b' = 'level.map16_to_generate()'
    '\bblocks_give_life_in_bonus_flags_row1\b' = 'level.give_life_in_bonus_flags_row1()'
    '\bblocks_give_life_in_bonus_flags_row2\b' = 'level.give_life_in_bonus_flags_row2()'
    '\bblocks_give_life_in_bonus_flags_row3\b' = 'level.give_life_in_bonus_flags_row3()'
    '\bblocks_give_life_in_bonus_flags_row4\b' = 'level.give_life_in_bonus_flags_row4()'
    '\bblocks_give_life_in_bonus_flags_row5\b' = 'level.give_life_in_bonus_flags_row5()'
    '\bblocks_note_block_bounce_flag\b' = 'level.note_block_bounce_flag()'
    '\bblocks_lowest_number_solid_map16_tile_for_sprites\b' = 'level.lowest_number_solid_map16_tile_for_sprites()'
    '\bblocks_highest_number_solid_map16_tile_for_sprites\b' = 'level.highest_number_solid_map16_tile_for_sprites()'
    '\bblocks_currently_processed_map16_tile_lo\b' = 'level.currently_processed_map16_tile_lo()'
    '\bblocks_copy_of_currently_processed_map16_tile_lo1\b' = 'level.copy_of_currently_processed_map16_tile_lo1()'
    '\bblocks_multi_coin_block_timer\b' = 'level.multi_coin_block_timer()'
    '\bblocks_copy_of_currently_processed_map16_tile_lo2\b' = 'level.copy_of_currently_processed_map16_tile_lo2()'
    '\bblocks_screen_to_place_current_object\b' = 'level.screen_to_place_current_object()'
    '\bblocks_screen_to_place_next_object\b' = 'level.screen_to_place_next_object()'
    '\bblocks_layer1_vramupload_address\b' = 'level.layer1_vramupload_address()'
    '\bblocks_layer1_tiles_to_upload_buffer\b' = 'level.layer1_tiles_to_upload_buffer()'
    '\bblocks_layer2_vramupload_address\b' = 'level.layer2_vramupload_address()'
    '\bblocks_layer2_tiles_to_upload_buffer\b' = 'level.layer2_tiles_to_upload_buffer()'
    '\bblocks_layer2_tiles_lo\b' = 'level.layer2_tiles_lo()'
    '\bblocks_layer2_tiles_hi\b' = 'level.layer2_tiles_hi()'
    '\bblocks_map16_table_lo\b' = 'level.map16_table_lo()'
    '\bblocks_map16_table_hi\b' = 'level.map16_table_hi()'
}

$files = Get-ChildItem -Path "src" -Recurse -Filter "*.cpp"
foreach ($file in $files) {
    if ($file.Name -eq "variables.cpp") { continue }
    
    $content = Get-Content -Path $file.FullName -Raw
    $modified = $false
    
    foreach ($pattern in $replacements.Keys) {
        if ([regex]::IsMatch($content, $pattern)) {
            $content = [regex]::Replace($content, $pattern, $replacements[$pattern])
            $modified = $true
        }
    }
    
    if ($modified) {
        # Check if we need to include level.h
        if ($content -notmatch '#include "level.h"' -and $file.Name -ne "smw_rtl.cpp") {
            # Find the last include and append after it
            $content = $content -replace '(#include "[^"]+"\r?\n)(?!#include)', "`$1#include `"level.h`"`r`n"
        }
        
        Set-Content -Path $file.FullName -Value $content -NoNewline
        Write-Host "Updated $($file.Name)"
    }
}
Write-Host "Done."
