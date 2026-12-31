# Informe de Implementación — Subsistemas de API de Modding (SMW PC Port)

**Proyecto:** SMW PC Port (SMW C++ Port)  
**Rama:** `smw-c++`  
**Fecha:** 30 de diciembre de 2026  
**Autor:** Claude Opus 5.6 (asistente de código)  
**Estado:** COMPLETADO Y VERIFICADO EN TIEMPO DE EJECUCIÓN

---

## Resumen Ejecutivo

Se implementaron y verificaron en runtime los siguientes subsistemas de la API de modding basada en Lua 5.4, sin modificar el código fuente original de SMW (`smw_0*.cpp`):

| Subsistema | Mod de prueba | Tests | Estado |
|------------|---------------|-------|--------|
| 1. `smw.sprite.*` | `mods/sprite_test/` | 42/42 | ✅ PASA |
| 2. `smw.game.*` | `mods/game_test/` | 29/29 | ✅ PASA |
| 3. `smw.prefabs.*` | `mods/prefab_test/` | 15/15 | ✅ PASA |
| 4. `smw.audio.*` extendido | `mods/audio_test/` | 26/26 | ✅ PASA |
| 5. `smw.ui.*` | `mods/ui_test/` | 10/10 | ✅ PASA |
| 6. Evento `key_down` | `mods/key_test/` | 4/4 | ✅ PASA |
| HUD final del jugador | `mods/player_hud/` | — | ✅ FUNCIONA |

Todos los mods cargan correctamente, **0 errores de Lua**, compilación con **0 errores** (MSBuild Release x64).

---

## 1. Subsistema 1 — `smw.sprite.*` (Acceso total a SpriteSlot)

### Archivos modificados
- `src/lua_script_engine.cpp` (nueva tabla `smw.sprite` en `RegisterApi()`)

### Funciones expuestas a Lua
| Función | Descripción |
|---------|-------------|
| `smw.sprite.get(slot)` | Tabla completa con todos los campos de `SpriteSlot` (44 campos: `spriteid`, `yspeed`, `xspeed`, `table00c2`, `ypos_lo/xpos_lo`, `ypos_hi/xpos_hi`, `sub_ypos/sub_xpos`, `current_status`/`status`, `table1504`…`table164a`, `property_bits1656/1662/166e/167a/1686`, `yoffscreen_flag`, `table187b`, `property_bits190f`, y los combinados `x`/`y` como `uint16`) |
| `smw.sprite.set(slot, key, val)` | Modifica cualquier campo por nombre. Soporta alias `status`/`current_status`, `bits16xx`/property bits, y `x`/`y`. Devuelve `boolean` |
| `smw.sprite.x(slot)` / `set_x(slot, val)` | Posición X combinada (`uint16`) |
| `smw.sprite.y(slot)` / `set_y(slot, val)` | Posición Y combinada (`uint16`) |
| `smw.sprite.xspeed(slot)` / `set_xspeed(slot, val)` | Velocidad X (`int8`) |
| `smw.sprite.yspeed(slot)` / `set_yspeed(slot, val)` | Velocidad Y (`int8`) |
| `smw.sprite.status(slot)` / `set_status(slot, val)` | Estado del sprite (0=vacío, 8=normal, 9=aturdido, 10=kicked) |
| `smw.sprite.spriteid(slot)` / `set_spriteid(slot, id)` | ID de tipo de sprite |
| `smw.sprite.property(slot, "bits1662")` / `set_property(slot, "bits1662", val)` | Bits de propiedad del sprite |
| `smw.sprite.spawn(sprite_id, x, y)` → `slot` | Usa `SpritePool::AllocateSlot` + `InitializeNormalSpriteRAMTables` + `AssignEntityForSlot` |
| `smw.sprite.kill(slot)` → `bool` | Pone `status = 0` |
| `smw.sprite.stun(slot)` → `bool` | `status = 9`, `table1540 = 8` (timer de aturdido) |
| `smw.sprite.is_active(slot)` → `bool` | `status != 0` |
| `smw.sprite.list()` → tabla | Tabla de slots activos |

Slots inválidos (negativos o fuera de rango) devuelven `nil`/`false` sin crashear.

