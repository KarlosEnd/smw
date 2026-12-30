#include "level_collision.h"
#include "lunar_magic.h"
#include "misc_state.h"
#include "variables.h"

extern bool g_lunar_magic;
extern uint16 GetLevelLayoutPtr_Vertical(int i);
extern uint16 GetLevelLayoutPtr_Horizontal(int i);

namespace LevelCollision {
    uint16 GetMap16At(int32 world_x, int32 world_y) {
        if (world_x < 0 || world_y < 0)
            return 0x0025;

        const uint16 x = static_cast<uint16>(world_x);
        const uint16 y = static_cast<uint16>(world_y);
        const uint16 level_height = g_lunar_magic ? lm.level_height() : 0x1B0;
        const bool is_vertical = (misc.level_layout_flags() & 1) != 0;

        uint16 r0w = 0;
        if (is_vertical) {
            if (HIBYTE(x) >= 2 || HIBYTE(y) >= misc.screens_in_lvl())
                return 0x0025;
            r0w = GetLevelLayoutPtr_Vertical(HIBYTE(y)) +
                  ((y & 0xF0) | (static_cast<uint8>(x) >> 4) | (HIBYTE(x) << 8));
        } else {
            if (y >= level_height || HIBYTE(x) >= misc.screens_in_lvl())
                return 0x0025;
            r0w = GetLevelLayoutPtr_Horizontal(HIBYTE(x)) +
                  ((y & 0xF0) | (static_cast<uint8>(x) >> 4) | (HIBYTE(y) << 8));
        }

        if (r0w >= 0x10000)
            return 0x0025;

        uint8 lo = g_ram[r0w];
        uint8 hi = g_ram[0x10000 + r0w];
        return static_cast<uint16>((hi << 8) | lo);
    }

    bool IsSolidAt(int32 world_x, int32 world_y) {
        uint16 tile = GetMap16At(world_x, world_y);
        uint8 hi = static_cast<uint8>(tile >> 8);
        return hi >= 0x01;
    }

    bool IsFloorSolid(int32 x0, int32 x1, int32 y) {
        if (IsSolidAt(x0, y)) return true;
        if (x1 > x0 && IsSolidAt(x1, y)) return true;
        if (x1 - x0 > 16) {
            int32 mid = (x0 + x1) / 2;
            if (IsSolidAt(mid, y)) return true;
        }
        return false;
    }

    bool SetMap16At(int32 world_x, int32 world_y, uint16 tile_id) {
        if (world_x < 0 || world_y < 0)
            return false;

        const uint16 x = static_cast<uint16>(world_x);
        const uint16 y = static_cast<uint16>(world_y);
        const uint16 level_height = g_lunar_magic ? lm.level_height() : 0x1B0;
        const bool is_vertical = (misc.level_layout_flags() & 1) != 0;

        uint16 r0w = 0;
        if (is_vertical) {
            if (HIBYTE(x) >= 2 || HIBYTE(y) >= misc.screens_in_lvl())
                return false;
            r0w = GetLevelLayoutPtr_Vertical(HIBYTE(y)) +
                  ((y & 0xF0) | (static_cast<uint8>(x) >> 4) | (HIBYTE(x) << 8));
        } else {
            if (y >= level_height || HIBYTE(x) >= misc.screens_in_lvl())
                return false;
            r0w = GetLevelLayoutPtr_Horizontal(HIBYTE(x)) +
                  ((y & 0xF0) | (static_cast<uint8>(x) >> 4) | (HIBYTE(y) << 8));
        }

        if (r0w >= 0x10000)
            return false;

        g_ram[r0w] = static_cast<uint8>(tile_id & 0xFF);
        g_ram[0x10000 + r0w] = static_cast<uint8>((tile_id >> 8) & 0xFF);
        return true;
    }
}
