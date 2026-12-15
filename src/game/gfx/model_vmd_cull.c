#include "common.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"
#include "game/math.h"

static inline s32 ModelCull_PointOutsideInline(s32 i) {
    s32 outside = 0;

    if (SPR_SCREEN_VERTS[i][0] < 0x6C00 || SPR_SCREEN_VERTS[i][0] > 0x9400 ||
            SPR_SCREEN_VERTS[i][1] < 0x7880 || SPR_SCREEN_VERTS[i][1] > 0x8780 ||
            SPR_SCREEN_VERTS[i][2] > 0xFFFFFF) {
        outside = 1;
    }

    return outside;
}

s32 ModelCull_AllVmdPointsOutside(ModelInstance *model) {
    sceVu0FVECTOR *point;
    u32 count;
    sceVu0IVECTOR *screen = SPR_SCREEN_VERTS;
    s32 n;

    count = 0;
    Vu0_LoadMatrix(model->view_mat);
    n = model->vmd_count / 3;
    point = model->vmd_data;
    /* The first batch is unconditional, so the VMD must contain at least three points. */
    do {
        VU0_PROJECT_TO_SCREEN3_BATCH(screen, screen + 1, screen + 2, point, point + 1, point + 2);
        count += ModelCull_PointOutsideInline(0);
        count += ModelCull_PointOutsideInline(1);
        count += ModelCull_PointOutsideInline(2);
        point += 3;
    } while (--n != 0);

    for (n = model->vmd_count % 3 - 1; n != -1; n--) {
        Vu0_ProjectToScreen(screen, point);
        count += ModelCull_PointOutsideInline(0);
        point++;
    }

    return count == model->vmd_count;
}
