# ANÁLISIS DE BUGS — Etapa A (Desconexión de Player_t de g_ram)

## CAUSA RAÍZ IDENTIFICADA

Al convertir `Player_t` de métodos-proxy que leían/escribían `g_ram` a variables POD independientes,
se creó una **desincronización fatal**: existen DOS rutas de acceso al estado del jugador:

1. `player.xpos` → Ahora vive en la memoria de la struct (NUEVA, la que modificamos).
2. `player_xpos` (macro en `variables.h`) → Sigue apuntando a `g_ram[0x94]` (VIEJA, nunca se actualiza).

**Todo el código que usa los macros `player_xxx` de `variables.h` lee valores VACÍOS (cero) de `g_ram`.**
Esto explica: colisiones rotas, sprites desaparecidos, animaciones mal.

### Mapa de direcciones afectadas (player.h original → variables.h macro):
| Variable Player_t | Dirección g_ram | Macro en variables.h |
|---|---|---|
| current_power_up | 0x19 | player_current_power_up |
| current_state | 0x71 | player_current_state |
| in_air_flag | 0x72 | player_in_air_flag |
| ducking_flag | 0x73 | player_ducking_flag |
| climbing_flag | 0x74 | player_climbing_flag |
| swimming_flag | 0x75 | player_swimming_flag |
| facing_direction | 0x76 | player_facing_direction |
| blocked_flags | 0x77 | player_blocked_flags |
| hide_player_tile_flags | 0x78 | player_hide_player_tile_flags |
| sub_xspeed | 0x7A | player_sub_xspeed |
| xspeed | 0x7B | player_xspeed |
| sub_yspeed | 0x7C | player_sub_yspeed |
| yspeed | 0x7D | player_yspeed |
| on_screen_pos_x | 0x7E | (sin macro explícito) |
| on_screen_pos_y | 0x80 | player_on_screen_pos_y |
| timer_pipe_warping | 0x88 | player_timer_pipe_warping |
| pipe_action | 0x89 | player_pipe_action |
| collision_var8a | 0x8A | player_collision_var8a |
| collision_var8b | 0x8B | player_collision_var8b |
| collision_var8c | 0x8C | player_collision_var8c |
| ypos_in_block | 0x90 | player_ypos_in_block |
| vdir_push_out_of_block | 0x91 | player_vdir_push_out_of_block |
| xpos_in_block | 0x92 | player_xpos_in_block |
| hdir_block_touched | 0x93 | player_hdir_block_touched |
| xpos | 0x94 | player_xpos |
| ypos | 0x96 | player_ypos |
| current_xpos | 0xD1 | player_current_xpos |
| current_ypos | 0xD3 | player_current_ypos |
| number_of_tiles_to_update | 0xD84 | player_number_of_tiles_to_update |
| current_character | 0xDB3 | player_current_character |
| current_life_count | 0xDBE | player_current_life_count |
| current_coin_count | 0xDBF | player_current_coin_count |
| current_item_box | 0xDC2 | player_current_item_box |
| overworld_xspeed | 0xDCF | player_overworld_xspeed |
| overworld_yspeed | 0xDD1 | player_overworld_yspeed |
| current_characterx4 | 0xDD6 | player_current_characterx4 |
| mario_score_lo | 0xF34 | player_mario_score_lo |
| mario_score_mid | 0xF35 | player_mario_score_mid |
| mario_score_hi | 0xF36 | player_mario_score_hi |
| luigi_score_lo | 0xF37 | player_luigi_score_lo |
| luigi_score_mid | 0xF38 | player_luigi_score_mid |
| luigi_score_hi | 0xF39 | player_luigi_score_hi |
| mario_bonus_stars | 0xF48 | player_mario_bonus_stars |
| luigi_bonus_stars | 0xF49 | player_luigi_bonus_stars |
| overworld_sub_ypos | 0x13D7 | player_overworld_sub_ypos |
| sub_xpos | 0x13DA | player_sub_xpos |
| walking_frame | 0x13DB | player_walking_frame |
| sub_ypos | 0x13DC | player_sub_ypos |
| turning_around_flag | 0x13DD | player_turning_around_flag |
| override_walking_frames | 0x13DE | player_override_walking_frames |
| cape_image | 0x13DF | (verificar) |
| current_pose | 0x13E0 | player_current_pose |
| slope_player_is_on1 | 0x13E1 | player_slope_player_is_on1 |
| spinjump_fireball_timer | 0x13E2 | player_spinjump_fireball_timer |
| wall_walk_status | 0x13E3 | player_wall_walk_status |
| pmeter | 0x13E4 | player_pmeter |
| anim_speed_index | 0x13E5 | player_anim_speed_index |
| cape_hitbox_x | 0x13E9 | player_cape_hitbox_x |
| cape_hitbox_y | 0x13EB | player_cape_hitbox_y |
| sliding_on_ground | 0x13ED | player_sliding_on_ground |
| slope_player_is_on2 | 0x13EE | player_slope_player_is_on2 |
| on_ground_flag | 0x13EF | player_on_ground_flag |
| facing_direction_on_net_door | 0x13F0 | player_facing_direction_on_net_door |
| current_layer_priority | 0x13F9 | player_current_layer_priority |
| can_jump_out_of_water | 0x13FA | player_can_jump_out_of_water |
| freeze_player_flag | 0x13FB | player_freeze_player_flag |
| facing_directionx2 | 0x13FF | player_facing_directionx2 |
| cape_flying_phase | 0x1407 | player_cape_flying_phase |
| cape_glide_index | 0x1408 | player_cape_glide_index |
| furthest_cape_dive_stage | 0x1409 | player_furthest_cape_dive_stage |
| spin_jump_flag | 0x140D | player_spin_jump_flag |
| relative_position_needed_to_scroll_screen | 0x142A | player_relative_position_needed_to_scroll_screen |
| carrying_something_flag1 | 0x1470 | player_carrying_something_flag1 |
| carrying_something_flag2 | 0x148F | player_carrying_something_flag2 |
| anim_timer | 0x1496 | player_anim_timer |
| on_tilting_platform_xpos | 0x1436 | player_on_tilting_platform_xpos |
| on_tilting_platform_ypos | 0x1438 | player_on_tilting_platform_ypos |
| disable_object_interaction_flag | 0x185C | player_disable_object_interaction_flag |
| riding_yoshi_flag | 0x187A | player_riding_yoshi_flag |
| relative_yposition_during_screen_shake | 0x188B | player_relative_yposition_during_screen_shake |
| star_kill_count | 0x18D2 | player_star_kill_count |

