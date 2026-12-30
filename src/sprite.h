#pragma once

#include <vector>
#include "types.h"

// Full Array-of-Structs (AOS) representation of a single SMW sprite slot.
// Completely decoupled from g_ram[12] so every one of the 201 vanilla sprites
// works identically beyond slot 11.
struct SpriteSlot {
    uint8 spriteid = 0;
    uint8 yspeed = 0;
    uint8 xspeed = 0;
    uint8 table00c2 = 0;
    uint8 ypos_lo = 0;
    uint8 xpos_lo = 0;
    uint8 ypos_hi = 0;
    uint8 xpos_hi = 0;
    uint8 sub_ypos = 0;
    uint8 sub_xpos = 0;
    uint8 current_status = 0;
    uint8 table1504 = 0;
    uint8 table1510 = 0;
    uint8 table151c = 0;
    uint8 table1528 = 0;
    uint8 table1534 = 0;
    uint8 decrementing_table1540 = 0;
    uint8 decrementing_table154c = 0;
    uint8 decrementing_table1558 = 0;
    uint8 decrementing_table1564 = 0;
    uint8 table1570 = 0;
    uint8 table157c = 0;
    uint8 table1588 = 0;
    uint8 table1594 = 0;
    uint8 xoffscreen_flag = 0;
    uint8 decrementing_table15ac = 0;
    uint8 slope_surface_its_on = 0;
    uint8 table15c4 = 0;
    uint8 table15d0 = 0;
    uint8 no_level_collision_flag = 0;
    uint8 oamindex = 0;
    uint8 table15f6 = 0;
    uint8 table1602 = 0;
    uint8 table160e = 0;
    uint8 load_status_table_index = 0;
    uint8 table1626 = 0;
    uint8 table1632 = 0;
    uint8 decrementing_table163e = 0;
    uint8 table164a = 0;
    uint8 property_bits1656 = 0;
    uint8 property_bits1662 = 0;
    uint8 property_bits166e = 0;
    uint8 property_bits167a = 0;
    uint8 property_bits1686 = 0;
    uint8 yoffscreen_flag = 0;
    uint8 table187b = 0;
    uint8 property_bits190f = 0;
};

// Dynamic std::vector backing store (no fixed 12 or 64 cap; grows on demand).
extern std::vector<SpriteSlot> g_sprite_slots;
extern std::vector<uint8> g_spr_decrementing_table1fe2;
extern std::vector<uint8> g_spr_unused_table1fd6;

namespace SpritePool {
    // Truly dynamic sprite pool backed by std::vector with int32 slot IDs.
    // Zero artificial 12, 64, 127, or 255 limit!
    static constexpr size_t kInitialSlots = 16;
    static constexpr int32 kNoSlot = -1;
    // Dedicated sprite slot status for unified custom (Lua/Scripted) entities.
    // Unused in vanilla SMW (0x07 was a no-op):
    //   - Non-zero, so vanilla free-slot allocators (AllocateSlot, FindFree*,
    //     LoadOneSprite, SpawnBounceSprite) NEVER steal a custom entity's slot.
    //   - < 8, so vanilla status == 8 / >= 8 loops never mutate or OOB-index
    //     kSprStatus08SpriteNormalPtrs[0xFF] on a custom entity.
    static constexpr uint8 kStatusCustomEntity = 0x07;

    inline size_t Count() { return g_sprite_slots.size(); }
    inline int32 LastIndex() { return static_cast<int32>(g_sprite_slots.size()) - 1; }

    void Initialize();
    void EnsureSize(size_t needed);
    // Returns a free slot index >= 0 (growing the pool dynamically if needed).
    int32 AllocateSlot(bool prefer_extended = true);
}

// OOP Sprite accessor backed by dynamic g_sprite_slots (AOS, decoupled from g_ram[12]).
struct Sprite {
    int32 index;

