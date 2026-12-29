# Subsistema del Jugador (Player)

El Subsistema del Jugador controla todo lo relacionado con Mario y Luigi. Su código original estaba altamente disperso a lo largo de varios bancos de memoria (especialmente `smw_00.cpp` y `smw_01.cpp`), lo que dificultaba su comprensión. En esta etapa, el código ha sido refactorizado para utilizar programación orientada a objetos (POO) parcial, agrupando su estado bajo un único paraguas.

## 1. El Objeto Proxy `Player_t` (`player.h`)

En el motor puro de SNES, el jugador no existía como un concepto de objeto. Sus atributos estaban esparcidos en la RAM:
- `0x94`: Posición X
- `0x96`: Posición Y
- `0x71`: Estado del Jugador (Montando a Yoshi, Volando, etc.)
- `0x7B`/`0x7D`: Velocidades X/Y.

Durante la **Fase 2 de Refactorización**, creamos el struct proxy `Player_t`. Este objeto envuelve estas llamadas de memoria crudas mediante métodos de C++.

Por ejemplo, antes el código modificaba la velocidad así:
```c
*(uint8*)(g_ram + 0x7B) = 30; // Establecer velocidad X a 30
```
Ahora se hace mediante el proxy, lo cual hace el código auto-documentado y limpio:
```cpp
player.xspeed() = 30;
```

Toda la base de datos de atributos del jugador se encuentra mapeada en `src/player.h`. La instancia global se llama `player` y se utiliza en casi todo el juego (`player.xpos()`, `player.ypos()`, etc.).

## 2. Máquina de Estados del Jugador

Super Mario World utiliza un complejo sistema de estados para gestionar el comportamiento y físicas de Mario/Luigi. La variable fundamental que dicta en qué estado se encuentra el jugador es `player.current_state()` (`g_ram+0x71`).

Estados principales:
- `00`: Normal (caminando, saltando o en caída libre).
- `01`: Volando con la capa.
- `02`: Trepando (enredaderas, rejas).
- `03`: Nadando (bajo el agua).
- `04`: Caminando por una tubería invertida.
- `07`: Animación de muerte (saltando al vacío / "Game Over").
- `0B`: Montando un Yoshi (físicas alteradas, saltos más altos).

A su vez, este estado interactúa de forma constante con los **Bloques y Colisiones**. Las variables `blocked_flags()` almacenan si el jugador tiene terreno arriba, abajo, a la izquierda o derecha en este mismo frame.

### 2.1 Animaciones de Mario

El motor determina qué cuadro (frame) de gráfico dibujar basándose en múltiples factores:
- `player.current_power_up()`: Pequeño (0), Grande (1), Capa (2), Flor de Fuego (3).
- `player.walking_frame()`: Ciclo de animación al moverse horizontalmente.
- `player.in_air_flag()`: ¿Está saltando o cayendo? Modifica el sprite activo.
- `player.facing_direction()`: Dirección hacia la que mira (0 = derecha, 1 = izquierda).

## 3. Desacoplamiento Hacia el Multijugador (Context Switching)

El port fue refactorizado a `Player_t` en preparación para el multijugador concurrente.

Dado que todo el código del motor está fuertemente atado a llamar a `player.xpos()` y afectar la RAM en la posición `0x94`, para lograr que hayan 4 jugadores en pantalla simultáneos, utilizaremos una técnica de rotación (**Context Switching**):

1. **PlayerSession**: Cada jugador real tendrá un buffer privado en C++ guardando sus propias versiones de la posición, estado, y velocidades.
2. Cada "Frame de Juego", la computadora cargará los datos del Jugador 1 a la variable global de RAM de `Player_t`.
3. Ejecutará toda la física del Jugador 1 (la cual cree que es el único jugador).
4. El juego extraerá el nuevo estado modificado y lo guardará en el buffer del Jugador 1.
5. Luego hará lo mismo para el Jugador 2, 3 y 4.
6. Finalmente se dibuja a todos.

Gracias a la encapsulación de `Player_t`, todo el código subyacente interactúa de manera controlada y este "cambio de contexto" de memoria puede realizarse velozmente sin modificar las complejas rutinas de física del juego de SNES.
