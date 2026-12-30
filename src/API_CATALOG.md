# Catálogo Exhaustivo de la API Lua — SMW PC Port

Este documento cataloga **todas** las funciones C++ expuestas como módulos Lua para mods.
Cada entrada indica: nombre en Lua, módulo, función C++ subyacente, archivo y si está implementado.

---

## Convenciones

- Todos los módulos viven bajo la tabla global `smw`.
- Ejemplo: `smw.entities.spawn("custom_shell", 100, 200)`.
- Los bindings usan validación de tipos con `luaL_check*` y reportan errores descriptivos.

---

## Módulos implementados

### smw.* (nivel raíz)

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.log(msg)` | `Lua_Log` | lua_script_engine.cpp | ✅ |
| `smw.get_frame()` | `Lua_GetFrame` | lua_script_engine.cpp | ✅ |
| `smw.get_game_mode()` | `Lua_GetGameMode` | lua_script_engine.cpp | ✅ |
| `smw.get_loaded_mods()` | `Lua_GetLoadedMods` | lua_script_engine.cpp | ✅ |
| `smw.on(event, fn)` | `Lua_On` | lua_script_engine.cpp | ✅ |

### smw.scene.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.scene.start(name)` | `Lua_SceneStart` | lua_script_engine.cpp | ✅ |
| `smw.scene.stop()` | `Lua_SceneStop` | lua_script_engine.cpp | ✅ |
| `smw.scene.is_active()` | `Lua_SceneIsActive` | lua_script_engine.cpp | ✅ |
| `smw.scene.get_name()` | `Lua_SceneGetName` | lua_script_engine.cpp | ✅ |
| `smw.scene.clear()` | `Lua_SceneClear` | lua_script_engine.cpp | ✅ |
| `smw.scene.clear_bg()` | `Lua_SceneClearBg` | lua_script_engine.cpp | ✅ |
| `smw.scene.gradient(...)` | `Lua_SceneGradient` | lua_script_engine.cpp | ✅ |
| `smw.scene.draw_image(...)` | `Lua_SceneDrawImage` | lua_script_engine.cpp | ✅ |
| `smw.scene.rect(...)` | `Lua_SceneRect` | lua_script_engine.cpp | ✅ |
| `smw.scene.text(...)` | `Lua_SceneText` | lua_script_engine.cpp | ✅ |
| `smw.scene.smw_text(...)` | `Lua_SceneSmwText` | lua_script_engine.cpp | ✅ |
| `smw.scene.smw_tile(...)` | `Lua_SceneSmwTile` | lua_script_engine.cpp | ✅ |

### smw.mods.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.mods.list()` | `Lua_ModsList` | lua_script_engine.cpp | ✅ |
| `smw.mods.is_enabled(id)` | `Lua_ModsIsEnabled` | lua_script_engine.cpp | ✅ |
| `smw.mods.set_enabled(id, bool)` | `Lua_ModsSetEnabled` | lua_script_engine.cpp | ✅ |
| `smw.mods.reload()` | `Lua_ModsReload` | lua_script_engine.cpp | ✅ |
| `smw.mods.is_reloading()` | `Lua_ModsIsReloading` | lua_script_engine.cpp | ✅ |

### smw.menu.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.menu.get_cursor()` | `Lua_MenuGetCursor` | lua_script_engine.cpp | ✅ |
| `smw.menu.get_cursor_frame()` | `Lua_MenuGetCursorFrame` | lua_script_engine.cpp | ✅ |
| `smw.menu.set_submenu_active(bool)` | `Lua_MenuSetSubmenuActive` | lua_script_engine.cpp | ✅ |
| `smw.menu.is_submenu_active()` | `Lua_MenuIsSubmenuActive` | lua_script_engine.cpp | ✅ |
| `smw.menu.register_option(...)` | `Lua_MenuRegisterOption` | lua_script_engine.cpp | ✅ |
| `smw.menu.open_submenu(...)` | `Lua_MenuOpenSubmenu` | lua_script_engine.cpp | ✅ |
| `smw.menu.close_submenu()` | `Lua_MenuCloseSubmenu` | lua_script_engine.cpp | ✅ |

