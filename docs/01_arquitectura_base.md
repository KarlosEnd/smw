# Arquitectura Base del Motor: Super Mario World PC Port

## 1. El Paradigma de Emulación en C++

Este port de Super Mario World no es un motor reescrito desde cero, sino una traducción directa del código fuente en C a C++. Comprender este detalle es crucial para entender por qué el código está estructurado de la manera en que lo está.

### 1.1 La Memoria Global (`g_ram`)
En la consola original, todos los componentes del juego compartían la misma memoria RAM de 128 KB (WRAM). En lugar de usar objetos dinámicos o punteros modernos, los desarrolladores de Nintendo asignaron "direcciones duras" a cada variable del juego.

En este port, esa memoria original se simula mediante un enorme arreglo global:
```cpp
// variables.cpp
uint8 g_ram[131072]; // 128 KB de RAM simulada
```

Cientos de variables están mapeadas como macros a direcciones específicas de este arreglo en `variables.h`. Por ejemplo:
```cpp
#define player_xpos (*(uint16*)(g_ram+0x94))
```
Esto significa que leer o modificar `player_xpos` en realidad modifica los bytes `0x94` y `0x95` de `g_ram`. El juego está lleno de este tipo de "números mágicos" de direcciones de memoria.

*Nota de Refactorización: A lo largo de las fases recientes, hemos reemplazado estas macros dispersas por estructuras Proxy (como `Player_t`, `Sprite`, `LevelLoader_t`) para encapsular este acceso crudo en un diseño orientado a objetos más seguro, aunque por debajo sigan escribiendo en `g_ram` para mantener la compatibilidad.*

### 1.2 Mapeo de Bancos de ROM (`smw_00.cpp` a `smw_0d.cpp`)
Los cartuchos de SNES estaban divididos en "Bancos" (Banks) de memoria ROM (normalmente de 32KB o 64KB). Para mantener la estructura original de la descompilación, cada archivo fuente que empieza por `smw_` corresponde a un banco de la ROM original de SMW:

* `smw_00.cpp` (Bank 00): Contiene el Bucle Principal (Main Loop), Inicialización, Entrada de Controles (Joypad), Lógica de Sprites Globales, Manejo de Cámara, Pantalla de Título, Mensajes de la Caja de Texto, etc. Es el archivo más grande e importante.
* `smw_01.cpp` (Bank 01): Físicas principales, interacciones entre objetos, lógica de muerte del jugador, tuberías.
* `smw_02.cpp` / `smw_03.cpp` (Bank 02/03): Contiene la lógica y la Inteligencia Artificial (IA) de la gran mayoría de los Sprites y Enemigos del juego.
* `smw_04.cpp` (Bank 04): Lógica, animaciones y movimiento en el Mapa del Mundo (Overworld).
* `smw_05.cpp` (Bank 05): Animaciones misceláneas, rutinas matemáticas complejas, rutinas del Map16 (carga de terreno).
* `smw_07.cpp` (Bank 07): Más rutinas de sprites de jefes (Bowser, Koopalings) y modo 7.
* `smw_0c.cpp` (Bank 0C): Cutscenes, la pantalla final del juego (The End), castillos destruyéndose.
* `smw_0d.cpp` (Bank 0D): Decodificación de niveles, extracción de la ROM comprimida a la RAM.

## 2. El Bucle Principal (The Game Loop)

El archivo `main.cpp` inicializa SDL2 y la ventana gráfica, y llama a la función principal del juego: `SmwMain()`.

### 2.1 `SmwMain()`
Ubicada en `smw_rtl.cpp`, es el bucle de juego infinito (a 60 cuadros por segundo):

1. **Lee el input del usuario** y lo convierte en bits del control de SNES (botón A, B, X, Y, flechas).
2. **`RunFrame()`**: Avanza un frame de lógica de juego llamando al código traducido de SMW (`smw_00.cpp`).
3. **PPU y SPC**: Actualiza el chip de video simulado (PPU) y el chip de audio (SPC700) basándose en las variables que el juego modificó en la RAM.
4. **Renderizado**: Dibuja el frame resultante a la pantalla de la ventana.
5. **Control de Tiempo**: Espera (duerme) el tiempo necesario para fijar el juego a 60 FPS (o 50 FPS para PAL).

### 2.2 Despacho de Modos de Juego (`GameMode`)
Dentro de `RunFrame()` en `smw_00.cpp`, el juego decide qué hacer basándose en una única variable de estado global, originalmente conocida como `misc_game_mode` (`g_ram+0x0100`). 

Esta variable ha sido formalizada en un `enum class GameMode` (en `game_modes.h`). Existen 42 modos de juego (`0x00` a `0x29`). Por ejemplo:
- `0x04`: Preparar Pantalla de Título.
- `0x08`: Selección de Archivo (Save Slots).
- `0x0C`: Cargar el Mapa del Mundo.
- `0x0E`: Mostrar el Mapa del Mundo interactivo.
- `0x14`: Ejecutar Nivel de Juego (Mario corriendo por el nivel). Este es el núcleo del gameplay.

Cada modo tiene una o varias funciones de inicialización y actualización asignadas.

## 3. El Subsistema RTL (Run-Time Library)

Puesto que el juego es un port de consola, el CPU original de SNES tenía acceso directo a hardware específico (PPU para video, APU para audio, DMA para copia rápida de memoria).

El archivo `smw_rtl.cpp` y su equivalente genérico `common_rtl.cpp` implementan en software todos los componentes de hardware que el código espera que existan:
- Funciones como `RtlPpuWrite()` simulan la escritura a los registros de video (por ejemplo, encender la pantalla, aplicar un mosaico, ajustar el brillo).
- `RtlPpuUpload()` simula las transferencias por DMA y HDMA de paletas y gráficos.
- Funciones de guardado leen/escriben un archivo en el disco en lugar de la SRAM de la batería del cartucho.

Esta capa permite que el juego crea que sigue corriendo en un SNES, aislando por completo la lógica del juego (los `smw_*.cpp`) de la tecnología real del PC (SDL2, OpenGL, etc.).
