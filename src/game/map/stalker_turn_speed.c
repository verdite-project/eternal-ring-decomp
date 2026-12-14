#include "common.h"
#include "include_asm.h"
#include "game/map.h"

f32 func_00142788(f32 *speed, f32 accel_deg, f32 max_deg) {
    f32 current;
    f32 limit;
    f32 value;

    current = *speed;
    value = current + (accel_deg * PI) / 180.0f;
    limit = (max_deg * PI) / 180.0f;
    if (value < -limit) {
        value = -limit;
    } else if (limit < value) {
        value = limit;
    }

    current = value;
    *speed = current;

    return current;
}

INCLUDE_ASM(func_001427F0);
