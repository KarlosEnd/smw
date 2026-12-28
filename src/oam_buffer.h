#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for the SNES OAM buffer in g_ram.
// Keeps memory layout 100% identical to the original C code while eliminating
// raw oam_buf / oam_buf_ext / mirror_oamaddress_lo macro accesses across .cpp files.
struct OamBuffer_t {
    OamEnt* buf() { return oam_buf; }
    uint8* ext() { return oam_buf_ext; }
    uint8& mirror_address_lo() { return mirror_oamaddress_lo; }
    OamEnt* at(uint16 byte_off) { return reinterpret_cast<OamEnt*>(reinterpret_cast<uint8*>(oam_buf) + byte_off); }
};

extern OamBuffer_t oam_state;
