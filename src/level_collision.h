#pragma once

#include "types.h"

// Side-effect-free Map16 terrain queries for modern dynamic entities (Etapa B)
// and Lua modding API (smw.level.get_tile / smw.level.is_solid).
namespace LevelCollision {
    // Returns the 16-bit Map16 tile ID at world pixel coordinates (world_x, world_y).
    // Returns 0x0025 (air) if outside level bounds.
    uint16 GetMap16At(int32 world_x, int32 world_y);

    // Returns true if the Map16 tile at (world_x, world_y) is solid ground/block/wall.
    bool IsSolidAt(int32 world_x, int32 world_y);

    // Returns true if any horizontal sample along [x0, x1] at row y is solid.
    bool IsFloorSolid(int32 x0, int32 x1, int32 y);

    // Writes a 16-bit Map16 tile ID at world pixel coordinates (world_x, world_y),
    // using the exact same screen/tile addressing as GetMap16At().
    // Returns false if out of bounds.
    bool SetMap16At(int32 world_x, int32 world_y, uint16 tile_id);
}
