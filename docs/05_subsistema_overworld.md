# Subsistema Overworld (Mapa del Mundo)

El Mapa del Mundo de Super Mario World (también conocido como Overworld) es funcionalmente un "mini-juego" completamente diferente al motor de plataformas estándar. Su código vive casi exclusivamente en el archivo `smw_04.cpp`.

## 1. Topología del Mapa

A diferencia de un nivel estándar (donde el movimiento es libre y basado en físicas y gravedad), el Overworld de SMW restringe a Mario a moverse únicamente sobre "Nodos" (niveles u objetos interactivos) y "Caminos" (rutas predefinidas).

Existen dos capas fundamentales para visualizar el Overworld:
- El **Mapa Principal** (Main Map): La isla completa de los Dinosaurios vista desde arriba.
- Los **Submapas** (Submaps): Zonas ampliadas que se superponen, como la Isla de Yoshi, la Cueva Vainilla, el Bosque de la Ilusión y el Valle de Bowser. Hay 6 submapas en total.

La variable lógica que rastrea en cuál submapa o posición absoluta se encuentra el jugador está guardada en la RAM (`0x1F17` para las coordenadas, y `0x1F11` para el submapa actual).

## 2. Refactorización a `Overworld_t`

Durante la **Fase 5 de Refactorización**, se introdujo el proxy en `src/overworld.h` llamado `Overworld_t`. De forma similar a como `Player_t` controla la lógica del jugador y `LevelLoader_t` controla los niveles, `Overworld_t` encapsula todo el estado global y de renderizado del mapa del mundo.

Las macros esparcidas en `variables.h` que empezaban con `ow_` fueron agrupadas aquí.
Por ejemplo:
- `overworld.players_pos()` devuelve la posición actual del jugador en la cuadrícula de pixeles.
- `overworld.level_tile_settings()` devuelve si un nivel de mapa ya fue completado, su tipo de salida (normal o secreta), o si es un Switch Palace.

## 3. Movimiento y Animación del Jugador en el Mapa

El jugador no se mueve por velocidad constante libre, sino a través de estados pre-calculados a los nodos conectados. Cuando pulsas "Arriba" en el D-Pad en el Overworld, el juego realiza las siguientes comprobaciones (`smw_04.cpp`):
1. **Verificar Intersección**: ¿El jugador está parado sobre un nodo válido? (No a mitad de un camino).
2. **Verificar Rutas Activas**: Busca en la tabla de rutas si el nodo actual tiene una conexión "Hacia Arriba".
3. **Verificar Caminos Desbloqueados**: Analiza el "Save Buffer" (SRAM de guardado) para corroborar si esa ruta hacia arriba ya fue revelada mediante un evento previo.
4. **Forzar Movimiento Lógico**: Si todo es válido, encierra al jugador en un estado de "Caminando" y lo empuja en línea recta hasta el próximo nodo. El jugador no puede abortar el movimiento hasta que llegue al final.

## 4. Animación de Eventos (Destrucción de Castillos y Caminos revelados)

Cuando un jugador pasa un nivel (especialmente salidas secretas o jefes), al volver al Overworld se debe reproducir una secuencia donde la tierra cambia, o se dibuja un camino en la hierba.

El SNES hace esto reescribiendo la tabla del Tilemap de la capa de fondo (Layer 1). El código toma una lista de comandos pre-calculados (Eventos) de la ROM y actualiza los tiles uno por uno con nubes de humo o chispas temporales. Todo esto ocurre gracias a una máquina de estados especializada (`GameMode 0x0E`) que pausa al jugador hasta que la animación del mapa termina de revelarse.