### Segundo problema: inject_p.py reemplazó player. → p-> dentro de las 14 funciones de estado
Esto es CORRECTO en sí porque `p = &player`, pero hay que verificar que el reemplazo
no haya capturado cosas indebidas (ej. variables locales que empiecen con "player").

---

## ESTRATEGIA DE SOLUCIÓN

**Opción más segura y gradual (cumple Regla de Oro):**
Revertir `player.h` a proxies de g_ram (como estaba ANTES), y revertir el `p->` de inject_p.py.
Conservar SOLO el cambio sintáctico `player.var()` → `player.var` (que ya funcionaba perfecto).
Esto restaura el juego al 100% y nos da tiempo para planificar la desconexión de g_ram correctamente.

**Para desconectar g_ram en el futuro:** Hay que redirigir TODOS los macros `player_xxx` en
`variables.h` para que apunten a `player.xxx` en vez de a `g_ram`. Eso requiere un análisis
archivo por archivo para asegurar que no hay lecturas/escrituras a g_ram con offsets numéricos.

---

## ARCHIVOS A ANALIZAR (para buscar usos de macros player_xxx y accesos directos a g_ram)

### Archivos de lógica del juego (PRIORIDAD ALTA)
- [ ] `variables.h` — Definiciones de macros. Punto central del problema.
- [ ] `smw_00.cpp` — Estados del jugador, dibujado, game loop principal. **inject_p.py actuó aquí.**
- [ ] `smw_01.cpp` — Física del jugador, colisiones con terreno, movimiento.
- [ ] `smw_02.cpp` — Sprites normales: colisiones jugador-enemigo, interacción.
- [ ] `smw_03.cpp` — Sprites extendidos, sprites de cluster, sprites menores.
- [ ] `smw_04.cpp` — Procesamiento de bloques, interacción jugador-bloque.
- [ ] `smw_05.cpp` — Overworld, mapa del mundo.
- [ ] `smw_07.cpp` — Funciones misceláneas.
- [ ] `smw_0c.cpp` — Más lógica de sprites y efectos.
- [ ] `smw_0d.cpp` — Más lógica de sprites extendidos.

### Archivos de soporte
- [ ] `lm.cpp` — Lunar Magic patches. USA macros player_xpos/player_ypos directamente.
- [ ] `common_rtl.cpp` — Runtime library. Funciones de bajo nivel.
- [ ] `main.cpp` — Inicialización, loop principal SDL.
- [ ] `smw_rtl.cpp` — Runtime SMW-específico.
- [ ] `smw_cpu_infra.cpp` — Infraestructura de CPU, bug fixes.
- [ ] `funcs.h` — Declaraciones de funciones. Verificar firmas actualizadas.
- [ ] `types.h` — Verificar typedef FuncPlayer.

---

## ANÁLISIS DETALLADO POR ARCHIVO

### variables.h
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_00.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_01.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_02.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_03.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_04.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_05.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_07.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_0c.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_0d.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### lm.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados (ya identificados):
- Línea ~1895-1899: Escribe `player_xpos` y `player_ypos` (macros → g_ram). Estos valores NUNCA llegan a `player.xpos`.
- Línea ~2214-2216: Escribe `player_xpos` y `player_ypos` directamente a g_ram.
- Línea ~2338-2339: Lee `player_xpos` y `player_ypos` desde g_ram para posicionar sprites de humo.
- Línea ~2373-2374: Lee `player_xpos` y `player_ypos` desde g_ram para posicionar sprites de humo.
- Línea ~562: Lee `player_ypos` desde g_ram.

### common_rtl.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### main.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_rtl.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### smw_cpu_infra.cpp
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### funcs.h
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)

### types.h
**Estado: [ ] POR ANALIZAR**
Problemas encontrados:
- (pendiente)


