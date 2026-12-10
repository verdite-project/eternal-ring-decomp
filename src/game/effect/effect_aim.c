#include "common.h"
#include "include_asm.h"
#include "sdk/math.h"
#include "game/effect.h"

s32 Effect_TurnToward(f32 *pos, f32 *rot, f32 *target, f32 max_angle) {
    f32 angles[2];
    f32 delta;
    f32 raw;

    Effect_AimAngles(pos, target, &angles[0], &angles[1]);
    raw = angles[0] - rot[0];
    delta = raw - ((raw > PI) ? TWO_PI : ((raw < -PI) ? -TWO_PI : 0.0f));
    if (delta < max_angle && -max_angle < delta) {
        rot[0] = angles[0];
    } else if (delta > 0.0f) {
        rot[0] += max_angle;
    } else {
        rot[0] -= max_angle;
    }

    rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
    raw = angles[1] - rot[1];
    delta = raw - ((raw > PI) ? TWO_PI : ((raw < -PI) ? -TWO_PI : 0.0f));
    if (delta < max_angle && -max_angle < delta) {
        rot[1] = angles[1];
    } else if (delta > 0.0f) {
        rot[1] += max_angle;
    } else {
        rot[1] -= max_angle;
    }

    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);

    return 0;
}

void Effect_AimAngles(f32 *from, f32 *to, f32 *out_pitch, f32 *out_yaw) {
    f32 dx;
    f32 dz;
    f32 dy;

    dz = to[2] - from[2];
    dx = to[0] - from[0];
    dy = -(to[1] - from[1]);
    *out_yaw = atan2f(-dx, -dz);
    *out_pitch = atan2f(dy, sqrtf((dx * dx) + (dz * dz)));
}
