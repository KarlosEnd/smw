# Arquitectura: Entidades Híbridas, Comportamientos Reutilizables y Overrides por Instancia

> **Objetivo:** Poder spawnear **entidades originales de SMW** más allá de los 12 slots del SNES, **reutilizar sus comportamientos reales** (pisotón, caparazón, Yoshi, bloques, gravedad, etc.) desde **Lua**, y **reemplazar comportamientos solo para una instancia específica** — manteniendo **100% de paridad con el juego original** cuando no haya overrides activos.

---

## 1. Diagnóstico del estado actual

Hoy existen **dos caminos paralelos** en el motor:

| Aspecto | Sprites Vanilla (`slots 0..11`) | Entidades Dinámicas (`std::vector<Entity*>`) |
|---|---|---|
| Límite de instancias | **12** fijos en `g_ram` | **Ilimitado** en memoria heap de PC |
| Física y terreno real (Map16) | 100% original | Básica (`vx/vy` + gravedad opcional) |
| Pisotón / daño a Mario | 100% original | Evento genérico `on_player_collide` |
| Yoshi / caparazones / fuego / capa / bloques | 100% original | No conectado todavía |
| Dibujado | OAM emulado de SNES | `HybridRenderBackend` (`SpriteDrawCmd` PNG) |
| Personalización desde Lua | `spawn_vanilla` + `get/set` | `register`, `spawn`, callbacks completos |

### Por qué los sprites vanilla se frenan en 12 slots
Toda la lógica de bancos `01/02/03` asume `uint8 k` en `[0..11]` indexando arreglos fijos de 12 bytes dentro de `g_ram` (`spr_xpos_lo[12]`, `spr_status[12]`, `spr_table1540[12]`, etc.). Además:
- **Yoshi** guarda un índice `0..11` en `yoshi.spr_slot`.
- **Mario cargando caparazón/llave/P-Switch** guarda `k` en `player.held_sprite_slot`.
- **Colisión sprite-vs-sprite** recorre `for (k = 0; k < 12; ++k)` en `smw_01.cpp`.

---

## 2. Arquitectura propuesta (3 pilares)

### Pilar A — Comportamientos reutilizables del juego (`EntityBehaviors`)
En lugar de duplicar físicas en cada script Lua, extraemos las rutinas reales de SMW como **componentes / funciones reutilizables** invocables desde C++ y Lua:

```lua
-- Ejemplo objetivo para un modder:
smw.entities.register("mi_enemigo", {
    width = 16, height = 16,
    texture = "mi_enemigo",
    behaviors = {
        "gravity",
        "solid_block_collision",
        "walk_patrol",
        "turn_on_wall",
        "stompable",        -- Mario rebota al saltar encima, suena stomp, da puntos
        "yoshi_edible",     -- Yoshi lo puede comer con la lengua
        "shell_killable",   -- Muere al ser golpeado por un caparazón
        "fireball_killable",
        "star_killable",
        "hurts_player",     -- Daña a Mario si lo toca de lado
    },
    on_stomp = function(id, ent)
        -- Personalizable sin reescribir la matemática de rebote ni el SFX
        smw.audio.play_sfx(1, 0x13)
        smw.entities.destroy(id)
    end
})
```

#### Mapeo directo a las funciones reales del código C++
| Comportamiento | Función original en SMW | Notas de integración |
|---|---|---|
| `gravity` / `solid_block_collision` | `UpdateSpritePosition` / `CheckNormalSpriteLevelColl_*` (`smw_01.cpp`) | Para dinámicas: versión nativa `Hitbox` + consulta Map16 `IsTileSolid(x, y)` |
| `stompable` | `SprXXX_MarioInteraction` (`smw_01.cpp`) | Evaluar `player.yspeed > 0 && player_bottom <= ent_top + 8` |
| `hurts_player` | `HurtPlayer` / `player.Hurt()` | Respeta invulnerabilidad y estrella |
| `yoshi_edible` | `Spr035_Yoshi` lengua (`smw_01.cpp`) | Aceptar también `Entity*` dinámicas además de `slots 0..11` |
| `shell_killable` | Loop de colisión sprite-sprite (`smw_01.cpp`) | Iterar sobre `EntityManager::ForEachDynamic()` además de `0..11` |
| `fireball_killable` | `ExtSprite` bola de fuego (`smw_02.cpp`) | Comprobar overlap contra `Entity::GetHitbox()` |
| `star_killable` | Check de `timers.star_power()` | Reutiliza el mismo conteo de combo/puntos |

