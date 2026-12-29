# Plan Maestro: Motor Moderno C++ / POO y Base para Modloader

> **Regla de Oro de la Refactorización:**
> Al finalizar cada etapa, el código debe compilar sin errores y el juego debe comportarse exactamente igual que el Super Mario World original (mismas físicas, saltos, colisiones y animaciones). Avanzamos de forma estrictamente gradual y con respaldos en Git.

---

## 1. Estado Actual (rama `smw-c++`, hasta commit `f05bd1c`)

### Completado (base POO 100% compatible con C)
- **Encapsulación de `g_ram` en proxies C++ de costo cero:** **751 / 937** macros de `variables.h` (~80%) envueltas en clases/singletons (`Player_t`, `Sprite`, `ExtSprite`, `ClusterSprite`, `BounceSprite`, `MinorExtSprite`, `OverworldSprite`, `ScoreSprite`, `ShooterSprite`, `SmokeSprite`, `BlockCoinSprite`, `ScrollSprites_t`, `LevelLoader_t`, `Overworld_t`, `Camera_t`, `Yoshi_t`, `Graphics_t`, `Palettes_t`, `Io_t`, `Mirror_t`, `Timers_t`, `GameFlags_t`, `Counters_t`, `MiscState_t`, `SpriteState_t`, `LunarMagic_t`, `PlayersArray_t`, `BowserBattle_t`, `SpotlightState_t`, `BooRingState_t`, `BowserClownCarState_t`, `SwitchBlockEvent_t`, `GamePointers_t`).
- **Jerarquía POO `Entity` (sprites principales):** **201 / 201** IDs con subclase propia y ciclo de vida `Init()` / `Update()` / `OnClear()` (`entity.h`, `entity.cpp`, `entity_sprites.cpp`).
- **Sprites secundarios:** **7 / 7** tipos con método `Update()`.
- **Eliminación de tablas de saltos C:** **66 / 68** tablas convertidas a `switch` / OOP y **64** definiciones muertas eliminadas.
- **Facades POO centrales:** `Game`, `Player_t`, `Sprite`, `Overworld_t`, `LevelLoader_t` (`game.h`, `oop_facade.cpp`).
- **Sistema de Eventos (`EventSystem`):** 10 eventos conectados con costo cero cuando no hay listeners (`OnFrameUpdate`, `OnLevelLoad`, `OnLevelComplete`, `OnPlayerJump`, `OnPlayerHurt`, `OnPlayerDeath`, `OnSpriteInit`, `OnSpriteClear`, `OnEnemyStomp`, `OnItemCollected`).
- **Registro dinámico (`SpriteRegistry`):** permite registrar o sobrescribir fábricas de `Entity` para mods.
- **Interfaces de extensión listas:** `RenderManager` / `IRenderBackend` (conectado a `UploadOAMBuffer` y `draw_ppu_frame`), `AudioManager` / `IAudioBackend`, `Hitbox` (`collision.h`) y `SaveManager` JSON (`save_manager.h/.cpp`).

---

## 2. Estrategia Híbrida de Recursos (Originales + Modernos)

No es necesario convertir ni redistribuir los recursos originales del juego para usar archivos modernos:

- **Audio (`AudioManager` / `IAudioBackend`):**
  - Al solicitar un sonido/música, primero se consulta el backend moderno.
  - Si existe un archivo de reemplazo (`.wav` / `.ogg`) en `mods/`, lo reproduce y omite el canal SPC700 solo para ese ID.
  - Si **no** existe reemplazo, hace fallback automático al audio SPC700 original.
- **Gráficos (`RenderManager` / `IRenderBackend`):**
  - Los gráficos originales siguen leyéndose de `smw_assets.dat` (extraído de `smw.sfc`).
  - Si una entidad o mod tiene una textura `.png` asociada, el renderer moderno la dibuja encima/en lugar de los tiles legacy.
  - En una etapa posterior, los propios tiles de `smw_assets.dat` pueden decodificarse al inicio en un atlas de GPU para prescindir por completo del buffer `oam_buf` emulado (rompiendo el límite de 128 sprites).

---

## 3. Herramienta de Exportación de Assets para Modders (`Asset Exporter`)

Objetivo: permitir a los modders convertir localmente los recursos originales de su propio `smw.sfc` / `smw_assets.dat` a archivos modernos editables (sin redistribuir material con copyright) para modificarlos y reinyectarlos fácilmente en `mods/<nombre_mod>/`.

Basada en la infraestructura existente de Python en `assets/` (`compile_resources.py`, `restool.py`, `util.py`, `smw_assets.h`):