### Mod de prueba
`mods/sprite_test/` (`mod.json` + `main.lua`). Resultado: 42 tests, 0 fallos.

---

## 2. Subsistema 2 — `smw.game.*` (Funciones originales de SMW expuestas)

### Archivos modificados
- `src/lua_script_engine.cpp` (implementaciones + registro en `kGameFuncs`)
- Se añadió `#include "game_flags.h"` (ya existía previamente)

### Funciones expuestas (wrappers directos a `smw_0*.cpp`)
| Función | Función original de SMW |
|---------|-------------------------|
| `smw.game.hurt_player()` | `DamagePlayer_Hurt()` |
| `smw.game.kill_player()` | `DamagePlayer_Kill()` |
| `smw.game.check_player_sprite_collision(slot)` | `CheckPlayerToNormalSpriteCollision(k)` |
| `smw.game.stomp_sprite(slot)` | `CheckPlayerToNormalSpriteCollision(k)` |
| `smw.game.check_sprite_sprite_contact(a, b)` | `Hitbox::Intersects` vía `GetSpriteClippingA/B` |
| `smw.game.sprite_gravity(slot)` | `HandleNormalSpriteGravity(k)` |
| `smw.game.sprite_level_collision(slot)` | `HandleNormalSpriteLevelCollision(k)` |
| `smw.game.sprite_check_floor(slot)` | `CheckNormalSpriteLevelColl_Floor(k)` |
| `smw.game.sprite_check_ceiling(slot)` | `CheckNormalSpriteLevelColl_Ceiling(k)` |
| `smw.game.sprite_update_x(slot)` | `UpdateNormalSpritePosition_X(k)` |
| `smw.game.sprite_update_y(slot)` | `UpdateNormalSpritePosition_Y(k)` |
| `smw.game.sprite_change_direction(slot)` | `ChangeNormalSpriteDirection(k)` |
| `smw.game.sprite_flip_direction(slot)` | `ChangeNormalSpriteDirection_FlipXSpeedAndDirection(k)` |
| `smw.game.timer_star_power()` / `set_timer_star_power(v)` | `timers.star_power()` |
| `smw.game.timer_player_hurt()` / `set_timer_player_hurt(v)` | `timers.player_hurt()` |
| `smw.game.timer_end_level()` / `set_timer_end_level(v)` | `timers.end_level()` |
| `smw.game.sprites_locked()` / `set_sprites_locked(v)` | `game_flags.sprites_locked()` |
| `smw.game.pause()` / `set_pause(v)` | `game_flags.pause()` |
| `smw.game.consecutive_enemies_stomped()` / `set_consecutive_enemies_stomped(v)` | `counters.consecutive_enemies_stomped()` |

Slots inválidos devuelven 0/`false` sin crashear.

### Mod de prueba
`mods/game_test/` (`mod.json` + `main.lua`). Resultado: 29 tests, 0 fallos.

---

## 3. Subsistema 3 — `smw.prefabs.*` (Prefabs basados en sprites vanilla)

### Archivos modificados
- `src/lua_script_engine.cpp` (nueva tabla `smw.prefabs`, struct `PrefabDef`, mapa `g_prefabs`)

### Funciones expuestas
| Función | Descripción |
|---------|-------------|
| `smw.prefabs.define_vanilla(name, {sprite_id, components[], behaviors[]})` → `bool` | Define un prefab basado en sprite vanilla. `sprite_id` acepta número o nombre (`"green_koopa"`). Auto-mapea comportamientos por rango de `sprite_id` si no se especifican explícitamente |
| `smw.prefabs.spawn_vanilla(name, x, y)` → `slot` | Spawnea el sprite vanilla (slot real en `g_sprite_slots`, sin tope fijo de 12/64/255) y aplica comportamientos del prefab |
| `smw.prefabs.list()` → tabla | Lista nombres de prefabs definidos |
| `smw.prefabs.get(name)` → tabla | Devuelve `{ sprite_id, behaviors, components }` o `nil` si no existe |

