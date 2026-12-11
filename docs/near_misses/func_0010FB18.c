/*
 * func_0010FB18 (0x10FB18): near 153 of 194.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_0010FB18.headers.diff.
 */
#include "common.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "game/math.h"

/* Projected points on the scratchpad, as 12.4 fixed point screen x, y and integer z. */
#define SPR_SCREEN0 ((void *)0x70000000)
#define SPR_SCREEN1 ((void *)0x70000010)
#define SPR_SCREEN2 ((void *)0x70000020)
#define SPR_SCREEN0_X (*(s32 *)0x70000000)
#define SPR_SCREEN0_Y (*(s32 *)0x70000004)
#define SPR_SCREEN0_Z (*(s32 *)0x70000008)
#define SPR_SCREEN1_X (*(s32 *)0x70000010)
#define SPR_SCREEN1_Y (*(s32 *)0x70000014)
#define SPR_SCREEN1_Z (*(s32 *)0x70000018)
#define SPR_SCREEN2_X (*(s32 *)0x70000020)
#define SPR_SCREEN2_Y (*(s32 *)0x70000024)
#define SPR_SCREEN2_Z (*(s32 *)0x70000028)

#define SCREEN_POINT_OUTSIDE(x, y, z) \
    ((x) < 0x6C00 || (x) > 0x9400 || (y) < 0x7880 || (y) > 0x8780 || (z) > 0xFFFFFF)

s32 func_0010FB18(ModelInstance *model) {
    sceVu0FVECTOR *point;
    s32 outside;
    s32 count;
    s32 n;

    count = 0;
    Vu0_LoadMatrix(model->view_mat);
    n = model->vmd_count / 3;
    point = model->vmd_data;
    do {
        VU0_PROJECT_TO_SCREEN3_BATCH(SPR_SCREEN0, SPR_SCREEN1, SPR_SCREEN2, point, point + 1, point + 2);
        outside = 0;
        if (SCREEN_POINT_OUTSIDE(SPR_SCREEN0_X, SPR_SCREEN0_Y, SPR_SCREEN0_Z)) {
            outside = 1;
        }
        count += outside;
        outside = 0;
        if (SCREEN_POINT_OUTSIDE(SPR_SCREEN1_X, SPR_SCREEN1_Y, SPR_SCREEN1_Z)) {
            outside = 1;
        }
        count += outside;
        outside = 0;
        if (SCREEN_POINT_OUTSIDE(SPR_SCREEN2_X, SPR_SCREEN2_Y, SPR_SCREEN2_Z)) {
            outside = 1;
        }
        count += outside;
        point += 3;
    } while (--n != 0);

    n = model->vmd_count % 3;
    while (n--) {
        Vu0_ProjectToScreen(SPR_SCREEN0, point);
        outside = 0;
        if (SCREEN_POINT_OUTSIDE(SPR_SCREEN0_X, SPR_SCREEN0_Y, SPR_SCREEN0_Z)) {
            outside = 1;
        }
        count += outside;
        point++;
    }

    return count == model->vmd_count;
}
