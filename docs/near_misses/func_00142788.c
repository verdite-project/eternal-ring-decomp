/*
 * func_00142788 (0x142788): near 2.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "game/enemy.h"

f32 func_00142788(f32 *speed, f32 accel_deg, f32 max_deg) {
    f32 limit;
    f32 value;

    value = *speed + (accel_deg * PI) / 180.0f;
    limit = (max_deg * PI) / 180.0f;
    if (value < -limit) { value = -limit; } else if (limit < value) { value = limit; }
    *speed = value;
    return value;
}
