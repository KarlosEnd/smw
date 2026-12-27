#pragma once

#include "types.h"
#include "variables.h"

// Wrapper class for Sprite state.
// This allows us to transition from global arrays (SOA) to an OOP model (AOS)
// without breaking the underlying memory layout immediately.
struct Sprite {
    uint8 index;

    Sprite(uint8 k) : index(k) {}

    // ----------------------------------------------------
    // Accessors for global arrays
    // ----------------------------------------------------
    uint8& spriteid() { return spr_spriteid[index]; }
    uint8& yspeed() { return spr_yspeed[index]; }
    uint8& xspeed() { return spr_xspeed[index]; }
    uint8& table00c2() { return spr_table00c2[index]; }
    uint8& ypos_lo() { return spr_ypos_lo[index]; }
    uint8& xpos_lo() { return spr_xpos_lo[index]; }
    uint8& ypos_hi() { return spr_ypos_hi[index]; }
    uint8& xpos_hi() { return spr_xpos_hi[index]; }
    uint8& sub_ypos() { return spr_sub_ypos[index]; }
    uint8& sub_xpos() { return spr_sub_xpos[index]; }
    uint8& current_status() { return spr_current_status[index]; }
    uint8& table1504() { return spr_table1504[index]; }
    uint8& table1510() { return spr_table1510[index]; }
    uint8& table151c() { return spr_table151c[index]; }
    uint8& table1528() { return spr_table1528[index]; }
    uint8& table1534() { return spr_table1534[index]; }
    uint8& decrementing_table1540() { return spr_decrementing_table1540[index]; }
    uint8& decrementing_table154c() { return spr_decrementing_table154c[index]; }
    uint8& decrementing_table1558() { return spr_decrementing_table1558[index]; }
    uint8& decrementing_table1564() { return spr_decrementing_table1564[index]; }
    uint8& table1570() { return spr_table1570[index]; }
    uint8& table157c() { return spr_table157c[index]; }
    uint8& table1588() { return spr_table1588[index]; }
    uint8& table1594() { return spr_table1594[index]; }
    uint8& xoffscreen_flag() { return spr_xoffscreen_flag[index]; }
    uint8& decrementing_table15ac() { return spr_decrementing_table15ac[index]; }
    uint8& slope_surface_its_on() { return spr_slope_surface_its_on[index]; }
    uint8& table15c4() { return spr_table15c4[index]; }
    uint8& table15d0() { return spr_table15d0[index]; }
    uint8& no_level_collision_flag() { return spr_no_level_collision_flag[index]; }
    uint8& oamindex() { return spr_oamindex[index]; }
    uint8& table15f6() { return spr_table15f6[index]; }
    uint8& table1602() { return spr_table1602[index]; }
    uint8& table160e() { return spr_table160e[index]; }
    uint8& load_status_table_index() { return spr_load_status_table_index[index]; }
    uint8& table1626() { return spr_table1626[index]; }
    uint8& table1632() { return spr_table1632[index]; }
    uint8& decrementing_table163e() { return spr_decrementing_table163e[index]; }
    uint8& table164a() { return spr_table164a[index]; }
    uint8& property_bits1656() { return spr_property_bits1656[index]; }
    uint8& property_bits1662() { return spr_property_bits1662[index]; }
    uint8& property_bits166e() { return spr_property_bits166e[index]; }
    uint8& property_bits167a() { return spr_property_bits167a[index]; }
    uint8& property_bits1686() { return spr_property_bits1686[index]; }
    uint8& yoffscreen_flag() { return spr_yoffscreen_flag[index]; }
    uint8& table187b() { return spr_table187b[index]; }
    uint8& property_bits190f() { return spr_property_bits190f[index]; }
    
    // ----------------------------------------------------
    // High-level accessors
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

    void set_xypos(uint16 x, uint16 y) {
        set_xpos(x);
        set_ypos(y);
    }

    void add_xpos(uint16 x);
    void add_ypos(uint16 y);
    void add_xypos(uint16 x, uint16 y);
};


