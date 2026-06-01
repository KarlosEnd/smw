# Documentación de Peculiaridades del Código (Quirks)

Este documento sirve como bitácora para registrar comportamientos inusuales, anti-patrones y trucos de memoria presentes en el código fuente descompilado de SNES de Super Mario World. **Cualquier refactorización debe tener en cuenta estas reglas para no romper la ejecución del juego.**

## 1. Accesos Fuera de Límite (Out-Of-Bounds) en Arreglos de Sprites
**Contexto**: El hardware original limitaba fuertemente la memoria y los ciclos de CPU, por lo que el código frecuentemente utiliza arreglos globales (ej. `spr_spriteid`, `spr_xpos_lo`, `spr_ypos_lo`) con una capacidad "lógica" de 12 slots (índices del 0 al 11).
**Problema**: Ciertas rutinas iteran intencionalmente con un índice mayor a 11 (ej. 15) o envían valores fuera de rango para acceder a porciones adyacentes de la memoria (`g_ram`).
**Regla de Refactorización**: 
- **NO** instanciar los wrappers de C++ como arreglos estáticos de tamaño fijo (`Sprite sprites[12]`) si las rutinas de movimiento aún están acopladas. 
- En su lugar, el acceso orientado a objetos debe resolverse de forma dinámica usando referencias directas a `g_ram` o instanciando el wrapper *al vuelo* pasándole el índice (ej. `Sprite(k).xpos()`).

## 2. Casting de Tipos y Punteros ROM
**Contexto**: Muchas variables apuntan a la RAM (`g_ram`) o a direcciones ROM de la SNES nativa (ej. `0x028000`).
**Problema**: En arquitecturas de 64-bits en C++, no se puede simplemente "apuntar" a una dirección absoluta o castear un entero de 32-bits (LongPtr) directamente a un puntero sin pasar por funciones traductoras como `RomPtr()` o `IndirPtr()`.
**Regla de Refactorización**:
- Respetar los wrappers `ReadReg`, `WriteReg` y las conversiones de apuntadores de `common_rtl.cpp`.

## 3. Uso de Variables Globales Temporales (Scratch RAM)
**Contexto**: Macros como `temp8a`, `ci.r0`, o `temp14b0` funcionan como registros de propósito general.
**Problema**: Su estado no persiste de forma aislada y es sobrescrito por casi cualquier subsistema.
**Regla de Refactorización**:
- Al transformar código a POO, debemos reemplazar estos temporales compartidos por variables locales a la función (C++ locals) siempre que no sean utilizados como valores de retorno ocultos o traspasados a llamadas anidadas profundamente.