### smw.audio.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.audio.load_sfx(ch, id, path)` | `Lua_AudioLoadSfx` | lua_script_engine.cpp | ✅ |
| `smw.audio.load_music(id, path)` | `Lua_AudioLoadMusic` | lua_script_engine.cpp | ✅ |
| `smw.audio.play_sfx(ch, id)` | `Lua_AudioPlaySfx` | lua_script_engine.cpp | ✅ |
| `smw.audio.play_music(id)` | `Lua_AudioPlayMusic` | lua_script_engine.cpp | ✅ |
| `smw.audio.stop_music()` | `Lua_AudioStopMusic` | lua_script_engine.cpp | ✅ |
| `smw.audio.set_sfx_volume(channel, vol)` | `Lua_AudioSetSfxVolume` | lua_script_engine.cpp | ✅ |
| `smw.audio.set_music_volume(vol)` | `Lua_AudioSetMusicVolume` | lua_script_engine.cpp | ✅ |
| `smw.audio.pause_music()` | `Lua_AudioPauseMusic` | lua_script_engine.cpp | ✅ |
| `smw.audio.resume_music()` | `Lua_AudioResumeMusic` | lua_script_engine.cpp | ✅ |

### smw.gfx.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.gfx.load_png(id, path)` | `Lua_GfxLoadPng` | lua_script_engine.cpp | ✅ |
| `smw.gfx.has_texture(id)` | `Lua_GfxHasTexture` | lua_script_engine.cpp | ✅ |
| `smw.gfx.texture_size(id)` | `Lua_GfxTextureSize` | lua_script_engine.cpp | ✅ |
| `smw.gfx.draw(...)` | `Lua_GfxDraw` | lua_script_engine.cpp | ✅ |

### smw.player.* (extendido)

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.player.get()` | `Lua_PlayerGet` | lua_script_engine.cpp | ✅ |
| `smw.player.set(tbl)` | `Lua_PlayerSet` | lua_script_engine.cpp | ✅ |
| `smw.player.hurt()` | `Lua_PlayerHurt` | lua_script_engine.cpp | ✅ |
| `smw.player.kill()` | `Lua_PlayerKill` | lua_script_engine.cpp | ✅ |
| `smw.player.get_power_up()` | `Lua_PlayerGetPowerUp` | lua_script_engine.cpp | ✅ |
| `smw.player.set_power_up(v)` | `Lua_PlayerSetPowerUp` | lua_script_engine.cpp | ✅ |
| `smw.player.get_state()` | `Lua_PlayerGetState` | lua_script_engine.cpp | ✅ |
| `smw.player.set_state(v)` | `Lua_PlayerSetState` | lua_script_engine.cpp | ✅ |
| `smw.player.get_x()` | `Lua_PlayerGetX` | lua_script_engine.cpp | ✅ |
| `smw.player.set_x(v)` | `Lua_PlayerSetX` | lua_script_engine.cpp | ✅ |
| `smw.player.get_y()` | `Lua_PlayerGetY` | lua_script_engine.cpp | ✅ |
| `smw.player.set_y(v)` | `Lua_PlayerSetY` | lua_script_engine.cpp | ✅ |
| `smw.player.get_xspeed()` | `Lua_PlayerGetXSpeed` | lua_script_engine.cpp | ✅ |
| `smw.player.set_xspeed(v)` | `Lua_PlayerSetXSpeed` | lua_script_engine.cpp | ✅ |
| `smw.player.get_yspeed()` | `Lua_PlayerGetYSpeed` | lua_script_engine.cpp | ✅ |
| `smw.player.set_yspeed(v)` | `Lua_PlayerSetYSpeed` | lua_script_engine.cpp | ✅ |
| `smw.player.get_facing()` | `Lua_PlayerGetFacing` | lua_script_engine.cpp | ✅ |
| `smw.player.set_facing(v)` | `Lua_PlayerSetFacing` | lua_script_engine.cpp | ✅ |
| `smw.player.get_lives()` | `Lua_PlayerGetLives` | lua_script_engine.cpp | ✅ |
| `smw.player.set_lives(v)` | `Lua_PlayerSetLives` | lua_script_engine.cpp | ✅ |
| `smw.player.get_coins()` | `Lua_PlayerGetCoins` | lua_script_engine.cpp | ✅ |
| `smw.player.set_coins(v)` | `Lua_PlayerSetCoins` | lua_script_engine.cpp | ✅ |
| `smw.player.is_on_yoshi()` | `Lua_PlayerIsOnYoshi` | lua_script_engine.cpp | ✅ |

*Fuente C++: `src/player.h` (clase `Player_t`, variable global `player`)*

### smw.save.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.save.save_slot(slot)` | `Lua_SaveSlot` | lua_script_engine.cpp | ✅ |
| `smw.save.load_slot(slot)` | `Lua_LoadSlot` | lua_script_engine.cpp | ✅ |

