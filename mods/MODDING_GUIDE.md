# Guía de creación de mods (Lua 5.4 + Entidades Dinámicas + MenuEngine + PNG + WAV)

## Dónde van los mods y los resource packs

En la carpeta del ejecutable (`build/bin-x64-Release/`):

```text
smw.exe
mods/                    # Mods con scripts Lua 5.4, texturas y sonidos
  mods_config.json       # Lista centralizada de mods habilitados ("enabled": [...])
  mi_mod/
    mod.json             # Manifiesto (id, name, version, author, priority, script)
    main.lua             # Script Lua 5.4 opcional
    gfx/
      mi_sprite.png      # Textura libre cargable con smw.gfx.load_png()
      sprite_0e.png      # Auto-override para sprite ID 0x0E (2 dígitos hex)
    audio/
      sfx_ch1_02.wav     # Reemplaza SFX canal 1, ID 0x02
      sfx_ch2_01.wav     # Reemplaza SFX canal 2, ID 0x01
      sfx_ch3_04.wav     # Reemplaza SFX canal 3, ID 0x04
      music_01.wav       # Reemplaza música ID 0x01 (en bucle)
resourcepacks/           # Paquetes de recursos en capas
  resourcepacks.json     # Orden de capas (bottom -> top)
  mods/<mod_id>/         # Resource packs específicos de un mod
```

> Cualquier sonido o sprite sin archivo de reemplazo sigue usando automáticamente los recursos originales (SPC700 / `smw_assets.dat`).

---

## Activación de mods (`mods_config.json`)

El estado habilitado/deshabilitado **ya no va en `mod.json`**. Se guarda centralmente en `mods/mods_config.json` (y se gestiona también desde `File Select → MODS` dentro del juego):

```json
{
  "enabled": [
    "intro_demo",
    "koopa_spawner",
    "mods_menu"
  ]
}
```

### Ejemplo de `mod.json`

```json
{
  "id": "mi_mod",
  "name": "Mi Mod",
  "version": "1.0.0",
  "author": "Tu Nombre",
  "priority": 10,
  "script": "main.lua"
}
```

### Orden de prioridad (capas)
De menor a mayor (las capas superiores sobrescriben a las inferiores por archivo):
1. **Vanilla** (`smw_assets.dat` + emulador `SPC700`).
2. `resourcepacks/<pack>/` (según `"order"` en `resourcepacks.json`).
3. `resourcepacks/mods/<mod_id>/`.
4. `mods/<mod_id>/` (ordenados por `priority` ascendente en `mod.json`).

---

## Constantes legibles (adiós a `0x05` / `0x01`)

El motor expone tablas con nombres legibles y las funciones aceptan **nombre, tabla o número**:

- `smw.sfx` — ej. `smw.audio.play_sfx("jump")`, `"stomp"`, `"kick"`, `"coin_alt"`, `"powerup"`, `"one_up"`, `"pause"`, `"menu_move"`, `"menu_confirm"`, `"menu_back"`.
- `smw.music` — ej. `smw.audio.play_music("overworld")`, `"athletic"`, `"underground"`, `"underwater"`, `"castle"`, `"ghost_house"`, `"starman"`, `"bowser"`, `"stop"`.
- `smw.sprites` — ej. `smw.entities.spawn_vanilla("red_koopa", x, y)`, `"green_koopa"`, `"goomba"`, `"bob_omb"`, `"yoshi"`, `"mushroom"`, `"fire_flower"`, `"feather"`, `"star"`.
- `smw.behaviors` — flags individuales y presets:
  - Individuales: `"gravity"`, `"solid_terrain"`, `"walk_patrol"`, `"turn_on_wall"`, `"turn_on_ledge"`, `"stompable"`, `"hurts_player"`, `"star_killable"`, `"fireball_killable"`, `"shell_killable"`.
  - Presets: `"enemy_ground"`, `"enemy_ledge"`, `"enemy_flying"`, `"shell_vanilla"`, `"all"`.
- `smw.powerups` — `"small"`, `"big"`, `"super"`, `"cape"`, `"fire"`.
- `smw.game_mode` — `"title_screen"`, `"file_select"`, `"overworld"`, `"in_level"`, etc.
- `smw.buttons` — `"b"`, `"y"`, `"select"`, `"start"`, `"up"`, `"down"`, `"left"`, `"right"`, `"a"`, `"x"`, `"l"`, `"r"`.

