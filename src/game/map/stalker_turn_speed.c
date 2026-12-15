#include "common.h"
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

f32 Stalker_ScaleTurnSpeed(f32 *speed, f32 scale, f32 min_deg) {
    f32 current;
    f32 limit;
    f32 value;
    f32 result;

    current = *speed;
    limit = (min_deg * PI) / 180.0f;
    value = current * scale;
    result = limit <= value ? value : (value <= -limit ? value : (value < 0.0f ? -limit : limit));
    current = result;
    *speed = current;

    return current;
}