### Auto-mapeo de comportamientos por rango de `sprite_id`
| Rango | Comportamientos auto-asignados |
|-------|-------------------------------|
| `0x00`–`0x03` (Koopas sin caparazón) | `gravity`, `walk_patrol`, `turn_on_wall`, `turn_on_ledge` |
| `0x04`–`0x07` (Caparazones) | `shell_killable`, `carryable` |
| `0x08`–`0x3F` (Enemigos terrestres) | `gravity`, `solid_terrain`, `stompable`, `hurts_player`, `star_killable`, `fireball_killable`, `shell_killable` |

### Mod de prueba
`mods/prefab_test/` (`mod.json` + `main.lua`). Resultado: 15 tests, 0 fallos.

---

## 4. Subsistema 4 — `smw.audio.*` extendido (Audio moderno)

### Archivos modificados
- `src/sdl_audio_backend.h` (nuevos structs `AudioSource`, `OneShotVoice`, métodos públicos)
- `src/sdl_audio_backend.cpp` (implementaciones y mezcla con atenuación)
- `src/lua_script_engine.cpp` (nuevas funciones en `kAudioFuncs`)

### Nuevas estructuras internas (`SdlAudioBackend`)
| Estructura | Campos |
|------------|--------|
| `AudioSource` | `id`, `clip_name`, `volume` (0.0–1.0), `loop`, `playing`, `pos`, `attached_entity`, `x`, `y` |
| `OneShotVoice` | `clip`, `pos`, `volume`, `x`, `y` |

### Funciones Lua expuestas (`smw.audio.*`)
| Función | Descripción |
|---------|-------------|
| `smw.audio.load_clip(nombre, ruta)` → `bool` | Carga un WAV con nombre arbitrario (usado por `AudioSource`) |
| `smw.audio.create_source()` → `id` | Crea una fuente de audio, devuelve su ID numérico |
| `smw.audio.source_set_clip(id, nombre)` → `bool` | Asigna un clip cargado a la fuente |
| `smw.audio.source_play(id)` → `bool` | Inicia reproducción de la fuente |
| `smw.audio.source_stop(id)` → `bool` | Detiene la fuente |
| `smw.audio.source_set_volume(id, 0.0–1.0)` → `bool` | Volumen de la fuente |
| `smw.audio.source_set_loop(id, true/false)` → `bool` | Bucle infinito |
| `smw.audio.source_attach(id, entity_id)` → `bool` | Adjunta la fuente a una entidad dinámica (se sigue su posición). `-1` = desasociar |
| `smw.audio.source_detach(id)` → `bool` | Desasocia la fuente de cualquier entidad |
| `smw.audio.source_set_position(id, x, y)` → `bool` | Posición en el mundo (cuando no está adjunta) |
| `smw.audio.source_play_one_shot(id, nombre)` → `bool` | Reproduce un one-shot superpuesto (no interrumpe la fuente) |
| `smw.audio.listener_set(x, y)` | Posición del oyente en el mundo |
| `smw.audio.listener_get()` → `x, y` | Posición actual del oyente |
| `smw.audio.listener_follow_player(bool)` | Si es `true`, el oyente sigue al jugador cada frame |

### Mezcla
- Las fuentes de audio se mezclan en `MixIntoBuffer()` con **atenuación por distancia** al oyente (`volumen = fuente.volumen × atenuación(distancia/500px) × sfx_volumen`).
- Los one-shots son efímeros: se eliminan automáticamente al terminar.
- Todo protegido por `std::mutex`. Funciones preexistentes (`load_sfx`, `load_music`, `play_sfx`, `play_music`, `stop_music`, `set_sfx_volume`, `set_music_volume`, `pause_music`, `resume_music`) se mantienen sin cambios.

### Mod de prueba
`mods/audio_test/` (`mod.json`, `main.lua`, `audio/beep.wav` generado). Resultado: 26 tests, 0 fallos.

---

## 5. Subsistema 5 — `smw.ui.*` (Elementos de HUD/UI sobre el juego)

### Archivos modificados
- `src/lua_script_engine.cpp` (struct `UIElement`, mapa `g_ui_elements`, funciones `Lua_UI*`, `RenderUIElements()`, y modificación de `RenderOverlay()`)