---

## API Lua disponible (`smw.*`)

### General y Eventos
- `smw.log(mensaje)`
- `smw.get_frame()` → número de frame
- `smw.get_game_mode()` → ID numérico de `GameMode`
- `smw.get_loaded_mods()` → lista de mods cargados actualmente
- `smw.on(evento, fn)` — eventos disponibles:
  - `"frame_update"` `()`
  - `"level_load"` `()`
  - `"level_complete"` `(exit_action)`
  - `"player_jump"` `(is_spin_jump)`
  - `"player_hurt"` `(powerup_before)`
  - `"player_death"` `()`
  - `"sprite_init"` `(slot, sprite_id)`
  - `"sprite_clear"` `(slot, sprite_id)`
  - `"enemy_stomp"` `(slot, sprite_id)`
  - `"item_collected"` `(slot, sprite_id)`
  - `"mouse_down"` `(x, y, button)` — coords lógicas SMW (`0..255`, `0..223`), `1`=izq, `2`=medio, `3`=der
  - `"key_down"` `(scancode)` — se dispara al presionar cualquier tecla (scancode SDL)
  - `"scene_update"` `(inputs_bitmask)` — verifica `smw.scene.get_name()` si hay varios mods con escenas
  - `"scene_render"` `(width, height)`
  - `"overlay_render"` `(width, height)`

### Gestión de mods (`smw.mods.*`)
- `smw.mods.list()` → todos los mods descubiertos (`id`, `name`, `version`, `author`, `priority`, `enabled`, `loaded`)
- `smw.mods.is_enabled(id)` → `bool`
- `smw.mods.set_enabled(id, bool)` → guarda en `mods/mods_config.json`
- `smw.mods.reload()` → programa recarga segura al siguiente frame
- `smw.mods.is_reloading()` → `true` durante una recarga en caliente (útil para que intros de arranque no se repitan)

### Motor de menú nativo (`smw.menu.*`)
Renderiza **directamente en el tilemap de Capa 3 (`VRAM 0x5000`) de `File Select`**. Mantiene intactos el logo, el marco, el fondo, la música, la fuente 8x8 y el cursor parpadeante `0x3D2E` originales:
- `smw.menu.register_option(id, label, on_select)` — añade una opción debajo de `ERASE DATA`.
- `smw.menu.open_submenu(items, on_save [, on_cancel])` — abre un submenú con scroll automático (4 filas visibles) y botones fijos `SAVE` / `CANCEL`:
  - `items`: tabla de `{ id = "foo", label = "FOO", value = true/false }` (`ON` en amarillo, `OFF` en blanco).
  - `on_save(saved_items)`: se llama solo al elegir `SAVE`.
  - `on_cancel()`: opcional, se llama al elegir `CANCEL` o pulsar `X`/`Y`.
- `smw.menu.close_submenu()`
- `smw.menu.is_submenu_active()` → `bool`