### smw.entities.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.entities.register(def)` | `Lua_EntitiesRegister` | lua_script_engine.cpp | ✅ |
| `smw.entities.spawn(type, x, y)` | `Lua_EntitiesSpawn` | lua_script_engine.cpp | ✅ |
| `smw.entities.spawn_vanilla(sprite_id, x, y)` | `Lua_EntitiesSpawnVanilla` | lua_script_engine.cpp | ✅ |
| `smw.entities.destroy(id)` | `Lua_EntitiesDestroy` | lua_script_engine.cpp | ✅ |
| `smw.entities.clear_dynamic()` | `Lua_EntitiesClearDynamic` | lua_script_engine.cpp | ✅ |
| `smw.entities.get(id)` | `Lua_EntitiesGet` | lua_script_engine.cpp | ✅ |
| `smw.entities.get_field(id, key)` | `Lua_EntitiesGetField` | lua_script_engine.cpp | ✅ |
| `smw.entities.set(id, key, val)` | `Lua_EntitiesSet` | lua_script_engine.cpp | ✅ |
| `smw.entities.get_prop(id, key)` | `Lua_EntitiesGetProp` | lua_script_engine.cpp | ✅ |
| `smw.entities.set_prop(id, key, val)` | `Lua_EntitiesSetProp` | lua_script_engine.cpp | ✅ |
| `smw.entities.set_hooks(slot, hooks)` | `Lua_EntitiesSetHooks` | lua_script_engine.cpp | ✅ |
| `smw.entities.clear_hooks(slot)` | `Lua_EntitiesClearHooks` | lua_script_engine.cpp | ✅ |
| `smw.entities.set_type_hooks(sprite_id, hooks)` | `Lua_EntitiesSetTypeHooks` | lua_script_engine.cpp | ✅ |
| `smw.entities.clear_type_hooks(sprite_id)` | `Lua_EntitiesClearTypeHooks` | lua_script_engine.cpp | ✅ |
| `smw.entities.set_global_hooks(hooks)` | `Lua_EntitiesSetGlobalHooks` | lua_script_engine.cpp | ✅ |
| `smw.entities.clear_global_hooks()` | `Lua_EntitiesClearGlobalHooks` | lua_script_engine.cpp | ✅ |
| `smw.entities.add_behavior(id, flag)` | `Lua_EntitiesAddBehavior` | lua_script_engine.cpp | ✅ |
| `smw.entities.remove_behavior(id, flag)` | `Lua_EntitiesRemoveBehavior` | lua_script_engine.cpp | ✅ |
| `smw.entities.set_behaviors(id, flags)` | `Lua_EntitiesSetBehaviors` | lua_script_engine.cpp | ✅ |
| `smw.entities.get_behaviors(id)` | `Lua_EntitiesGetBehaviors` | lua_script_engine.cpp | ✅ |
| `smw.entities.get_effective_behaviors(id)` | `Lua_EntitiesGetEffectiveBehaviors` | lua_script_engine.cpp | ✅ |
| `smw.entities.has_behavior(id, flag)` | `Lua_EntitiesHasBehavior` | lua_script_engine.cpp | ✅ |
| `smw.entities.set_type_behavior(type, ov)` | `Lua_EntitiesSetTypeBehaviorOverride` | lua_script_engine.cpp | ✅ |
| `smw.entities.clear_type_behavior(type)` | `Lua_EntitiesClearTypeBehaviorOverride` | lua_script_engine.cpp | ✅ |
| `smw.entities.set_global_behavior(flag, state)` | `Lua_EntitiesSetGlobalBehaviorOverride` | lua_script_engine.cpp | ✅ |
| `smw.entities.clear_global_behavior()` | `Lua_EntitiesClearGlobalBehaviorOverride` | lua_script_engine.cpp | ✅ |
| `smw.entities.add_component(id, name)` | `Lua_EntitiesAddComponent` | lua_script_engine.cpp | ✅ |
| `smw.entities.remove_component(id, name)` | `Lua_EntitiesRemoveComponent` | lua_script_engine.cpp | ✅ |
| `smw.entities.has_component(id, name)` | `Lua_EntitiesHasComponent` | lua_script_engine.cpp | ✅ |
| `smw.entities.get_components(id)` | `Lua_EntitiesGetComponents` | lua_script_engine.cpp | ✅ |
| `smw.entities.list()` | `Lua_EntitiesList` | lua_script_engine.cpp | ✅ |
| `smw.entities.dynamic_count()` | `Lua_EntitiesDynamicCount` | lua_script_engine.cpp | ✅ |
| `smw.entities.legacy_count()` | `Lua_EntitiesLegacyCount` | lua_script_engine.cpp | ✅ |
| `smw.entities.total_count()` | `Lua_EntitiesTotalCount` | lua_script_engine.cpp | ✅ |

