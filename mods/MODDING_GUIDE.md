# Guía de creación de mods (Lua 5.4 + Entidades Dinámicas + PNG + WAV)

## Dónde van los mods y los resource packs

En la carpeta del ejecutable (`build/bin-x64-Release/`):

```text
smw.exe
mods/                    # Mods con scripts Lua 5.4, texturas y sonidos
  mi_mod/
    mod.json             # Manifiesto (id, name, version, priority, enabled, script)
    main.lua             # Script Lua 5.4 opcional
    gfx/
      mi_sprite.png      # Textura libre cargable con smw.gfx.load_png()
      sprite_0e.png      # Auto-override para sprite ID 0x0E (2 dígitos hex)
    audio/
      sfx_ch1_02.wav     # Reemplaza SFX canal 1, ID 0x02
      sfx_ch2_01.wav     # Reemplaza SFX canal 2, ID 0x01 (salto)
      sfx_ch3_04.wav     # Reemplaza SFX canal 3, ID 0x04
      music_01.wav       # Reemplaza música ID 0x01 (en bucle)
resourcepacks/           # Paquetes de recursos en capas
  resourcepacks.json     # Orden de capas (bottom -> top)
  mods/<mod_id>/         # Resource packs específicos de un mod
```

> Cualquier sonido o sprite sin archivo de reemplazo sigue usando automáticamente los recursos originales (SPC700 / `smw_assets.dat`).

---

## Orden de prioridad (capas)
De menor a mayor (las capas superiores sobrescriben a las inferiores por archivo):
1. **Vanilla** (`smw_assets.dat` + emulador `SPC700`).
2. `resourcepacks/<pack>/` (según `"order"` en `resourcepacks.json`).
3. `resourcepacks/mods/<mod_id>/`.
4. `mods/<mod_id>/` (ordenados por `priority` ascendente en `mod.json`).

---

## Ejemplo de `mod.json`

```json
{
  "id": "mi_mod",
  "name": "Mi Mod",
  "version": "1.0.0",
  "author": "Tu Nombre",
  "priority": 10,
  "enabled": true,
  "script": "main.lua"
}
```

---

## API Lua disponible (`smw.*`)

### General y Eventos
- `smw.log(mensaje)`
- `smw.get_frame()` → número de frame
- `smw.get_game_mode()` → ID numérico de `GameMode`
- `smw.get_loaded_mods()` → lista de `{ id, name, version, author, priority }`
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
  - `"mouse_down"` `(x, y, button)` — coordenadas lógicas SMW (`0..255`, `0..223`), `button`: `1`=izq, `2`=medio, `3`=der
  - `"scene_update"` `(inputs_bitmask)`
  - `"scene_render"` `(width, height)`

### Entidades dinámicas ilimitadas (`smw.entities.*`)
Conviven los **12 slots originales de SNES** (`0..11`) con una lista dinámica ilimitada `std::vector<Entity*>` (`id >= 1000`):
- `smw.entities.register(tipo, def)` — registra un tipo de entidad nuevo:
  - Campos opcionales: `width`, `height`, `texture`, `layer`, `use_physics`, `use_gravity`, `gravity`.
  - Callbacks opcionales: `on_init(id, ent)`, `on_update(id, ent)`, `on_draw(id, ent)`, `on_clear(id, ent)`, `on_player_collide(id, ent)`.
- `smw.entities.spawn(tipo, x, y [, opts])` → `id` (ilimitadas!)
- `smw.entities.spawn_vanilla(sprite_id, x, y)` → `slot` (`0..11`) o `-1` si no hay slot libre
- `smw.entities.destroy(id_o_slot)` → `bool`
- `smw.entities.clear_dynamic()`
- `smw.entities.get(id_o_slot)` → tabla con estado de la entidad (o `nil`)
- `smw.entities.set(id_o_slot, campo, valor)`
- `smw.entities.get_prop(id, clave)` / `smw.entities.set_prop(id, clave, numero)` — propiedades custom
- `smw.entities.list()` → lista de todas las entidades activas (legacy + dinámicas)
- `smw.entities.dynamic_count()`, `smw.entities.legacy_count()`, `smw.entities.total_count()`

### Cámara, Nivel, Input y RAM
- `smw.camera.get()` → `{ x, y, layer2_x, layer2_y }`
- `smw.camera.shake(frames)`
- `smw.level.get_info()` → `{ level_num, exit_action, coins, lives, powerup }`
- `smw.level.complete(exit_action)`
- `smw.input.get()` → `{ hold1, press1, hold2, press2 }`
- `smw.input.is_down(btn)` / `smw.input.is_pressed(btn)` (`"left"`, `"right"`, `"up"`, `"down"`, `"a"`, `"b"`, `"x"`, `"y"`, `"start"`, `"select"`)
- `smw.input.mouse()` → `{ x, y, left, middle, right }`
- `smw.ram.read_u8(addr)`, `write_u8(addr, val)`, `read_u16(addr)`, `write_u16(addr, val)`

### Jugador (`smw.player.*`)
- `smw.player.get()` → tabla (`xpos`, `ypos`, `xspeed`, `yspeed`, `power_up`, `state`, `lives`, `coins`, `item_box`, `facing`, `in_air`, `pmeter`, `riding_yoshi`, `spin_jump`)
- `smw.player.set({ ... })`
- `smw.player.hurt()` / `smw.player.kill()`

### Escenas, Audio, Gráficos y Guardado
- **Escenas:** `smw.scene.start(nombre)`, `stop()`, `is_active()`, `clear(r,g,b)`, `gradient(r1,g1,b1,r2,g2,b2)`, `draw_image(tex_id, x, y [, w, h, opacity, flip_x, flip_y])`
- **Audio:** `smw.audio.load_sfx(ch, id, ruta)`, `load_music(id, ruta)`, `play_sfx(ch, id)`, `play_music(id)`, `stop_music()`
- **Gráficos:** `smw.gfx.load_png(tex_id, ruta)`, `has_texture(tex_id)`, `texture_size(tex_id)`, `draw(tex_id, x, y [, w, h, layer, flip_x, flip_y, opacity])`
- **Guardado:** `smw.save.save_slot(slot)`, `load_slot(slot)`

---

## Mods incluidos
- `mods/intro/` — escena inicial con logo PNG (`gfx/logo.png`) y audio WAV (`audio/intro.wav`).
- `mods/koopa_spawner/` — **clic izquierdo** en cualquier parte de la pantalla para spawnear tortugas (`koopa_dyn`) dinámicas ilimitadas con física, gravedad, rebote y sonido; **clic derecho** para limpiarlas todas.
