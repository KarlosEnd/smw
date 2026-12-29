# Subsistema de Sprites y Entidades (Inteligencia Artificial)

Super Mario World maneja decenas de enemigos y objetos en pantalla al mismo tiempo. Para entender cómo funciona el código, es necesario comprender las limitaciones originales del hardware de Super Nintendo y cómo se tradujeron a C++.

## 1. El Paradigma Original: Arrays Estructurados Paralelos (SOA)

El hardware original del SNES no conocía el concepto de "Objetos" o "Clases" de programación orientada a objetos. Toda la inteligencia artificial se corría en un bucle que iteraba a través de **ranuras** (slots). El SNES estándar permitía un límite máximo de **12 Sprites Normales** activos simultáneamente (las ranuras 0 a 11). 

En lugar de tener un `struct Goomba`, el juego poseía una gran cantidad de arreglos paralelos globales del tamaño de 12 ranuras (Structure of Arrays - SOA). Por ejemplo, en el código inicial de este port, uno podía encontrar variables como:
- `spr_x_low[k]`: Parte baja de la posición X del sprite en la ranura `k`.
- `spr_x_high[k]`: Parte alta de la posición X.
- `spr_y_low[k]`: Parte baja de la posición Y.
- `spr_y_high[k]`: Parte alta de la posición Y.
- `spr_speed_x[k]`: Velocidad horizontal.
- `spr_state[k]`: Estado del sprite (vivo, siendo pisado, asesinado por estrella, etc).

`k` era siempre el índice mágico de la ranura. Toda función de lógica o dibujo en `smw_02.cpp` y `smw_03.cpp` recibía `uint8 k`.

## 2. Refactorización a POO: La Clase `Entity`

Durante la **Fase 3 de Refactorización**, se realizó una masiva transformación arquitectónica en este port de C++. Todo el modelo SOA fue reemplazado y consolidado bajo un sistema de objetos formal (AOS).

Se introdujo el archivo `src/entity.h` que contiene el struct `Sprite` (y el equivalente polimórfico `Entity`).

### 2.1 El Wrapper `Sprite`
Las macros dispersas como `#define spr_x_low ((uint8*)(g_ram+0xE4))` fueron englobadas en métodos C++. 
Ahora, el arreglo global `sprites[k]` puede accederse de forma auto-documentada:
```cpp
sprites[k].xpos() // Recupera y consolida automáticamente _low y _high.
sprites[k].yspeed()
sprites[k].spriteid()
```
Esto eliminó miles de accesos directos crudos en el código, logrando que sea más legible y seguro de modificar.

### 2.2 Entidades Custom (`class Entity`)
El verdadero poder de esta refactorización es que ahora el motor de C++ puede registrar y mezclar lógica original del juego (legacy) con comportamientos personalizados puros de C++.

La clase `Entity` es una clase base virtual. Los modders pueden crear clases de C++ derivando de `Entity` (e.g., `class CustomBoss : public Entity`) y sobreescribir la función `Update()`. El gestor `EntityManager` se encarga de que, cada cuadro por segundo, los sprites antiguos del SNES y los nuevos objetos de C++ interactúen transparentemente en la memoria compartida de la emulación.

## 3. Tipos de Sprites en SMW

La arquitectura base maneja diversos "grupos" o bucles de sprites por separado para optimizar ciclos del procesador:

1. **Sprites Normales (0-11)**: Enemigos, hongos, estrellas, bloques de interrogación que rebotan, llaves, etc. Son los que poseen IA más compleja y manejan colisiones completas.
2. **Sprites Extendidos (0-9)**: Cosas como las bolas de fuego de Mario, huesos lanzados por Dry Bones, monedas voladoras. No colisionan con el terreno de forma pesada, son principalmente proyectiles.
3. **Sprites Menores**: Partículas, como el agua salpicando o el humo.
4. **Generadores (0-1)**: Objetos invisibles en el nivel que se encargan de generar (spawnear) otros sprites intermitentemente (Ej. los tubos verdes que escupen Bob-ombs, o el Bullet Bill cannon).
5. **Shooters**: Específicamente balas u objetos que salen de muros con trayectorias fijas.

## 4. OAM (Object Attribute Memory) y Gráficos
El SNES dibuja los sprites a la pantalla mediante una tabla llamada OAM (capacidad para 128 sprites de hardware de 8x8 o 16x16 píxeles cada uno). En el port, las rutinas de dibujo (que se encuentran al final de cada IA en `smw_02.cpp` y `smw_03.cpp`) escriben sus datos (Posición en pantalla, Tile a mostrar, Prioridad Z y Paleta) a la región de RAM emulada (Buffer de OAM).

Luego, el Subsistema de Video (PPU) en `smw_rtl.cpp` traduce ese buffer OAM simulado a texturas y llamadas de dibujado de SDL2 en la pantalla de la computadora.
