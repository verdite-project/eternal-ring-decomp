#include "common.h"
#include "game/enemy.h"

void Beholder_StepWrappedAngle(f32 *angle, f32 *rate, f32 limit) {
    f32 step;

    if (*rate < -limit) {
        step = -limit;
    } else if (*rate > limit) {
        step = limit;
    } else {
        step = *rate;
    }

    *angle += step * PI / 180.0f;
    while (*angle > PI) {
        *angle -= TWO_PI;
    }

    while (*angle < -PI) {
        *angle += TWO_PI;
    }

    *rate = step;
}