*Fuente C++: `src/entity_manager.cpp/h`, `src/entity.h`*

### smw.component.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.component.register(name, def)` | `Lua_ComponentRegister` | lua_script_engine.cpp | ✅ |
| `smw.component.list()` | `Lua_ComponentList` | lua_script_engine.cpp | ✅ |

*Fuente C++: `src/entity_manager.cpp/h` (ComponentDef, `g_components`)*

### smw.animations.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.animations.create_clip(def)` | `Lua_AnimationsCreateClip` | lua_script_engine.cpp | ✅ |
| `smw.animations.play(id, clip)` | `Lua_AnimationsPlay` | lua_script_engine.cpp | ✅ |
| `smw.animations.pause(id)` | `Lua_AnimationsPause` | lua_script_engine.cpp | ✅ |
| `smw.animations.resume(id)` | `Lua_AnimationsResume` | lua_script_engine.cpp | ✅ |
| `smw.animations.stop(id)` | `Lua_AnimationsStop` | lua_script_engine.cpp | ✅ |
| `smw.animations.set_speed(id, spd)` | `Lua_AnimationsSetSpeed` | lua_script_engine.cpp | ✅ |
| `smw.animations.get_state(id)` | `Lua_AnimationsGetState` | lua_script_engine.cpp | ✅ |

### smw.camera.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.camera.get()` | `Lua_CameraGet` | lua_script_engine.cpp | ✅ |
| `smw.camera.shake(val)` | `Lua_CameraShake` | lua_script_engine.cpp | ✅ |

*Fuente C++: `mirror.current_layer1_xpos/ypos` (variables.h), `timers.shake_layer1()`*

### smw.level.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.level.get_info()` | `Lua_LevelGetInfo` | lua_script_engine.cpp | ✅ |
| `smw.level.complete(exit_action)` | `Lua_LevelComplete` | lua_script_engine.cpp | ✅ |
| `smw.level.get_tile(wx, wy)` | `Lua_LevelGetTile` | lua_script_engine.cpp | ✅ |
| `smw.level.is_solid(wx, wy)` | `Lua_LevelIsSolid` | lua_script_engine.cpp | ✅ |
| `smw.level.set_tile(wx, wy, tile_id)` | `Lua_LevelSetTile` | lua_script_engine.cpp | ✅ |

*Fuente C++: `src/level_collision.cpp/h` (`LevelCollision::GetMap16At`, `SetMap16At`, `IsSolidAt`)*

### smw.input.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.input.get()` | `Lua_InputGet` | lua_script_engine.cpp | ✅ |
| `smw.input.is_down(name)` | `Lua_InputIsDown` | lua_script_engine.cpp | ✅ |
| `smw.input.is_pressed(name)` | `Lua_InputIsPressed` | lua_script_engine.cpp | ✅ |
| `smw.input.mouse()` | `Lua_InputMouse` | lua_script_engine.cpp | ✅ |

*Fuente C++: `src/io.h` (struct `Io_t`, variable global `io`)*

### smw.ram.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.ram.read_u8(addr)` | `Lua_RamReadU8` | lua_script_engine.cpp | ✅ |
| `smw.ram.write_u8(addr, val)` | `Lua_RamWriteU8` | lua_script_engine.cpp | ✅ |
| `smw.ram.read_u16(addr)` | `Lua_RamReadU16` | lua_script_engine.cpp | ✅ |
| `smw.ram.write_u16(addr, val)` | `Lua_RamWriteU16` | lua_script_engine.cpp | ✅ |

*Fuente C++: `src/variables.h` (`g_ram[0x20000]`)*