---

### Pilar B — Overrides por instancia para entidades vanilla (`InstanceHooks`)
Para permitir **spawnear una tortuga real de SMW y cambiar SOLO el comportamiento de ESA instancia** desde Lua:

1. En `EntityManager`, mantener un arreglo ligero de hooks opcionales para slots legacy:
   ```cpp
   struct InstanceHooks {
       bool disable_vanilla_ai = false;
       int on_update_ref = LUA_NOREF;
       int on_stomp_ref = LUA_NOREF;
       int on_hurt_player_ref = LUA_NOREF;
       int on_yoshi_eat_ref = LUA_NOREF;
       int on_shell_hit_ref = LUA_NOREF;
       int on_clear_ref = LUA_NOREF;
   };
   ```
   (Cuando un slot no tiene hooks, **costo = un único `if (has_hooks)`**, 0% impacto en el juego original.)
2. API en Lua:
   ```lua
   local slot = smw.entities.spawn_vanilla(0x04, x, y, {
       on_stomp = function(slot, ent)
           -- Solo ESTA tortuga explota con confeti en lugar de volverse caparazón
           smw.camera.shake(6)
           smw.entities.destroy(slot)
           return true -- true = omitir comportamiento vanilla
       end,
       on_update = function(slot, ent)
           -- Lógica extra o reemplazo total si disable_vanilla_ai = true
       end
   })
   ```
3. Puntos de intercepción en C++ (mínimos y seguros):
   - `Entity::Update()` → antes/en lugar de llamar a `kSprStatus08SpriteNormalPtrs[...]`.
   - `ResetEntitySlot()` → limpiar hooks al liberar el slot (evita leaks o hooks heredados).
   - Interacciones específicas (`stomp`, `yoshi`, `shell`) → emitir hook si `InstanceHooks` existe en ese `slot`.

---

### Pilar C — Romper el límite de 12 slots para entidades **vanilla**
Hay dos estrategias posibles:

1. **Estrategia pragmática (recomendada — cero riesgo):**
   - Mantener los 12 slots de `g_ram` para el juego original.
   - Migrar gradualmente los sprites más usados (Koopa `0x04/0x05`, Goomba `0x0F`, Caparazón, Moneda) a **subclases POO con estado propio** (`SpriteState` en C++, fuera de `g_ram`), con **adapter** para las rutinas compartidas (`terrain`, `stomp`, `yoshi`, `shell`).
2. **Estrategia de `Context Switching` (temporal, no recomendada a largo plazo):**
   - Copiar un `Entity` a un slot temporal de `g_ram`, correr el código C y guardar de vuelta. Se descarta porque ya se probó anteriormente que es frágil y rompe colisiones cruzadas (Yoshi, caparazones, plataformas).

---

## 3. Plan de ejecución recomendado (seguro y gradual)

1. **Fase 1 (Base de colisión con terreno real):**
   - Exponer `smw.level.get_tile(x, y)` y `smw.level.is_solid(x, y)` leyendo el Map16 real.
   - Dar a `EntityManager::UpdateDynamic()` soporte opcional de colisión real con suelo/paredes (`solid_block_collision`).
2. **Fase 2 (Hooks por instancia en slots vanilla `0..11`):**
   - Agregar `InstanceHooks` en `Entity` / `EntityManager` con limpieza automática en `ResetEntitySlot()`.
   - Soportar tabla de opciones en `smw.entities.spawn_vanilla(sprite_id, x, y, hooks)` y `smw.entities.set_hooks(slot, hooks)`.
3. **Fase 3 (Comportamientos reutilizables para entidades dinámicas):**
   - `stompable`, `hurts_player`, `star_killable`, `fireball_killable`, `shell_killable`, `yoshi_edible` invocables como `behaviors = { ... }` en `smw.entities.register()`.
   - Extender el loop de bolas de fuego, caparazones y lengua de Yoshi para consultar también `EntityManager::DynamicEntities()`.
4. **Fase 4 (Sprites vanilla ilimitados):**
   - Empezar migrando Koopa (`0x04`, `0x05`) y Goomba (`0x0F`) a clases C++ independientes de `g_ram` usando los componentes de la Fase 3, comparando frame a frame contra el comportamiento original.