### Funciones expuestas
| Función | Descripción |
|---------|-------------|
| `smw.ui.text(id, texto, x, y, r, g, b)` → `id` | Dibuja texto. `id <= 0` auto-asigna |
| `smw.ui.rect(id, x, y, w, h, r, g, b, a)` → `id` | Dibuja rectángulo relleno |
| `smw.ui.image(id, textura, x, y, w, h, a)` → `id` | Dibuja una textura PNG cargada con `smw.gfx.load_png` |
| `smw.ui.remove(id)` → `bool` | Elimina un elemento por ID |
| `smw.ui.clear()` | Elimina todos los elementos |

### Renderizado
Los elementos se dibujan en `RenderOverlay()` **cada frame encima del buffer de juego** (coordenadas lógicas SMW escaladas por `render_scale`). `id` explícito permite actualizar un elemento existente (útil para HUDs que cambian cada frame, como el del jugador).

### Mod de prueba
`mods/ui_test/` (`mod.json`, `main.lua`, `gfx/shell_tex.png`). Resultado: 10 tests, 0 fallos.

---

## 6. Subsistema 6 — Evento `key_down` (Input de teclado desde Lua)

### Archivos modificados
- `src/lua_script_engine.h` (declaraciones `SetKeyState` / `IsKeyDown`)
- `src/lua_script_engine.cpp` (set de scancodes `g_keys_down`, `Lua_InputKeyDown`, `SetKeyState`/`IsKeyDown` implementados)
- `src/main.cpp` (hook en `SDL_KEYDOWN` / `SDL_KEYUP`)

### Funciones Lua expuestas
| Función | Descripción |
|---------|-------------|
| `smw.input.key_down(scancode)` → `bool` | Consulta si una tecla está presionada ahora |
| `smw.on("key_down", function(scancode) ... end)` | Evento emitido al presionar cualquier tecla (pasa el scancode) |

### Implementación C++
- `LuaScriptEngine::SetKeyState(uint16 scancode, bool down)`: añade/quita el scancode de `g_keys_down`; si se presiona (`down == true`) y era nuevo, emite el evento Lua `"key_down"` con el scancode.
- `LuaScriptEngine::IsKeyDown(uint16 scancode)`: consulta el set.
- `main.cpp` llama a `SetKeyState(scancode, true/false)` en `SDL_KEYDOWN`/`SDL_KEYUP`.

### Mod de prueba
`mods/key_test/` (`mod.json` + `main.lua`). Resultado: 4 tests, 0 fallos.

---

## 7. Mod final — `player_hud` (HUD en pantalla del jugador)

### Archivo
- `mods/player_hud/` (`mod.json` + `main.lua`)

### Qué hace
Dibuja cada frame (evento `frame_update`) un HUD con las 10 variables del jugador, leídas de `smw.player.get()`:

```
PWR:<power_up> STATE:<state> X:<xpos> Y:<ypos> XVS:<xspeed> YVS:<yspeed> FAC:<facing> LIVES:<lives> COINS:<coins> YOSHI:<riding_yoshi>
```

Campos mapeados:
- `power_up` → `current_power_up` (legado 0x19)
- `state` → `current_state` (legado 0x71)
- `xpos` → `x` (legado 0x94/0xD1)
- `ypos` → `y` (legado 0x96/0xD3)
- `xspeed` → `xspeed` (legado 0x7B)
- `yspeed` → `yspeed` (legado 0x7D)
- `facing` → `facing` (legado 0x76)
- `lives` → `lives` (legado 0xDBE)
- `coins` → `coins` (legado 0xDBF)
- `riding_yoshi` → `is_on_yoshi` (legado 0x187A)

Se usa `smw.ui.text(id, texto, 4, 4, 255, 255, 255)` con `id` fijo para actualizar el mismo elemento cada frame sin crear nuevos.

---

## 8. Corrección de bug durante la implementación

### Problema
El mod preexistente `mods/collision_demo/main.lua` hace:

```lua
smw.entities.set(slot, "vx", 1.5)   -- 1.5 es un float
```

Esto provocaba: `bad argument #3 to 'set' (number has no integer representation)` porque `Lua_EntitiesSet`, `Lua_SpriteSet` y `SpriteSlotSetField` usaban `luaL_checkinteger`, que en **Lua 5.4 rechaza números con parte fraccionaria**.

