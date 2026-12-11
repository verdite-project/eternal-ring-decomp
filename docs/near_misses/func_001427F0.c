/*
 * func_001427F0 (0x1427F0): near ~17.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "game/enemy.h"

void func_00142788(f32 *speed, f32 accel_deg, f32 max_deg) {
    f32 limit;
    f32 value;

    value = *speed + (accel_deg * PI) / 180.0f;
    limit = (max_deg * PI) / 180.0f;
    if (value < -limit) {
        value = -limit;
    } else if (limit < value) {
        value = limit;
    }
    *speed = value;
}

f32 func_001427F0(f32 *speed, f32 scale, f32 min_deg) {
    f32 limit;
    f32 value;
    f32 result;

    limit = (min_deg * PI) / 180.0f;
    value = *speed * scale;
    if (limit <= value) { } else if (value <= -limit) { } else if (value < 0.0f) { value = -limit; } else { value = limit; }
    *speed = value;
    return value;
}