### smw.game.* (nuevo)

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.game.get_mode()` | `Lua_GameGetMode` | lua_script_engine.cpp | ✅ |
| `smw.game.set_mode(mode)` | `Lua_GameSetMode` | lua_script_engine.cpp | ✅ |
| `smw.game.process_mode()` | `Lua_GameProcessMode` | lua_script_engine.cpp | ✅ |
| `smw.game.run_one_frame()` | `Lua_GameRunOneFrame` | lua_script_engine.cpp | ✅ |
| `smw.game.poll_inputs()` | `Lua_GamePollInputs` | lua_script_engine.cpp | ✅ |

*Fuente C++: `src/game.h` (struct `Game`, `GameMode` enum en `game_modes.h`)*

### smw.timers.* (nuevo)

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.timers.get_all()` | `Lua_TimersGetAll` | lua_script_engine.cpp | ✅ |
| `smw.timers.get(name)` | `Lua_TimerGet` | lua_script_engine.cpp | ✅ |
| `smw.timers.set(name, val)` | `Lua_TimerSet` | lua_script_engine.cpp | ✅ |

*Timers soportados por nombre: `star_power`, `player_hurt`, `shake_layer1`, `end_level`, `give1up` (y todos los ~60 de `timers.h` vía `get_all`)*

*Fuente C++: `src/timers.h` (struct `Timers_t`, variable global `timers`)*

### smw.misc.* (nuevo)

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.misc.get(name)` | `Lua_MiscGet` | lua_script_engine.cpp | ✅ |
| `smw.misc.set(name, val)` | `Lua_MiscSet` | lua_script_engine.cpp | ✅ |

*Campos soportados: `second_level_layer_xpos`, `second_level_layer_ypos`, `m7_rotation`, `m7_angle`, `level_layout_flags`, `screens_in_lvl`, `game_mode`, `intro_level_flag`, `current_save_file`, `nmito_use_flag`, `mosaic_direction`, `exit_level_action`, `music_register_backup`, `which_file_to_erase`, `item_memory_setting`, `currently_active_boss_end_cutscene`, `color_of_palace_switch_pressed1`, `currently_active_boss`, `lrscroll_direction`, `color_of_palace_switch_pressed2`, `display_message`, `death_message_to_display`, `layer3_xspeed`, `layer3_yspeed`, `layer3_tide_sub_ypos`, `layer3_xdisp`, `layer1_xdisp`, `layer1_ydisp`, `layer2_xdisp`, `layer2_ydisp`, `player_on_solid_sprite`, `random_byte1`, `random_byte2`, `level_mode_setting`, `level_header_entrance_settings`, `fgpalette_setting`, `sprite_palette_setting`, `background_color_setting`, `bgpalette_setting`, `level_tileset_setting`, `current_layer_being_processed`, `mode7_tilemap_index`, `level_layer3_settings`, `title_screen_movement_data_index`*

*Fuente C++: `src/misc_state.h` (struct `MiscState_t`, variable global `misc`)*

### smw.game_flags.* (nuevo)

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.game_flags.get(name)` | `Lua_GameFlagsGet` | lua_script_engine.cpp | ✅ |
| `smw.game_flags.set(name, val)` | `Lua_GameFlagsSet` | lua_script_engine.cpp | ✅ |

*Banderas soportadas: `irqto_use`, `underwater_level`, `ice_level`, `sprites_locked`, `two_player_game`, `switch_players`, `yoshi_saved`, `show_continue_and_end`, `show_save_prompt`, `got_midpoint`, `pause`, `disable_layer3_scroll`, `cape_to_sprite_interaction`, `enable_vert_scroll`, `lrscroll_flag`, `layer3_tide_level`, `scroll_up_to_player`, `about_to_warp_in_pipe`, `reznor_room_oamindex_timer`, `display_yoshis_wings`, `layer1_horiz_scroll_level_setting`, `layer1_vert_scroll_level_setting`, `layer2_horiz_scroll_level_setting`, `layer2_vert_scroll_level_setting`, `prevent_coin_bonus_game_replay`, `secret_goal_sprite`, `show_player_start`, `disable_no_yoshi_intro`, `active_bonus_game`, `keyhole_anim_phase`, `upload_load_screen_letters_tovram`, `layer3_vert_scroll_direction`, `skip_spotlight_init`, `on_off_switch`, `update_background_sprites_in_koopa_kid_rooms`, `standing_on_beta_cage`, `run_cluster_sprites`, `player_climb_on_air`, `player_in_lakitus_cloud`, `wake_up_rip_van_fish`, `active_create_eat_block`, `restoresp1_tiles_after_mario_start`, `message_window_size_change_direction`, `who_gets_lives_in_exchange_menu`, `use_secondary_entrance`, `disable_bonus_game_sprite`, `side_exits`, `show_victory_pose_during_level_end`, `active_fast_background_scroll_generator`, `prevent_yoshi_carry_over`, `change_submap_music_on_player_switch`, `update_credits_background`*

