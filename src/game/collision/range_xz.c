#include "common.h"
#include "actor.h"
#include "game/collision.h"

s32 Model_IsBeyondRangeXZ(ModelInstance *model, f32 *point, f32 range) {
    f32 dx;
    f32 dz;

    dx = point[0] - model->pos[0];
    dz = point[2] - model->pos[2];
    if (range < dx) {
        return 1;
    }

    if (dx < -range) {
        return 1;
    }

    if (range < dz) {
        return 1;
    }

    if (dz < -range) {
        return 1;
    }

    return range * range < dx * dx + dz * dz;
}
