#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/entity.h"
#include "game/math.h"

void Matrix_ToEulerZYX(f32 *out, sceVu0FMATRIX mat) {
    sceVu0FMATRIX work;
    f32 axis[4];
    f32 dir[4];
    s32 flip;
    f32 len;

    flip = 1;
    sceVu0CopyMatrix(work, mat);
    work[3][0] = 0.0f;
    work[3][1] = 0.0f;
    work[3][2] = 0.0f;
    work[3][3] = 0.0f;
    axis[0] = 1.0f;
    axis[1] = 0.0f;
    axis[2] = 0.0f;
    axis[3] = 0.0f;
    Vector_ApplyMatrix(dir, work, axis);
    if (!(dir[0] < 0.0f)) {
        flip = 0;
    }

    out[2] = atan2f(dir[1], dir[0]);
    len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1]);
    out[1] = atan2f(-dir[2], len);
    sceVu0RotMatrixZ(work, work, -out[2]);
    sceVu0RotMatrixY(work, work, -out[1]);
    axis[2] = 1.0f;
    axis[0] = 0.0f;
    axis[1] = 0.0f;
    axis[3] = 0.0f;
    Vector_ApplyMatrix(dir, work, axis);
    out[0] = atan2f(-dir[1], dir[2]);
    if (flip != 0) {
        out[0] = out[0] + PI;
        out[1] = PI - out[1];
        out[2] = out[2] + PI;
    }

    while (PI < out[0]) {
        out[0] -= TWO_PI;
    }

    while (out[0] < -PI) {
        out[0] += TWO_PI;
    }

    while (PI < out[1]) {
        out[1] -= TWO_PI;
    }

    while (out[1] < -PI) {
        out[1] += TWO_PI;
    }

    while (PI < out[2]) {
        out[2] -= TWO_PI;
    }

    while (out[2] < -PI) {
        out[2] += TWO_PI;
    }
}

void Matrix_ToEulerYZX(f32 *out, sceVu0FMATRIX mat) {
    sceVu0FMATRIX work;
    f32 axis[4];
    f32 dir[4];

    sceVu0CopyMatrix(work, mat);
    work[3][0] = 0.0f;
    work[3][1] = 0.0f;
    work[3][2] = 0.0f;
    work[3][3] = 0.0f;
    axis[0] = 1.0f;
    axis[1] = 0.0f;
    axis[2] = 0.0f;
    axis[3] = 0.0f;
    Vector_ApplyMatrix(dir, work, axis);
    out[1] = -atan2f(dir[2], dir[0]);
    out[2] = atan2f(dir[1], sqrtf(dir[0] * dir[0] + dir[2] * dir[2]));
    sceVu0RotMatrixY(work, work, -out[1]);
    sceVu0RotMatrixZ(work, work, -out[2]);
    axis[2] = 1.0f;
    axis[0] = 0.0f;
    axis[1] = 0.0f;
    axis[3] = 0.0f;
    Vector_ApplyMatrix(dir, work, axis);
    out[0] = atan2f(-dir[1], dir[2]);
    while (PI < out[0]) {
        out[0] -= TWO_PI;
    }

    while (out[0] < -PI) {
        out[0] += TWO_PI;
    }

    while (PI < out[1]) {
        out[1] -= TWO_PI;
    }

    while (out[1] < -PI) {
        out[1] += TWO_PI;
    }

    while (PI < out[2]) {
        out[2] -= TWO_PI;
    }

    while (out[2] < -PI) {
        out[2] += TWO_PI;
    }
}
