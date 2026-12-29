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
  - Presets: `"enemy_ground"`, `"enemy_ledge"`, `"enemy_flying"`, `"all"`.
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

### Entidades dinámicas y vanilla (`smw.entities.*`)
Conviven un **pool dinámico de sprites vanilla (sin tope fijo de 12/64/255)** y una lista `std::vector<Entity*>` ilimitada (`id >= 1000`). **Las entidades dinámicas se pausan automáticamente** cuando pausas el juego (`START`) o cuando los sprites están bloqueados, manteniéndose visibles en pantalla.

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

### Cámara, Nivel, Input, Jugador, Escenas, Audio, Gráficos y RAM
- **Cámara:** `smw.camera.get()`, `smw.camera.shake(frames)`
- **Nivel:** `smw.level.get_info()`, `complete(exit_action)`, `get_tile(x, y)`, `is_solid(x, y)`
- **Input:** `smw.input.get()`, `is_down(btn)`, `is_pressed(btn)`, `mouse()`
- **Jugador:** `smw.player.get()`, `set({ ... })`, `hurt()`, `kill()`
- **Escenas:** `smw.scene.start(nombre)`, `stop()`, `is_active()`, `get_name()`, `clear(r,g,b)`, `gradient(...)`, `rect(...)`, `text(...)`, `smw_text(...)`, `smw_tile(...)`, `draw_image(...)`
- **Audio:** `smw.audio.load_sfx(ch, id, ruta)`, `load_music(id, ruta)`, `play_sfx(nombre_o_ch, id)`, `play_music(nombre_o_id)`, `stop_music()`
- **Gráficos:** `smw.gfx.load_png(tex_id, ruta)`, `has_texture(tex_id)`, `texture_size(tex_id)`, `draw(tex_id, x, y [, w, h, layer, flip_x, flip_y, opacity])`
- **Guardado:** `smw.save.save_slot(slot)`, `load_slot(slot)`
- **RAM:** `smw.ram.read_u8(addr)`, `write_u8(addr, val)`, `read_u16(addr)`, `write_u16(addr, val)`

---

## Mods incluidos
- `mods/intro/` — escena inicial con logo PNG (`gfx/logo.png`) y audio WAV (`audio/intro.wav`); no se repite en recargas en caliente.
- `mods/mods_menu/` — añade la opción **`MODS`** al menú `File Select` usando `MenuEngine` nativo con scroll, `SAVE` y `CANCEL`.
- `mods/koopa_spawner/` — clic izq = Koopa dinámica con todos los comportamientos de SMW (terreno, paredes, bordes, stomp, daño lateral, estrella, fuego, caparazones y pausa); clic der = limpiar.
- `mods/vanilla_koopa_spawner/` — clic izq = Koopa Verde vanilla (`0x04`), clic medio = Koopa Roja vanilla (`0x05`), clic der = limpiar.