### Sprites vanilla (`smw.sprite.*`)
Acceso total a cada campo de `SpriteSlot` (estructura interna de SMW, sin tope fijo de 12/64/255 slots gracias a `SpritePool` dinámico).
- `smw.sprite.get(slot)` → tabla con **todos** los campos de `SpriteSlot` (`spriteid`, `yspeed`, `xspeed`, `table00c2`, `ypos_lo/xpos_lo`, `ypos_hi/xpos_hi`, `sub_ypos/sub_xpos`, `current_status`/`status`, `table1504`…`table164a`, `property_bits1656/1662/166e/167a/1686`, `yoffscreen_flag`, `table187b`, `property_bits190f`, y los combinados `x`/`y` como `uint16`)
- `smw.sprite.set(slot, key, val)` → `bool`. Modifica cualquier campo por nombre. Soporta alias `status`/`current_status`, `bits16xx`/property bits, y `x`/`y`. Los slots inválidos devuelven `false`.
- `smw.sprite.x(slot)` / `set_x(slot, val)` — posición X combinada (`uint16`)
- `smw.sprite.y(slot)` / `set_y(slot, val)` — posición Y combinada (`uint16`)
- `smw.sprite.xspeed(slot)` / `set_xspeed(slot, val)` — velocidad X (`int8`)
- `smw.sprite.yspeed(slot)` / `set_yspeed(slot, val)` — velocidad Y (`int8`)
- `smw.sprite.status(slot)` / `set_status(slot, val)` — estado del sprite (0=vacío, 8=normal, 9=aturdido, 10=kicked)
- `smw.sprite.spriteid(slot)` / `set_spriteid(slot, id)` — ID de tipo de sprite
- `smw.sprite.property(slot, "bits1662")` / `set_property(slot, "bits1662", val)` — bits de propiedad del sprite
- `smw.sprite.spawn(sprite_id, x, y)` → `slot` — usa `SpritePool::AllocateSlot` + `InitializeNormalSpriteRAMTables` + `AssignEntityForSlot`
- `smw.sprite.kill(slot)` → `bool` — `status = 0`
- `smw.sprite.stun(slot)` → `bool` — `status = 9`, timer de aturdido 8 frames
- `smw.sprite.is_active(slot)` → `bool` — `status != 0`
- `smw.sprite.list()` → tabla de slots activos

### Funciones originales de SMW (`smw.game.*`)
Wrappers directos a funciones de `smw_0*.cpp`. El código fuente original de SMW **no se modifica**; se expone tal cual desde Lua.
- `smw.game.hurt_player()` → `DamagePlayer_Hurt()`
- `smw.game.kill_player()` → `DamagePlayer_Kill()`
- `smw.game.check_player_sprite_collision(slot)` → `CheckPlayerToNormalSpriteCollision(k)`
- `smw.game.stomp_sprite(slot)` → lógica de stomp
- `smw.game.check_sprite_sprite_contact(a, b)` → `Hitbox::Intersects` vía clipping A/B
- `smw.game.sprite_gravity(slot)` → `HandleNormalSpriteGravity(k)`
- `smw.game.sprite_level_collision(slot)` → `HandleNormalSpriteLevelCollision(k)`
- `smw.game.sprite_check_floor(slot)` → `CheckNormalSpriteLevelColl_Floor(k)`
- `smw.game.sprite_check_ceiling(slot)` → `CheckNormalSpriteLevelColl_Ceiling(k)`
- `smw.game.sprite_update_x(slot)` → `UpdateNormalSpritePosition_X(k)`
- `smw.game.sprite_update_y(slot)` → `UpdateNormalSpritePosition_Y(k)`
- `smw.game.sprite_change_direction(slot)` → `ChangeNormalSpriteDirection(k)`
- `smw.game.sprite_flip_direction(slot)` → `ChangeNormalSpriteDirection_FlipXSpeedAndDirection(k)`
- `smw.game.timer_star_power()` / `set_timer_star_power(v)` — `timers.star_power()`
- `smw.game.timer_player_hurt()` / `set_timer_player_hurt(v)` — `timers.player_hurt()`
- `smw.game.timer_end_level()` / `set_timer_end_level(v)` — `timers.end_level()`
- `smw.game.sprites_locked()` / `set_sprites_locked(v)` — `game_flags.sprites_locked()`
- `smw.game.pause()` / `set_pause(v)` — `game_flags.pause()`
- `smw.game.consecutive_enemies_stomped()` / `set_consecutive_enemies_stomped(v)` — `counters.consecutive_enemies_stomped()`

Slots inválidos devuelven 0/`false` sin crashear.

### Prefabs vanilla (`smw.prefabs.*`)
Prefabs basados en sprites vanilla con auto-mapeo de comportamientos por rango de `sprite_id`.
- `smw.prefabs.define_vanilla(name, {sprite_id, components[], behaviors[]})` → `bool`
  - `sprite_id`: número (ej. `0x0F`) o nombre (`"goomba"`).
  - `behaviors`: si se omite, se auto-mapea: koopas `0x00`–`0x03` → `gravity+walk_patrol+turn_on_wall+turn_on_ledge`; caparazones `0x04`–`0x07` → `shell_killable+carryable`; enemigos `0x08`–`0x3F` → preset de enemigo terrestre.
