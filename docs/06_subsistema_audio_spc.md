# Subsistema de Audio (SPC700 Emulado)

El Super Nintendo tenía un procesador completamente independiente dedicado al audio, fabricado por Sony, llamado el **SPC700**. Este chip tenía su propia RAM de 64 KB, por lo que el juego principal (CPU) no podía reproducir sonidos directamente, sino que debía pedirle al SPC que lo hiciera.

## 1. Comunicación CPU-SPC

La comunicación entre el procesador principal y el SPC700 se realizaba a través de 4 "Puertos de Entrada/Salida" (I/O Ports).

En el código del port, esto se modela usando variables que simulan estos 4 puertos (mapeados en las direcciones de hardware `0x2140` a `0x2143`).
Cuando Mario salta, el código del juego escribe un valor (por ejemplo, el ID del efecto de salto) en uno de estos puertos:

```cpp
// variables.h
#define io_music_ch1 (*(uint8*)(g_ram+0x1DF9)) // Efectos y música general
#define io_music_ch2 (*(uint8*)(g_ram+0x1DFA)) // Sonidos del jugador
#define io_music_ch3 (*(uint8*)(g_ram+0x1DFB)) // Sonidos de items y enemigos
```

Al final del cuadro (frame), la función principal de comunicación se encarga de subir estos valores a los puertos simulados del chip de sonido.

## 2. El `SpcPlayer` (Reproductor en C++)

En un emulador tradicional de SNES, el chip SPC700 se emula por completo (ciclo a ciclo), lo cual es costoso.

En este port, para lograr mayor eficiencia y fidelidad, el subsistema de audio fue recreado como código nativo de C++ (`src/smw_spc_player.cpp`). Es decir, en lugar de emular el procesador original paso por paso para correr el código binario original de sonido, el desarrollador portó la lógica musical de SMW a C++. Este módulo es lo que llamamos el `SpcPlayer`.

## 3. La Clase Virtual de Audio (Refactorización POO)

Durante la **Fase 6 de Refactorización**, modernizamos la integración del `SpcPlayer`.

El código inicial agrupaba los punteros a funciones en un `struct` de C, lo cual era peligroso y limitante si queríamos soportar múltiples motores de audio de forma segura. Transformamos esto en una arquitectura orientada a objetos usando **C++ moderno**:

```cpp
class SpcPlayer {
public:
    virtual void initialize() = 0;
    virtual void gen_samples() = 0;
    virtual void upload(const uint8_t *data) = 0;
    virtual void copy_vars(bool copy_to_ram) = 0;
    // ... 
};
```

Actualmente el port soporta dos "Drivers" de audio herederos de esta clase base:
1. `class SmwSpcPlayer : public SpcPlayer`: El motor de audio y efectos de sonido de Super Mario World estándar.
2. `class SmasSpcPlayer : public SpcPlayer`: El motor de audio de Super Mario All-Stars.

El archivo `main.cpp` decide en tiempo de ejecución cuál instanciar basándose en los archivos del juego que encuentre y lo asigna al puntero global `g_spc_player`.

## 4. Generación de Muestras (Samples)

Dado que `SpcPlayer` es un programa de C++ corriendo dentro de otro, necesita comunicarse con SDL2 (la librería multiplataforma) para emitir audio real a los altavoces de tu computadora.

En cada cuadro del juego, la rutina principal llama a `g_spc_player->gen_samples()`. Esto invoca una función que simula el DSP (Digital Signal Processor), procesa los efectos de eco, paneo estéreo y mezcla los canales, y arroja un buffer de audio "crudo" (Raw Audio).
Ese buffer es inmediatamente inyectado al hilo de audio de SDL2 para ser reproducido sin retraso percibible.