    Sprite(int32 k) : index(k) {
        if (g_sprite_slots.empty())
            SpritePool::Initialize();
        if (index < 0)
            index = 0;
        if (static_cast<size_t>(index) >= g_sprite_slots.size())
            SpritePool::EnsureSize(static_cast<size_t>(index) + 1);
    }

    uint8& spriteid() { return g_sprite_slots[index].spriteid; }
    uint8& yspeed() { return g_sprite_slots[index].yspeed; }
    uint8& xspeed() { return g_sprite_slots[index].xspeed; }
    uint8& table00c2() { return g_sprite_slots[index].table00c2; }
    uint8& ypos_lo() { return g_sprite_slots[index].ypos_lo; }
    uint8& xpos_lo() { return g_sprite_slots[index].xpos_lo; }
    uint8& ypos_hi() { return g_sprite_slots[index].ypos_hi; }
    uint8& xpos_hi() { return g_sprite_slots[index].xpos_hi; }
    uint8& sub_ypos() { return g_sprite_slots[index].sub_ypos; }
    uint8& sub_xpos() { return g_sprite_slots[index].sub_xpos; }
    uint8& current_status() { return g_sprite_slots[index].current_status; }
    uint8& table1504() { return g_sprite_slots[index].table1504; }
    uint8& table1510() { return g_sprite_slots[index].table1510; }
    uint8& table151c() { return g_sprite_slots[index].table151c; }
    uint8& table1528() { return g_sprite_slots[index].table1528; }
    uint8& table1534() { return g_sprite_slots[index].table1534; }
    uint8& decrementing_table1540() { return g_sprite_slots[index].decrementing_table1540; }
    uint8& decrementing_table154c() { return g_sprite_slots[index].decrementing_table154c; }
    uint8& decrementing_table1558() { return g_sprite_slots[index].decrementing_table1558; }
    uint8& decrementing_table1564() { return g_sprite_slots[index].decrementing_table1564; }
    uint8& table1570() { return g_sprite_slots[index].table1570; }
    uint8& table157c() { return g_sprite_slots[index].table157c; }
    uint8& table1588() { return g_sprite_slots[index].table1588; }
    uint8& table1594() { return g_sprite_slots[index].table1594; }
    uint8& xoffscreen_flag() { return g_sprite_slots[index].xoffscreen_flag; }
    uint8& decrementing_table15ac() { return g_sprite_slots[index].decrementing_table15ac; }
    uint8& slope_surface_its_on() { return g_sprite_slots[index].slope_surface_its_on; }
    uint8& table15c4() { return g_sprite_slots[index].table15c4; }
    uint8& table15d0() { return g_sprite_slots[index].table15d0; }
    uint8& no_level_collision_flag() { return g_sprite_slots[index].no_level_collision_flag; }
    uint8& oamindex() { return g_sprite_slots[index].oamindex; }
    uint8& table15f6() { return g_sprite_slots[index].table15f6; }
    uint8& table1602() { return g_sprite_slots[index].table1602; }
    uint8& table160e() { return g_sprite_slots[index].table160e; }
    uint8& load_status_table_index() { return g_sprite_slots[index].load_status_table_index; }
    uint8& table1626() { return g_sprite_slots[index].table1626; }
    uint8& table1632() { return g_sprite_slots[index].table1632; }
    uint8& decrementing_table163e() { return g_sprite_slots[index].decrementing_table163e; }
    uint8& table164a() { return g_sprite_slots[index].table164a; }
    uint8& property_bits1656() { return g_sprite_slots[index].property_bits1656; }
    uint8& property_bits1662() { return g_sprite_slots[index].property_bits1662; }
    uint8& property_bits166e() { return g_sprite_slots[index].property_bits166e; }
    uint8& property_bits167a() { return g_sprite_slots[index].property_bits167a; }
    uint8& property_bits1686() { return g_sprite_slots[index].property_bits1686; }
    uint8& yoffscreen_flag() { return g_sprite_slots[index].yoffscreen_flag; }
    uint8& table187b() { return g_sprite_slots[index].table187b; }
    uint8& property_bits190f() { return g_sprite_slots[index].property_bits190f; }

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