*Fuente C++: `src/game_flags.h` (struct `GameFlags_t`, variable global `game_flags`)*

### smw.mirror.* (nuevo)

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.mirror.get(name)` | `Lua_MirrorGet` | lua_script_engine.cpp | ✅ |
| `smw.mirror.set(name, val)` | `Lua_MirrorSet` | lua_script_engine.cpp | ✅ |

*Campos soportados: `current_layer1_xpos`, `current_layer1_ypos`, `current_layer2_xpos`, `current_layer2_ypos`, `layer3_xpos`, `layer3_ypos`, `m7_center_xpos`, `m7_center_ypos`, `m7_xpos`, `m7_ypos`, `m7_matrix_alo`, `m7_matrix_ahi`, `m7_matrix_blo`, `m7_matrix_bhi`, `m7_matrix_clo`, `m7_matrix_chi`, `m7_matrix_dlo`, `m7_matrix_dhi`, `bgmode_and_tile_size_setting`, `oamaddress_lo`, `color_math_select_and_enable`, `bg1_and2_window_mask_settings`, `bg3_and4_window_mask_settings`, `object_and_color_window_settings`, `color_math_initial_settings`, `main_screen_layers`, `sub_screen_layers`, `hdmaenable`, `screen_display_register`, `mosaic_size_and_bgenable`*

*Fuente C++: `src/mirror.h` (struct `Mirror_t`, variable global `mirror`)*

### smw.events.* (nuevo)

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.events.emit(event_name)` | `Lua_EventsEmit` | lua_script_engine.cpp | ✅ |

*Permite que un mod emita eventos personalizados que otros mods (o el mismo) pueden escuchar con `smw.on(event_name, fn)`.*

*Fuente C++: `src/event_system.cpp/h` (`EventSystem::EmitEvent`)*

### smw.physics.*

