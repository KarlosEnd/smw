#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ wrapper for Cluster Sprite state (slots 0-19).
// Backed directly by g_ram arrays so memory layout, out-of-bounds behavior,
// and snapshot comparison remain 100% identical to the original C code.
struct ClusterSprite {
    uint8 index;

    explicit ClusterSprite(uint8 k) : index(k) {}

    // ----------------------------------------------------
    // Accessors for global g_ram arrays
    // ----------------------------------------------------
    uint8& spriteid() { return cluster_spr_spriteid[index]; }
    uint8& table0f4a() { return cluster_spr_table0f4a[index]; }
    uint8& table0f72() { return cluster_spr_table0f72[index]; }
    uint8& table0f86() { return cluster_spr_table0f86[index]; }
    uint8& table0f9a() { return cluster_spr_table0f9a[index]; }
    uint8& ypos_lo() { return cluster_spr_ypos_lo[index]; }
    uint8& xpos_lo() { return cluster_spr_xpos_lo[index]; }
    uint8& ypos_hi() { return cluster_spr_ypos_hi[index]; }
    uint8& xpos_hi() { return cluster_spr_xpos_hi[index]; }
    uint8& table1e52() { return cluster_spr_table1e52[index]; }
    uint8& table1e66() { return cluster_spr_table1e66[index]; }
    uint8& table1e7a() { return cluster_spr_table1e7a[index]; }
    uint8& table1e8e() { return cluster_spr_table1e8e[index]; }

    // ----------------------------------------------------
    // High-level position helpers
    // ----------------------------------------------------
    uint16 xpos() {
        return xpos_lo() | (xpos_hi() << 8);
    }

    void set_xpos(uint16 x) {
        xpos_lo() = x & 0xFF;
        xpos_hi() = x >> 8;
    }

    uint16 ypos() {
        return ypos_lo() | (ypos_hi() << 8);
    }

    void set_ypos(uint16 y) {
        ypos_lo() = y & 0xFF;
        ypos_hi() = y >> 8;
    }

    // ----------------------------------------------------
    // OOP behavior dispatch (implemented in smw_02.cpp)
    // ----------------------------------------------------
    void Update(uint8 id);
    void Update() { Update(spriteid()); }
};
