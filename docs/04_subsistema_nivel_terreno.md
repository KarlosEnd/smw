# Subsistema de Terreno y Map16 (Carga de Niveles)

El corazón de la topología de Super Mario World reside en cómo el motor decodifica y muestra el mundo que rodea al jugador. Dada la extrema limitación de memoria del SNES (128 KB de RAM para todo el juego), almacenar cada bloque (tile) del nivel en memoria no era factible.

## 1. El Formato Map16

Para ahorrar espacio en la ROM y la RAM, Nintendo ideó el sistema **Map16**.

Un nivel no está guardado en el cartucho bloque por bloque. En lugar de eso, el juego define "Macros" o piezas pre-ensambladas llamadas "Objetos" (Object). Un objeto puede ser, por ejemplo, "Un tubo verde de altura 3" o "Un castillo gigante".

Estos objetos de alto nivel (High-Level Objects) se procesan durante la carga del nivel y se convierten en bloques lógicos de 16x16 píxeles (tiles del Map16).

La memoria donde se guarda la cuadrícula del nivel jugable abarca de la dirección de RAM `0x1C800` a `0x1FFFF`. En lugar de tener una cuadrícula lineal X/Y, Super Mario World la guarda en un formato complejo dependiente de la página y el desplazamiento de las pantallas.

## 2. Refactorización: El Wrapper `LevelLoader_t`

Durante la **Fase 4 de la Refactorización**, se introdujo el proxy `LevelLoader_t` (`src/level_loader.h`). 
El archivo fuente original (`smw_0d.cpp`) es el responsable de leer los datos de la ROM comprimida y convertirlos (descomprimirlos) al formato de memoria esperado (el Map16 de 16x16 y el Layer 2 de fondo).

Antes, los bucles escribían directamente a `g_ram`:
```c
// Antiguo
*(uint8*)(g_ram + 0xC800 + offset) = tile_id_low;
*(uint8*)(g_ram + 0x1C800 + offset) = tile_id_high;
```

Ahora `LevelLoader_t` (instanciado globalmente como `level`) envuelve toda la memoria del nivel. Las macros de bloques, que antes eran globales (ej. `blocks_screen_number_and_page`), se convirtieron en métodos legibles:

```cpp
level.blocks_screen_number_and_page()
level.current_ypos_within_current_screen()
```

## 3. Tipos de Cargas de Objetos (`smw_0d.cpp`)

Los niveles de Super Mario World tienen diferentes "Tilesets" (colecciones de gráficos). No se carga la misma lógica para un nivel normal que para una Casa Fantasma o el Castillo de Bowser.
`smw_0d.cpp` contiene inmensas tablas de *Dispatch* (saltos condicionales) para ensamblar los distintos objetos:
- **Objetos Estándar (Standard Objects)**: Monedas, bloques de interrogación, plataformas flotantes simples.
- **Objetos Extendidos (Extended Objects)**: Rampas y cuestas, formaciones de tierra gigantes.
- **Objetos Específicos de Tileset**: Piezas que solo existen en un castillo (ej. rejas escalables, bloques aplastadores), o piezas que solo existen en cuevas (lava, hongos gigantes).

## 4. La Cámara Compartida y el Scroll

El sistema de cámaras de SMW es completamente dependiente de la capa jugable primaria (Layer 1).
Las variables principales de la cámara (ubicadas en `variables.h` pero cruciales para el dibujo del nivel en `smw_05.cpp`) son:
- `mirror_current_layer1_xpos` (`0x1A`): Coordenada X absoluta de la esquina superior izquierda de la pantalla en el nivel.
- `mirror_current_layer1_ypos` (`0x1C`): Coordenada Y absoluta de la esquina superior izquierda.

El motor original solo se preocupaba por mantener al Jugador 1 centrado en la pantalla (dejando un margen de *bounding box* para que pudiera caminar un poco antes de empezar a mover el scroll). 

En el futuro diseño multijugador, la cámara (`CameraManager`) dictará estos dos valores promediando la posición de todos los jugadores vivos y restringirá su movimiento físico para evitar que caminen más allá de `mirror_current_layer1_xpos` (borde izquierdo) y `mirror_current_layer1_xpos + 256` (borde derecho).