### 3.1 Exportador de Gráficos (`GFXxx` → `.png` + `.json`)
- Descomprimir bloques `GFX00`..`GFX33` desde `smw.sfc` / `smw_assets.dat`.
- Convertir tiles planares SNES (`2bpp`/`3bpp`/`4bpp`) a hojas de sprites `.png` con transparencia real.
- Generar archivos `.json` de metadatos junto a cada `.png` (tamaño de tile, índice, paleta por defecto, rectángulo).
- Exportar las paletas del juego (`palettes.json` / `.pal`) para editar colores fácilmente.
- Estructura sugerida de salida:
  - `exported_assets/gfx/gfx00.png` + `gfx00.json`
  - `exported_assets/palettes/palettes.json`

### 3.2 Exportador de Audio (`BRR / SPC700` → `.wav` + `audio_map.json`)
- **Muestras BRR:** decodificar instrumentos del banco SPC700 a `.wav`.
- **SFX y música renderizados:** usar `SmwSpcPlayer_Create()` en modo offline (sin ventana, vía flag CLI) para exportar cada ID de `sound_ch1`, `sound_ch2`, `sound_ch3` y `music_ch1` a `.wav` (ej. `sfx_ch2_01_jump.wav`, `music_01.wav`).
- Generar `audio_map.json` mapeando cada ID numérico del motor a su nombre legible y ruta de archivo.

### 3.3 Exportador de Datos de Juego (`.json`)
- Exportar tablas clave a `.json` editables sin recompilar:
  - Hitboxes (`Clipping`).
  - Propiedades de sprites (`1656`, `1662`, `166E`, `167A`, `1686`, `190F`).
  - Textos y mensajes del juego.

### 3.4 Integración con `mods/`
- Script lanzador `export_assets_modern.bat` (o flag CLI en `smw.exe`).
- El modder solo copia los archivos editados a `mods/<nombre_mod>/gfx/`, `mods/<nombre_mod>/audio/` o `mods/<nombre_mod>/data/` y el motor los carga automáticamente por encima de los originales.

---

## 4. Roadmap Restante (orden seguro recomendado)

1. **Cableado de sistemas modernos (sin romper `g_ram`):**
   - Enrutar las escrituras de `io.sound_ch*()` / `io.music_ch1()` por `AudioManager::PlaySfx*()` / `PlayMusic()`.
   - Conectar `SaveManager` (JSON) al evento `OnLevelComplete` (conviviendo inicialmente con SRAM).
   - Envolver las ~105 macros restantes de `variables.h` usadas en `.cpp` (`oam_buf`, `stripe_image_upload*`, etc.).
2. **Prototipo de `Asset Exporter`:**
   - Paso 1: `GFX00..GFX33` → `.png` + `palettes.json`.
   - Paso 2: Audio SPC/SFX/BRR → `.wav` + `audio_map.json`.
   - Paso 3: Tablas de hitboxes/propiedades de sprites → `.json`.
3. **Backends reales de PC:**
   - `IAudioBackend` real (ej. `SDL_mixer` o `miniaudio`) leyendo `mods/*/audio/*.wav|.ogg` con fallback a SPC700.
   - `IRenderBackend` real (SDL2/OpenGL) dibujando `.png` con fallback/atlas desde `smw_assets.dat`, eliminando el cuello de botella de 128 sprites de `oam_buf`.
4. **Migración gradual de colisiones:**
   - Reescribir las comprobaciones críticas en `smw_01/02/03.cpp` para usar `Hitbox`.
5. **Desacople definitivo de `g_ram` (Etapa B y Etapa A):**
   - Migrar `active_entities` de tamaño fijo `[12]` a `std::vector<Entity*>`.
   - Desconectar `Player_t` de `g_ram` una vez que renderizado, colisiones y entidades ya sean independientes.
6. **Modloader (Lua):**
   - Cargador de carpetas `mods/`, manifiesto JSON, VM Lua enlazada a `EventSystem`, `SpriteRegistry`, `AudioManager` y `RenderManager`.
7. **Fase 7: Multijugador (Local y Online):**
   - `std::vector<Player_t*>` (hasta N jugadores, 4 locales por defecto).
   - Cámara inteligente y reglas configurables (`OnPlayerDeath`, burbuja opcional reutilizando `BubbleEntity`).
   - Sincronización online unificada compartiendo el estado de entidades.
8. **Documentación continua:**
   - Actualizar y versionar en Git los documentos de `docs/`.