- `smw.prefabs.spawn_vanilla(name, x, y)` → `slot` — spawnea el sprite vanilla con slot real y aplica comportamientos del prefab
- `smw.prefabs.list()` → tabla de nombres de prefabs definidos
- `smw.prefabs.get(name)` → `{ sprite_id, behaviors, components }` o `nil`

### Audio moderno (`smw.audio.*`)
Extensión con `AudioClip`, `AudioSource` y `AudioListener`. Los archivos WAV se cargan desde `mods/<mod>/audio/`.
- `smw.audio.load_clip(nombre, ruta)` → `bool` — carga un WAV con nombre arbitrario
- `smw.audio.create_source()` → `id` — crea una fuente de audio
- `smw.audio.source_set_clip(id, nombre)` → `bool`
- `smw.audio.source_play(id)` → `bool`
- `smw.audio.source_stop(id)` → `bool`
- `smw.audio.source_set_volume(id, 0.0–1.0)` → `bool`
- `smw.audio.source_set_loop(id, true/false)` → `bool`
- `smw.audio.source_attach(id, entity_id)` → `bool` — adjunta a una entidad dinámica (`-1` = desasociar)
- `smw.audio.source_detach(id)` → `bool`
- `smw.audio.source_set_position(id, x, y)` → `bool` — posición en el mundo (si no está adjunta)
- `smw.audio.source_play_one_shot(id, nombre)` → `bool` — one-shot superpuesto
- `smw.audio.listener_set(x, y)` — posición del oyente
- `smw.audio.listener_get()` → `x, y`
- `smw.audio.listener_follow_player(bool)` — el oyente sigue al jugador cada frame
- **Preexistentes (sin cambios):** `load_sfx(ch, id, ruta)`, `load_music(id, ruta)`, `play_sfx(nombre_o_ch, id)`, `play_music(nombre_o_id)`, `stop_music()`, `set_sfx_volume(ch, vol)`, `set_music_volume(vol)`, `pause_music()`, `resume_music()`

Las fuentes se mezclan con **atenuación por distancia** al oyente (500 px de alcance). Los one-shots son efímeros y se eliminan al terminar.

### Elementos de HUD/UI (`smw.ui.*`)
Los elementos se dibujan en `overlay_render` **cada frame encima del buffer de juego** (coordenadas lógicas SMW escaladas por `render_scale`). Un `id` explícito permite actualizar un elemento existente cada frame (útil para HUDs).
- `smw.ui.text(id, texto, x, y, r, g, b)` → `id`
- `smw.ui.rect(id, x, y, w, h, r, g, b, a)` → `id`
- `smw.ui.image(id, textura, x, y, w, h, a)` → `id` — requiere textura cargada con `smw.gfx.load_png`
- `smw.ui.remove(id)` → `bool`
- `smw.ui.clear()`
- `id <= 0` auto-asigna un ID nuevo.

### Entidades dinámicas y vanilla (`smw.entities.*`)
Conviven un **pool dinámico de sprites vanilla (sin tope fijo de 12/64/255)** y una lista `std::vector<Entity*>` ilimitada (`id >= 1000`). Las entidades dinámicas se pausan automáticamente cuando pausas el juego (`START`) o cuando los sprites están bloqueados, manteniéndose visibles en pantalla.
- `smw.entities.register(tipo, def)`:
  - Campos: `width`, `height`, `texture`, `layer`, `use_physics`, `use_gravity`, `gravity`, `behaviors`.
  - Callbacks: `on_init(id, ent)`, `on_update(id, ent)`, `on_draw(id, ent)`, `on_clear(id, ent)`, `on_player_collide(id, ent)`, `on_stomp(id, ent)`, `on_fireball_hit(id, ent)`, `on_shell_hit(id, ent)`.
  - En `on_stomp`, `on_fireball_hit` y `on_shell_hit`, devolver `true` evita que el motor destruya la entidad.