### Corrección
Se cambiaron los setters para leer el valor con `luaL_checknumber` (acepta `int` y `float`):
- `Lua_SpriteSet` / `SpriteSlotSetField` (tabla `smw.sprite.*`)
- Rama de slots legacy de `Lua_EntitiesSet` (tabla `smw.entities.*`)

### Verificación post-fix
`collision_demo` carga y funciona correctamente; 0 errores de Lua en el log de ejecución.

---

## 9. Archivos creados y modificados

### C++ (código del motor)
| Archivo | Cambio |
|---------|--------|
| `src/lua_script_engine.cpp` | Tablas `smw.sprite`, `smw.game`, `smw.prefabs`, `smw.audio` extendido, `smw.ui.*`, `smw.input.key_down`, `SetKeyState`/`IsKeyDown`, `RenderUIElements()`, `RenderOverlay()` modificado |
| `src/lua_script_engine.h` | Declaraciones `SetKeyState` / `IsKeyDown` |
| `src/sdl_audio_backend.h` | Structs `AudioSource`, `OneShotVoice`, métodos públicos (clips nombrados, fuentes, one-shots, oyente) |
| `src/sdl_audio_backend.cpp` | Implementaciones de audio moderno y mezcla con atenuación |
| `src/main.cpp` | Hook `SDL_KEYDOWN`/`SDL_KEYUP` → `SetKeyState` |

### Mods nuevos (en `mods/`)
| Mod | Archivos |
|-----|----------|
| `sprite_test` | `mod.json`, `main.lua` |
| `game_test` | `mod.json`, `main.lua` |
| `prefab_test` | `mod.json`, `main.lua` |
| `audio_test` | `mod.json`, `main.lua`, `audio/beep.wav` |
| `ui_test` | `mod.json`, `main.lua`, `gfx/shell_tex.png` |
| `key_test` | `mod.json`, `main.lua` |
| `player_hud` | `mod.json`, `main.lua` |

### Configuración
- `mods/mods_config.json` — se agregaron los 7 nuevos mods a la lista `"enabled"`.

### Documentación
- `mods/MODDING_GUIDE.md` — actualizado (ver sección 10).
- `docs/IMPLEMENTACION_SUBSISTEMAS_SMW.md` — este informe.

---

## 10. Resultados de verificación en runtime

Ejecución de `build/bin-x64-Release/smw.exe` durante ~8 segundos con todos los mods habilitados:

```
[sprite_test] 42 tests, 0 failures — TODAS LAS PRUEBAS PASARON
[game_test]   29 tests, 0 failures — TODAS LAS PRUEBAS PASARON
[prefab_test] 15 tests, 0 failures — TODAS LAS PRUEBAS PASARON
[audio_test]  26 tests, 0 failures — TODAS LAS PRUEBAS PASARON
[ui_test]     10 tests, 0 failures — TODAS LAS PRUEBAS PASARON
[key_test]    4 tests, 0 failures — TODAS LAS PRUEBAS PASARON
[player_hud]  HUD de jugador activo
```

- `[Lua ERROR]`: **0**
- Mods cargados: **7 de 7** (además de los preexistentes `vanilla_koopa_spawner`, `animation_demo`, `collision_demo`, `shell_demo`)
- Compilación MSBuild Release x64: **0 errores** (solo warnings preexistentes del código original de SMW)

---

## Notas de arquitectura

- El código fuente original de SMW (`smw_00.cpp`…`smw_05.cpp`, `smw_07.cpp`, `smw_0c.cpp`, `smw_0d.cpp`) **no se modifica**. Se expone como API desde Lua.
- Los slots de sprite usan `SpritePool` con `std::vector` dinámico (sin tope fijo de 12/64/255).
- Las entidades dinámicas (`ScriptedEntity`) toman un slot real en `g_sprite_slots` vía `SpritePool::AllocateSlot(true)`, evitando que los allocators vanilla les roben el slot.
- `smw.ui.*` y `key_down` se integran en el bucle principal existente (`overlay_render` y `SDL_KEYDOWN`/`SDL_KEYUP`) sin alterar el flujo del juego vanilla.
