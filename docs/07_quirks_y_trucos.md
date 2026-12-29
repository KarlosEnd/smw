# Quirks, Trucos y Advertencias (La Biblia del Modder)

El motor de Super Mario World es una maravilla de la ingeniería de software de 1990, pero debido a las severas limitaciones técnicas de la época, los desarrolladores tuvieron que tomar "atajos" sucios o usar trucos no convencionales para ahorrar memoria y ciclos de CPU. Al modificar este motor, es vital conocer estos trucos para evitar corromper la memoria del juego.

## 1. El Reúso de Memoria (Unión Clandestina)

En lenguajes modernos, si tienes dos variables distintas, les das dos nombres distintos. En Super Mario World, si dos objetos *nunca existen al mismo tiempo*, se usa la misma dirección de memoria para guardar sus datos y ahorrar RAM.

**Ejemplo Crítico:** Las variables de los Sprites `table1504`, `table151c`, `table1528`... etc.
- Si un sprite es un Caparazón de Koopa, `table1528` puede almacenar su contador de resurrección (cuánto tiempo falta para que el Koopa salga del caparazón).
- Pero si el sprite es un Yoshi, la misma variable `table1528` guarda un flag que indica si Yoshi se ha tragado a un enemigo.
- Si el sprite es el Jefe Reznor, la misma `table1528` indica cuántas plataformas quedan.

**Advertencia a Modders:** ¡Cuidado al agregar nueva inteligencia artificial! Nunca asumas que las variables auxiliares (`tableXXXX`) están limpias. Siempre debes inicializarlas en el ciclo de *Spawn*.

## 2. Los Tiempos de los Temporizadores (Timers)

Existen múltiples variables dedicadas a ser "Temporizadores decrementales". Su peculiaridad es que se restan a sí mismas en cada frame (cada 1/60 de segundo) **automáticamente** en el bucle principal (`smw_00.cpp`), y se detienen al llegar a `0`.

Si un modder intenta hacer `timer_blue_pswitch--;` manualmente en su script de IA, el temporizador decrecerá a doble velocidad, o provocará comportamientos erráticos (underflow) si no checa que no esté en `0` antes de restar. Deja que el sistema reste los timers por ti.

## 3. El Índice Secreto `k`

A lo largo del código (en los `smw_01.cpp` y similares), notarás que las funciones exigen el pase de un parámetro `uint8 k`. Esta es la ranura (Slot) del Sprite activo.
Aunque hemos encapsulado a las Entidades en clases orientadas a objetos, internamente `Entity` sigue sabiendo en qué ranura `k` vive. Es crucial no mezclar operaciones de una entidad instanciada en la ranura 3 con arrays dependientes de la ranura 5. Usa siempre los métodos de clase `this->metodo()`.

## 4. El Salto de Pared (Walljump) Oculto

¿Sabías que Super Mario World posee físicas reales de *Walljump*? Fueron programadas pero nunca utilizadas en el diseño de niveles.
El bloque de código está desactivado por un macro en `lm.cpp` (usado primariamente por Lunar Magic). El hack del salto de pared puede reactivarse, pero tiene un quirk infame: interfiere con las físicas de rebote de las tortugas si no se activan también ciertas banderas de colisión (flags) del jugador.

## 5. El "Sub-Píxel" de las Físicas de Mario

Para que el movimiento se sienta tan preciso, Mario no se mueve en píxeles enteros. Sus coordenadas de posición tienen una parte baja y una parte alta.

La posición X de Mario no es simplemente `uint16 xpos`.
Es la combinación de `player.xpos()` (el píxel entero en pantalla) y `player.sub_xpos()` (la fracción de píxel, `1/256`).
Cuando la velocidad X (`player.xspeed()`) se aplica en cada frame, primero se suma a `sub_xpos`. Si `sub_xpos` supera `255` (Overflow), entonces `xpos` aumenta en 1 píxel visual.

**Regla de Oro:** Si intentas teletransportar a Mario o empujarlo fuertemente, **debes limpiar su velocidad y subpíxeles** a `0`, de lo contrario, la fricción residual causará que Mario se deslice misteriosamente un píxel extra después de teletransportarse.
