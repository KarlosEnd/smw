$replacements = @{
    '\bow_player_direction\b' = 'overworld.player_direction()'
    '\bow_enter_level_flag\b' = 'overworld.enter_level_flag()'
    '\bow_level_number_lo\b' = 'overworld.level_number_lo()'
    '\bow_tile_player_is_standing_on\b' = 'overworld.tile_player_is_standing_on()'
    '\bow_currently_loaded_submap\b' = 'overworld.currently_loaded_submap()'
    '\bow_destroy_tile_event_tile_index\b' = 'overworld.destroy_tile_event_tile_index()'
    '\bow_destroy_tile_event_vramindex\b' = 'overworld.destroy_tile_event_vramindex()'
    '\bow_process_hardcoded_path_flag\b' = 'overworld.process_hardcoded_path_flag()'
    '\bow_hardcoded_path_index\b' = 'overworld.hardcoded_path_index()'
    '\bow_layer1_sub_xpos\b' = 'overworld.layer1_sub_xpos()'
    '\bow_layer1_sub_ypos\b' = 'overworld.layer1_sub_ypos()'
    '\bow_player_on_climbing_tile\b' = 'overworld.player_on_climbing_tile()'
    '\bow_on_screen_xpos_of_current_event_tile\b' = 'overworld.on_screen_xpos_of_current_event_tile()'
    '\bow_on_screen_ypos_of_current_event_tile\b' = 'overworld.on_screen_ypos_of_current_event_tile()'
    '\bow_event_tile_size_address_hi\b' = 'overworld.event_tile_size_address_hi()'
    '\bow_hdmatransition_effect_flag\b' = 'overworld.hdmatransition_effect_flag()'
    '\bow_hdmatransition_effect_xpos\b' = 'overworld.hdmatransition_effect_xpos()'
    '\bow_hdmatransition_effect_ypos\b' = 'overworld.hdmatransition_effect_ypos()'
    '\bow_warping_on_pipe_or_star_flag\b' = 'overworld.warping_on_pipe_or_star_flag()'
    '\bow_active_earthquake_event\b' = 'overworld.active_earthquake_event()'
    '\bow_submap_switch_process\b' = 'overworld.submap_switch_process()'
    '\bow_current_event_number\b' = 'overworld.current_event_number()'
    '\bow_starting_event_tile\b' = 'overworld.starting_event_tile()'
    '\bow_final_event_tile\b' = 'overworld.final_event_tile()'
    '\bow_scroll_camera_xpos\b' = 'overworld.scroll_camera_xpos()'
    '\bow_scroll_camera_ypos\b' = 'overworld.scroll_camera_ypos()'
    '\bow_star_pipe_index\b' = 'overworld.star_pipe_index()'
    '\bow_star_launch_speed\b' = 'overworld.star_launch_speed()'
    '\bow_level_tile_settings\b' = 'overworld.level_tile_settings()'
    '\bow_event_flags\b' = 'overworld.event_flags()'
    '\bow_players_map\b' = 'overworld.players_map()'
    '\bow_players_animation\b' = 'overworld.players_animation()'
    '\bow_players_pos\b' = 'overworld.players_pos()'
    '\bow_players_grid_aligned_pos\b' = 'overworld.players_grid_aligned_pos()'
    '\bow_save_buffer\b' = 'overworld.save_buffer()'
    '\bow_level_number_of_each_tiletbl\b' = 'overworld.level_number_of_each_tiletbl()'
    '\bow_level_direction_flags\b' = 'overworld.level_direction_flags()'
    '\bow_byte_7EE000\b' = 'overworld.byte_7EE000()'
    '\bow_layer2_event_tiles\b' = 'overworld.layer2_event_tiles()'
    '\bow_layer2_tiles\b' = 'overworld.layer2_tiles()'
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
        # Check if we need to include overworld.h
        if ($content -notmatch '#include "overworld.h"' -and $file.Name -ne "smw_rtl.cpp") {
            # Find the last include and append after it
            $content = $content -replace '(#include "[^"]+"\r?\n)(?!#include)', "`$1#include `"overworld.h`"`r`n"
        }
        
        Set-Content -Path $file.FullName -Value $content -NoNewline
        Write-Host "Updated $($file.Name)"
    }
}
Write-Host "Done."