- `smw.entities.spawn(tipo, x, y [, opts])` → `id`
- `smw.entities.spawn_vanilla(sprite_id_o_nombre, x, y [, { persistent, disable_ai, on_update, on_clear }])` → `slot`
- `smw.entities.destroy(id_o_slot)` / `clear_dynamic()` / `get(id_o_slot)` / `set(id_o_slot, campo, valor)`
- `smw.entities.get_prop(id, clave)` / `set_prop(id, clave, numero)`
- **Comportamientos por instancia (dinámicas):**
  - `add_behavior(id, flag_o_tabla)`, `remove_behavior(id, flag_o_tabla)`, `set_behaviors(id, flag_o_tabla)`, `get_behaviors(id)`, `get_effective_behaviors(id)`, `has_behavior(id, flag)`.
- **Overrides por tipo:**
  - Dinámicas: `set_type_behavior(tipo, flag_o_tabla, true/false/nil)`, `clear_type_behavior(tipo)`.
  - Vanilla: `set_type_hooks(sprite_id_o_nombre, { disable_ai, on_update })`, `clear_type_hooks(sprite_id_o_nombre)`.
- **Overrides globales (todas las entidades):**
  - Dinámicas: `set_global_behavior(flag_o_tabla, true/false/nil)`, `clear_global_behavior()`.
  - Vanilla: `set_global_hooks({ disable_ai, on_update })`, `clear_global_hooks()`.
- **Orden de resolución:** base de la entidad → override de tipo → override global.
- `smw.entities.list()`, `dynamic_count()`, `legacy_count()`, `total_count()`

### Componentes per-instance (`smw.component.*`)
Un componente es un paquete de flags de comportamiento (`kBehavior_*`) que se suman a una instancia específica, más callbacks Lua opcionales. Los componentes **no** llaman a funciones originales de SMW desde C++; solo agregan flags que el engine entiende en `UpdateDynamic()` y exponen callbacks que se invocan desde `ScriptedEntity` (Lua).
- `smw.component.register(name, def)` — `def = { behaviors = {"gravity", ...}, on_update = function(id, ent) ... end, ... }`
- `smw.component.list()` → tabla de nombres registrados
- `smw.entities.add_component(id, nombre)` / `remove_component(id, nombre)` / `has_component(id, nombre)` / `get_components(id)`

### Cámara, Nivel, Input, Jugador, Escenas, Gráficos y RAM
- **Cámara:** `smw.camera.get()`, `smw.camera.shake(frames)`
- **Nivel:** `smw.level.get_info()`, `complete(exit_action)`, `get_tile(x, y)`, `is_solid(x, y)`
- **Input:** `smw.input.get()`, `is_down(btn)`, `is_pressed(btn)`, `mouse()`, **`key_down(scancode)`** → `bool`
- **Jugador:** `smw.player.get()`, `set({ ... })`, `hurt()`, `kill()`, `get_power_up()`, `set_power_up(v)`, `get_state()`, `set_state(v)`, `get_x/y/xspeed/yspeed/facing/lives/coins`, `set_x/y/xspeed/yspeed/facing/lives/coins(v)`, `is_on_yoshi()`
- **Escenas:** `smw.scene.start(nombre)`, `stop()`, `is_active()`, `get_name()`, `clear(r,g,b)`, `gradient(...)`, `rect(...)`, `text(...)`, `smw_text(...)`, `smw_tile(...)`, `draw_image(...)`
- **Gráficos:** `smw.gfx.load_png(tex_id, ruta)`, `has_texture(tex_id)`, `texture_size(tex_id)`, `draw(tex_id, x, y [, w, h, layer, flip_x, flip_y, opacity])`
- **Guardado:** `smw.save.save_slot(slot)`, `load_slot(slot)`
- **RAM:** `smw.ram.read_u8(addr)`, `write_u8(addr, val)`, `read_u16(addr)`, `write_u16(addr, val)`

---

## Cómo agregar animaciones a entidades custom

1. Carga cada frame PNG al inicio del mod:
   ```lua
   smw.gfx.load_png("koopa_walk_0", "gfx/koopa_walk_0.png")
   smw.gfx.load_png("koopa_walk_1", "gfx/koopa_walk_1.png")
   ```
