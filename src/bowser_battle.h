#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for Bowser battle scratch state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct BowserBattle_t {
    uint8& var14b0() { return bowserbattle_var14b0; }
    uint8& var14b1() { return bowserbattle_var14b1; }
    uint8& var14b2() { return bowserbattle_var14b2; }
    uint8& var14b3() { return bowserbattle_var14b3; }
    uint8& var14b4() { return bowserbattle_var14b4; }
    uint8& var14b5() { return bowserbattle_var14b5; }
    uint8& var14b6() { return bowserbattle_var14b6; }
    uint8& var14b7() { return bowserbattle_var14b7; }
    uint8& var14b8() { return bowserbattle_var14b8; }
    uint8& var14b9() { return bowserbattle_var14b9; }
    uint8& var14ba() { return bowserbattle_var14ba; }
    uint8& var14bb() { return bowserbattle_var14bb; }
    uint8& var14bc() { return bowserbattle_var14bc; }
};

extern BowserBattle_t bowserbattle;