| Función | C++ | Archivo | Estado |
|---|---|---|---|
| `smw.physics.sync_to_slot(slot)` | `Lua_PhysicsSyncToSlot` | lua_script_engine.cpp | ✅ |
| `smw.physics.sync_from_slot(slot)` | `Lua_PhysicsSyncFromSlot` | lua_script_engine.cpp | ✅ |
| `smw.physics.apply_gravity(slot)` | `Lua_PhysicsApplyGravity` | lua_script_engine.cpp | ✅ |
| `smw.physics.apply_level_collision(slot)` | `Lua_PhysicsApplyLevelCollision` | lua_script_engine.cpp | ✅ |
| `smw.physics.apply_position_x(slot)` | `Lua_PhysicsApplyPositionX` | lua_script_engine.cpp | ✅ |
| `smw.physics.apply_position_y(slot)` | `Lua_PhysicsApplyPositionY` | lua_script_engine.cpp | ✅ |
| `smw.physics.check_floor(slot)` | `Lua_PhysicsCheckFloor` | lua_script_engine.cpp | ✅ |
| `smw.physics.check_wall(slot)` | `Lua_PhysicsCheckWall` | lua_script_engine.cpp | ✅ |
| `smw.physics.check_ceiling(slot)` | `Lua_PhysicsCheckCeiling` | lua_script_engine.cpp | ✅ |
| `smw.physics.set_y_speed_slope(slot)` | `Lua_PhysicsSetYSpeedSlope` | lua_script_engine.cpp | ✅ |
| `smw.physics.change_direction(slot)` | `Lua_PhysicsChangeDirection` | lua_script_engine.cpp | ✅ |
| `smw.physics.position_next_to_player(slot)` | `Lua_PhysicsPositionNextToPlayer` | lua_script_engine.cpp | ✅ |
| `smw.physics.get_kick_speed(index)` | `Lua_PhysicsGetKickSpeed` | lua_script_engine.cpp | ✅ |
| `smw.physics.throw_shell(id, upward)` | `Lua_PhysicsThrowShell` | lua_script_engine.cpp | ✅ |
| `smw.physics.is_player_carrying()` | `Lua_PhysicsIsPlayerCarrying` | lua_script_engine.cpp | ✅ |
| `smw.physics.get_carry_flag1()` | `Lua_PhysicsGetCarryFlag1` | lua_script_engine.cpp | ✅ |
| `smw.physics.get_carry_flag2()` | `Lua_PhysicsGetCarryFlag2` | lua_script_engine.cpp | ✅ |
| `smw.physics.set_carry_flags(f1, f2)` | `Lua_PhysicsSetCarryFlags` | lua_script_engine.cpp | ✅ |
| `smw.physics.is_holding_run()` | `Lua_PhysicsIsHoldingRun` | lua_script_engine.cpp | ✅ |
| `smw.physics.is_holding_down()` | `Lua_PhysicsIsHoldingDown` | lua_script_engine.cpp | ✅ |
| `smw.physics.get_player_facing()` | `Lua_PhysicsGetPlayerFacing` | lua_script_engine.cpp | ✅ |
| `smw.physics.get_player_xspeed()` | `Lua_PhysicsGetPlayerXSpeed` | lua_script_engine.cpp | ✅ |
| `smw.physics.get_player_yspeed()` | `Lua_PhysicsGetPlayerYSpeed` | lua_script_engine.cpp | ✅ |
| `smw.physics.is_player_on_yoshi()` | `Lua_PhysicsIsPlayerOnYoshi` | lua_script_engine.cpp | ✅ |
| `smw.physics.player_hurt()` | `Lua_PhysicsPlayerHurt` | lua_script_engine.cpp | ✅ |
| `smw.physics.player_stomp_bounce()` | `Lua_PhysicsPlayerStompBounce` | lua_script_engine.cpp | ✅ |
| `smw.physics.stun_sprite(slot)` | `Lua_PhysicsStunSprite` | lua_script_engine.cpp | ✅ |
| `smw.physics.kick_sprite(slot)` | `Lua_PhysicsKickSprite` | lua_script_engine.cpp | ✅ |
| `smw.physics.carry_sprite(slot)` | `Lua_PhysicsCarrySprite` | lua_script_engine.cpp | ✅ |
| `smw.physics.give_player_star_power()` | `Lua_PhysicsGivePlayerStarPower` | lua_script_engine.cpp | ✅ |
| `smw.physics.spawn_player_fireball()` | `Lua_PhysicsSpawnPlayerFireball` | lua_script_engine.cpp | ✅ |
| `smw.physics.spawn_score_sprite_at_player_position(type)` | `Lua_PhysicsSpawnScoreSpriteAtPlayerPosition` | lua_script_engine.cpp | ✅ |
| `smw.physics.spawn_sparkles(slot)` | `Lua_PhysicsSpawnSparkles` | lua_script_engine.cpp | ✅ |
| `smw.physics.spawn_normal_sprite_turn_around_smoke(slot)` | `Lua_PhysicsSpawnNormalSpriteTurnAroundSmoke` | lua_script_engine.cpp | ✅ |

*Fuente C++: `src/entity_manager.cpp/h` (wrappers que llaman a `SprStatus09_Stunned`, `SprStatus0A_Kicked`, `SprStatus0B_Carried`, `GivePlayerStarPower`, `SpawnPlayerFireball`, `SpawnScoreSpriteAtPlayerPosition`, `SpawnSparklesSpriteEntry`, `SpawnNormalSpriteTurnAroundSmoke` de `smw_01.cpp`)*

---

## Tablas de constantes (solo lectura)

| Tabla | Contenido | Estado |
|---|---|---|
| `smw.sfx` | IDs de efectos de sonido | ✅ |
| `smw.music` | IDs de música | ✅ |
| `smw.sprites` | IDs de sprites | ✅ |
| `smw.behaviors` | Máscaras de comportamiento (`kBehavior_*`) | ✅ |
| `smw.powerups` | IDs de power-ups | ✅ |
| `smw.game_mode` | Valores de `GameMode` | ✅ |
| `smw.buttons` | Máscaras de botones | ✅ |

---

## Eventos emitidos a Lua (smw.on)

