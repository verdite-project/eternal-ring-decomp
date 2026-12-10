#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/entity.h"
#include "game/math.h"

s32 Aim_ClampDirection(
        f32 *out_vec, f32 *in_vec, f32 pitch_min, f32 pitch_max, f32 yaw_min, f32 yaw_max) {
    f32 angles[2];
    sceVu0FMATRIX rot_mat;
    s32 clamped;

    clamped = 0;
    angles[0] = atan2f(-in_vec[1], sqrtf(in_vec[0] * in_vec[0] + in_vec[2] * in_vec[2]));
    angles[1] = atan2f(in_vec[0], in_vec[2]);
    if (angles[0] < pitch_min) {
        angles[0] = pitch_min;
        clamped = 1;
    }

    if (pitch_max < angles[0]) {
        angles[0] = pitch_max;
        clamped = 1;
    }

    if (angles[1] < yaw_min) {
        angles[1] = yaw_min;
        clamped = 1;
    }

    if (yaw_max < angles[1]) {
        angles[1] = yaw_max;
        clamped = 1;
    }

    if (clamped != 0) {
        sceVu0RotMatrixX(rot_mat, identity_matrix, angles[0]);
        sceVu0RotMatrixY(rot_mat, rot_mat, angles[1]);
        Vector_Scale(out_vec, rot_mat[2],
                sqrtf(in_vec[0] * in_vec[0] + in_vec[1] * in_vec[1] + in_vec[2] * in_vec[2]));
    }

    return clamped;
}
