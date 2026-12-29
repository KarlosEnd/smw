#pragma once

#include "types.h"
#include "funcs.h"

// Engine-agnostic 2D axis-aligned bounding box for future decoupled physics
// and modloader collision checks.
struct Hitbox {
    int32 x;
    int32 y;
    int32 w;
    int32 h;

    // Modern exact AABB overlap test (no 8/16-bit wraparound quirks).
    bool Intersects(const Hitbox& other) const {
        return x < other.x + other.w &&
               x + w > other.x &&
               y < other.y + other.h &&
               y + h > other.y;
    }

    // Modern inclusive AABB overlap test matching SMW's edge-touch semantics
    // without SNES 8-bit/16-bit distance wraparound limits.
    bool OverlapsInclusive(const Hitbox& other) const {
        return x <= other.x + other.w &&
               x + w >= other.x &&
               y <= other.y + other.h &&
               y + h >= other.y;
    }

    // Extract the 'B' hitbox (r0/r8, r1/r9, r2, r3) from a legacy CollInfo.
    static Hitbox FromCollInfoB(const CollInfo& ci) {
        return Hitbox{
            static_cast<int32>(static_cast<int16>(ci.r0 | (ci.r8 << 8))),
            static_cast<int32>(static_cast<int16>(ci.r1 | (ci.r9 << 8))),
            static_cast<int32>(ci.r2),
            static_cast<int32>(ci.r3),
        };
    }

    // Extract the 'A' hitbox (r4/r10, r5/r11, r6, r7) from a legacy CollInfo.
    static Hitbox FromCollInfoA(const CollInfo& ci) {
        return Hitbox{
            static_cast<int32>(static_cast<int16>(ci.r4 | (ci.r10 << 8))),
            static_cast<int32>(static_cast<int16>(ci.r5 | (ci.r11 << 8))),
            static_cast<int32>(ci.r6),
            static_cast<int32>(ci.r7),
        };
    }

    // Exact legacy SMW clipping helpers (delegate to original bank 03 math).
    static void GetMarioClipping(CollInfo* ci) {
        StandardSpriteToSpriteCollisionChecks_GetMarioClipping(ci);
    }

    static void GetSpriteClippingA(int32 k, CollInfo* ci) {
        StandardSpriteToSpriteCollisionChecks_GetSpriteClippingA(k, ci);
    }

    static void GetSpriteClippingB(int32 k, CollInfo* ci) {
        StandardSpriteToSpriteCollisionChecks_GetSpriteClippingB(k, ci);
    }

    // Modern Hitbox-based contact check (inclusive edge-touch, no 127px cap).
    static bool CheckContact(const CollInfo* ci) {
        return FromCollInfoB(*ci).OverlapsInclusive(FromCollInfoA(*ci));
    }

    // Legacy compatibility wrapper.
    static bool CheckContactLegacy(CollInfo* ci) {
        return CheckContact(ci);
    }
};