| Evento | Argumentos | Fuente |
|---|---|---|
| `frame_update` | (ninguno) | EventSystem frame |
| `level_load` | (ninguno) | EventSystem nivel cargado |
| `level_complete` | `exit_action` | EventSystem |
| `player_jump` | `is_spin` | EventSystem |
| `player_hurt` | `powerup_before` | EventSystem |
| `player_death` | (ninguno) | EventSystem |
| `sprite_init` | `slot, sprite_id` | EventSystem |
| `sprite_clear` | `slot, sprite_id` | EventSystem |
| `enemy_stomp` | `slot, sprite_id` | EventSystem |
| `item_collected` | `slot, sprite_id` | EventSystem |
| `mouse_down` | `x, y, button` | LuaScriptEngine |
| `scene_update` | `inputs` | LuaScriptEngine |
| `scene_render` | `w, h` | LuaScriptEngine |
| `overlay_render` | `w, h` | LuaScriptEngine |
| `sprite_spawned` | `slot, sprite_id` | EventSystem |
| `sprite_destroyed` | `slot, sprite_id` | EventSystem |
| `player_powerup_changed` | (ninguno) | EventSystem |

---

## Archivos modificados en esta implementación

| Archivo | Cambio |
|---|---|
| `src/lua_script_engine.cpp` | Bindings para `smw.game`, `smw.timers`, `smw.misc`, `smw.game_flags`, `smw.mirror`, `smw.events`, extensión de `smw.player` (14 campos), extensión de `smw.level` con `set_tile`, extensión de `smw.physics` (stun_sprite, kick_sprite, carry_sprite, give_player_star_power, spawn_player_fireball, spawn_score_sprite_at_player_position, spawn_sparkles, spawn_normal_sprite_turn_around_smoke), extensión de `smw.audio` (set_sfx_volume, set_music_volume, pause_music, resume_music), registros en `RegisterApi()`, suscripciones en `SubscribeEngineEvents` |
| `src/level_collision.h` | Declaración `SetMap16At(int32, int32, uint16)` |
| `src/level_collision.cpp` | Implementación `LevelCollision::SetMap16At` |
| `src/entity_manager.h` | Declaraciones de wrappers `StunSprite`, `KickSprite`, `CarrySprite`, `GivePlayerStarPower`, `SpawnPlayerFireball`, `SpawnScoreSpriteAtPlayerPosition`, `SpawnSparkles`, `SpawnNormalSpriteTurnAroundSmoke` |
| `src/entity_manager.cpp` | Implementaciones de wrappers anteriores + emisión de `EmitSpriteSpawned`/`EmitSpriteDestroyed` |
| `src/event_system.h` | Declaraciones de `SubscribeSpriteSpawned`, `SubscribeSpriteDestroyed`, `SubscribePlayerPowerupChanged`, `EmitSpriteSpawned`, `EmitSpriteDestroyed`, `EmitPlayerPowerupChanged` |
| `src/event_system.cpp` | Implementaciones de nuevos eventos + variables globales + limpieza en `ClearAll` |
| `src/audio_manager.h` | Declaraciones de `SetSfxVolume`, `SetMusicVolume`, `PauseMusic`, `ResumeMusic` en `IAudioBackend` y `AudioManager` |
| `src/audio_manager.cpp` | Implementaciones de métodos de `AudioManager` para volumen y pausa de música |
| `src/sdl_audio_backend.h` | Declaraciones de métodos de volumen/pausa + miembros `sfx_volume_`, `music_volume_`, `music_paused_` |
| `src/sdl_audio_backend.cpp` | Implementaciones de volumen/pausa + modificación de `MixIntoBuffer` para aplicar volumen y respetar pausa |

---

## Arquitectura de bindings (patrón repetido)

Para cada función C++ a exponer:

1. **Wrapper C++** (opcional): si la función no existe como método público, agregar wrapper en `entity_manager.cpp` o equivalente que llame al código original de SMW (`smw_XX.cpp`).
2. **Binding `Lua_*`**: función en `lua_script_engine.cpp` que lee argumentos con `luaL_check*`, llama al C++, devuelve resultados a Lua.
3. **Registro**: entrada en `luaL_Reg k<Modulo>Funcs[]` dentro de `RegisterApi()`, y `lua_setfield(L_, -2, "<modulo>")`.

---

## Próximos pasos pendientes (Fase 2 / 4)

- Verificación end-to-end: compilar `smw.vcxproj`, cargar `shell_demo`, crear mod de prueba con cada módulo nuevo
- Generador automático de documentación (comentarios C++ → `.md`)
- Generador automático de bindings (script Python)
- Más wrappers de `smw_01.cpp` si se necesitan (ej. `HandleNormalSpriteGravity` ya está vía `apply_gravity`, etc.)
- Soporte de volumen por canal de SFX en `SdlAudioBackend` (actualmente usa 255/máximo para SFX)