2. Guarda un contador (`anim_timer`) y el índice de frame (`anim_frame`) con `set_prop` / `get_prop`, y cambia la textura en `on_update`:
   ```lua
   on_update = function(id, ent)
       local t = (smw.entities.get_prop(id, "anim_timer") or 0) + 1
       if t >= 10 then -- cambia cada 10 frames (~6 fps)
           t = 0
           local f = ((smw.entities.get_prop(id, "anim_frame") or 0) + 1) % 2
           smw.entities.set_prop(id, "anim_frame", f)
           smw.entities.set(id, "texture", f == 0 and "koopa_walk_0" or "koopa_walk_1")
       end
       smw.entities.set_prop(id, "anim_timer", t)
   end
   ```
3. `walk_patrol` actualiza automáticamente `flip_x` según la dirección (`vx < 0`), por lo que no necesitas duplicar los frames hacia la izquierda.
4. *(Alternativa)* Para efectos o capas extra, puedes dibujar manualmente en `on_draw(id, ent)` con `smw.gfx.draw(...)`.

---

## Mods incluidos (todos verificados en runtime)

| Mod | Descripción | Tests |
|-----|-------------|-------|
| `intro/` | Escena inicial con logo PNG y audio WAV; no se repite en recargas en caliente | — |
| `mods_menu/` | Añade la opción **`MODS`** al menú `File Select` usando `MenuEngine` nativo con scroll, `SAVE` y `CANCEL` | — |
| `koopa_spawner/` | Clic izq = Koopa dinámica con todos los comportamientos de SMW; clic der = limpiar | — |
| `vanilla_koopa_spawner/` | Clic izq = Koopa Verde vanilla (`0x04`), clic medio = Koopa Roja (`0x05`), clic der = limpiar | — |
| `animation_demo/` | Koopa con animación automática | — |
| `collision_demo/` | Koopa vanilla con lógica original; caparazón mata enemigos | — |
| `shell_demo/` | Caparazón con máquina de estados vanilla (kick_grace, umbral letal) | — |
| `sprite_test/` | Prueba completa de `smw.sprite.*` | 42/42 ✅ |
| `game_test/` | Prueba completa de `smw.game.*` | 29/29 ✅ |
| `prefab_test/` | Prueba completa de `smw.prefabs.*` | 15/15 ✅ |
| `audio_test/` | Prueba completa de audio moderno (`load_clip`, `create_source`, `source_*`, `listener_*`) | 26/26 ✅ |
| `ui_test/` | Prueba completa de `smw.ui.*` (text, rect, image, remove, clear) | 10/10 ✅ |
| `key_test/` | Prueba de `smw.input.key_down` y evento `key_down` | 4/4 ✅ |
| `player_hud/` | **HUD en pantalla** con las 10 variables del jugador (`PWR STATE X Y XVS YVS FAC LIVES COINS YOSHI`) | ✅ |

> Para activar/desactivar cualquier mod, edita `mods/mods_config.json` o usa `File Select → MODS` dentro del juego. Los mods se copian automáticamente a `build/bin-x64-Release/mods/` al compilar con `compilar.bat`.

---

## Ejemplo rápido: HUD del jugador

El mod `player_hud` dibuja cada frame el estado completo del jugador:

```lua
smw.on("frame_update", function()
    local p = smw.player.get()
    local s = string.format(
        "PWR:%d STATE:%d X:%d Y:%d XVS:%d YVS:%d FAC:%d LIVES:%d COINS:%d YOSHI:%d",
        p.power_up, p.state, p.xpos, p.ypos, p.xspeed, p.yspeed,
        p.facing, p.lives, p.coins, p.riding_yoshi and 1 or 0
    )
    smw.ui.text(0, s, 4, 4, 255, 255, 255)
end)
```

---

## Filosofía de diseño

El código fuente original de SMW (`smw_0*.cpp`) **no se modifica**. Se expone como API desde Lua. Los mods pueden:
- Spawnear sprites vanilla con `smw.prefabs.spawn_vanilla()` o `smw.sprite.spawn()`
- Leer/modificar cualquier variable de sprite con `smw.sprite.get/set()`
- Llamar a cualquier función original con `smw.game.*`
- Registrar callbacks de componente desde Lua con `smw.component.register()`
- Dibujar HUDs y UI con `smw.ui.*` sobre el juego en ejecución
- Leer input de teclado con `smw.input.key_down()` y el evento `key_down`

Todo sin reescribir lógica de juego desde C++, manteniendo el comportamiento vanilla 100% intacto cuando no hay mods cargados.
