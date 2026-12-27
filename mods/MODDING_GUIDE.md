# Guía rápida de creación de mods (Lua 5.4 + PNG + WAV)

## Estructura de un mod

Cada mod vive en su propia carpeta dentro de `mods/`:

```text
mods/
  mi_mod/
    mod.json          # Manifiesto opcional (orden de carga, script, nombre)
    main.lua          # Script Lua 5.4 opcional
    gfx/
      logo.png        # Texturas PNG (id = nombre sin extensión)
      sprite_0e.png   # Auto-override para sprite ID 0x0E (2 dígitos hex)
    audio/
      sfx_ch1_02.wav  # Reemplaza SFX canal 1, ID 0x02
      sfx_ch2_01.wav  # Reemplaza SFX canal 2, ID 0x01 (ej. salto)
      sfx_ch3_04.wav  # Reemplaza SFX canal 3, ID 0x04
      music_01.wav    # Reemplaza música ID 0x01 (en bucle)
      intro.wav       # Sonido libre cargable con smw.audio.load_sfx()
```

> Cualquier sonido o sprite sin archivo de reemplazo sigue usando automáticamente los recursos originales del juego (SPC700 / `smw_assets.dat`).

## Ejemplo de `mod.json`

```json
{
  "id": "mi_mod",
  "name": "Mi Mod",
  "version": "1.0.0",
  "author": "Tu Nombre",
  "priority": 0,
  "enabled": true,
  "script": "main.lua"
}
```

Los mods se cargan ordenados por `priority` ascendente (un `priority` más alto sobrescribe a uno más bajo).

## API Lua disponible (`smw.*`)

### General y Eventos
- `smw.log(mensaje)`
- `smw.get_frame()` → número de frame
- `smw.get_game_mode()` → ID numérico de `GameMode`
- `smw.get_loaded_mods()` → tabla con `{ id, name, version, author, priority }`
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
  - `"scene_update"` `(inputs_bitmask)`
  - `"scene_render"` `(width, height)`

### Escenas personalizadas (`smw.scene.*`)
- `smw.scene.start(nombre)` / `smw.scene.stop()` / `smw.scene.is_active()`
- `smw.scene.clear(r, g, b)`
- `smw.scene.gradient(r1, g1, b1, r2, g2, b2)`
- `smw.scene.draw_image(tex_id, x, y [, w, h, opacity, flip_x, flip_y])`

### Audio (`smw.audio.*`)
- `smw.audio.load_sfx(canal, id, ruta_relativa)` → `bool`
- `smw.audio.load_music(id, ruta_relativa)` → `bool`
- `smw.audio.play_sfx(canal, id)` (`canal`: `1`, `2` o `3`)
- `smw.audio.play_music(id)` / `smw.audio.stop_music()`

### Gráficos (`smw.gfx.*`)
- `smw.gfx.load_png(tex_id, ruta_relativa)` → `bool`
- `smw.gfx.has_texture(tex_id)` → `bool`
- `smw.gfx.texture_size(tex_id)` → `w, h` (o `nil`)
- `smw.gfx.draw(tex_id, x, y [, w, h, layer, flip_x, flip_y, opacity])`

### Jugador (`smw.player.*`)
- `smw.player.get()` → tabla (`xpos`, `ypos`, `xspeed`, `yspeed`, `power_up`, `state`, `lives`, `coins`, `item_box`, `facing`, `in_air`, `pmeter`, `riding_yoshi`, `spin_jump`)
- `smw.player.set({ ... })`
- `smw.player.hurt()` / `smw.player.kill()`

### Guardado y Entidades
- `smw.save.save_slot(slot)` / `smw.save.load_slot(slot)`
- `smw.entities.dynamic_count()`, `smw.entities.legacy_count()`, `smw.entities.total_count()`

## Mod de prueba incluido
`mods/intro/` muestra un logo PNG (`gfx/logo.png`) con degradado, fade-in/fade-out y sonido WAV (`audio/intro.wav`) al iniciar el juego (saltable con cualquier botón tras 15 frames). Para personalizarlo basta con reemplazar esos dos archivos manteniendo sus nombres.
