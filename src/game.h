#pragma once

#include "types.h"
#include "game_modes.h"

// High-level OOP facade for the main game loop and mode state machine.
// Delegates directly to the existing g_ram-backed routines so behavior
// remains 100% identical to C.
struct Game {
    static GameMode CurrentMode();
    static void SetMode(GameMode mode);
    static void ProcessMode();
    static void RunOneFrame();
    static void PollInputs();
};
