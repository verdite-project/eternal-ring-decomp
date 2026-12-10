/* Vector distance, angle computation, step smoothing, and actor scoring helpers. */
#include "math/vec_math.h"
#include "math/vu0.h"
#include "sdk/math.h"
#include "game/math.h"
#include "actor.h"

f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b) {
    f32 diff[4];

    Vector_Subtract(diff, pos_a, pos_b);

    return sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]);
}

f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b) {
    f32 diff[4];

    Vector_Subtract(diff, pos_a, pos_b);

    return sqrtf(diff[0] * diff[0] + diff[2] * diff[2]);
}

f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b) {
    f32 diff[4];

    Vector_Subtract(diff, pos_a, pos_b);

    return atan2f(diff[0], diff[2]);
}

f32 Vec_AnglePitch(f32 *pos_a, f32 *pos_b) {
    f32 diff[4];

    Vector_Subtract(diff, pos_a, pos_b);

    return atan2f(diff[1], sqrtf(diff[0] * diff[0] + diff[2] * diff[2]));
}

void Math_StepTowardZero(f32 *value, f32 offset) {
    f32 cur;

    cur = *value;
    if (cur - offset < D_0035B94C[0]) {
        *value = cur + 0.01f;
    } else {
        *value = cur - 0.01f;
    }
}

void Vu0_SetModelMatrix(void *matrix, void *vec) {
    Vu0_LoadMatrix(world_view_matrix);
    Vu0_ProjectToScreen(vec, matrix);
}

s32 Actor_SelectBestSlot(ModelInstance *actor) {
    s16 *scores;
    s32 best_idx;
    s32 i;
    s32 best_score;

    scores = MODEL_SCORES(actor);
    best_idx = 0;
    best_score = scores[0];
    for (i = 1; i < 7; i++) {
        if (best_score < scores[i]) {
            best_score = scores[i];
            best_idx = i;
        }
    }

    return best_idx;
}
