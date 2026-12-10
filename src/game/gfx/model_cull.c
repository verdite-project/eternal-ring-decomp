#include "common.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"
#include "game/math.h"
#include "include_asm.h"

s32 ModelCull_Test(ModelInstance *model) {
    sceVu0IVECTOR screen;
    f32 dx;
    f32 dz;
    f32 dy;

    dx = game_camera.pos[0] - model->pos[0];
    if (!(dx > 0.0f)) {
        dx = -dx;
    }

    if (dx > D_0035B838) {
        model->flags |= 2;

        return 1;
    }

    dz = game_camera.pos[2] - model->pos[2];
    if (!(dz > 0.0f)) {
        dz = -dz;
    }

    if (dz > D_0035B838) {
        model->flags |= 2;

        return 1;
    }

    model->flags &= ~2;
    Matrix_Multiply(SPR_CULL_MATRIX, D_001FF240, model->world_mat);
    if (SPR_CULL_MATRIX_Z > 17010000.0f) {
        return 1;
    }

    if (SPR_CULL_MATRIX_Z > 16777400.0f) {
        if (SPR_CULL_MATRIX_X < -1024000.0f) {
            return 1;
        }

        if (SPR_CULL_MATRIX_X > 1024000.0f) {
            return 1;
        }
    }

    dx = dx * dx + dz * dz;
    if (dx > 1440000.0f) {
        CALL_UNPROTOTYPED(s32, Vu0_ProjectWorldToScreen, (void *, void *))(model->pos, screen);
        if (dx < 360000.0f) {
            if (screen[1] > 0x18000) {
                return 1;
            }

            if (screen[1] < -0x8000) {
                return 1;
            }

            if (screen[0] > 0x18000) {
                return 1;
            }

            if (screen[0] < -0x8000) {
                return 1;
            }
        } else if (dx > 3240000.0f) {
            if (screen[1] > 0xC000) {
                return 1;
            }

            if (screen[1] < 0) {
                return 1;
            }

            if (screen[0] > 0xC000) {
                return 1;
            }

            if (screen[0] < 0x4000) {
                return 1;
            }
        } else {
            if (screen[1] > 0x10000) {
                return 1;
            }

            if (screen[1] < 0) {
                return 1;
            }

            if (screen[0] > 0x10000) {
                return 1;
            }

            if (screen[0] < 0) {
                return 1;
            }
        }
    }

    dy = game_camera.pos[1] - model->pos[1];
    dx += dy * dy;
    if (D_0035B83C <= dx) {
        return 1;
    }

    return 0;
}

s32 ModelCull_TestWide(ModelInstance *model) {
    sceVu0IVECTOR screen;
    f32 dx;
    f32 dz;
    f32 dy;

    dx = game_camera.pos[0] - model->pos[0];
    if (!(dx > 0.0f)) {
        dx = -dx;
    }

    if (dx > D_0035B838) {
        model->flags |= 2;

        return 1;
    }

    dz = game_camera.pos[2] - model->pos[2];
    if (!(dz > 0.0f)) {
        dz = -dz;
    }

    if (dz > D_0035B838) {
        model->flags |= 2;

        return 1;
    }

    model->flags &= ~2;
    Matrix_Multiply(SPR_CULL_MATRIX, D_001FF240, model->world_mat);
    if (SPR_CULL_MATRIX_Z > 17010000.0f) {
        return 1;
    }

    if (SPR_CULL_MATRIX_Z > 16777400.0f) {
        if (SPR_CULL_MATRIX_X < -1024000.0f) {
            return 1;
        }

        if (SPR_CULL_MATRIX_X > 1024000.0f) {
            return 1;
        }
    }

    dx = dx * dx + dz * dz;
    if (dx > 1440000.0f) {
        CALL_UNPROTOTYPED(s32, Vu0_ProjectWorldToScreen, (void *, void *))(model->pos, screen);
        if (dx < 360000.0f) {
            if (screen[1] > 0x18000) {
                return 1;
            }

            if (screen[1] < -0x8000) {
                return 1;
            }

            if (screen[0] > 0x18000) {
                return 1;
            }

            if (screen[0] < -0x8000) {
                return 1;
            }
        } else if (dx > 5760000.0f) {
            if (screen[1] > 0xC000) {
                return 1;
            }

            if (screen[1] < 0x4000) {
                return 1;
            }

            if (screen[0] > 0xC000) {
                return 1;
            }

            if (screen[0] < 0x4000) {
                return 1;
            }
        } else {
            if (screen[1] > 0x14000) {
                return 1;
            }

            if (screen[1] < -0x4000) {
                return 1;
            }

            if (screen[0] > 0x14000) {
                return 1;
            }

            if (screen[0] < -0x4000) {
                return 1;
            }
        }
    }

    dy = game_camera.pos[1] - model->pos[1];
    dx += dy * dy;
    if (D_0035B83C <= dx) {
        return 1;
    }

    return 0;
}

s32 ModelCull_TestSmall(ModelInstance *model) {
    sceVu0IVECTOR screen;
    f32 dist;
    f32 dz;

    if (model->radius < 200.0f) {
        dist = game_camera.pos[0] - model->pos[0];
        dz = game_camera.pos[2] - model->pos[2];
        model->flags &= ~0x80;
        dist = dist * dist + dz * dz;
        if (dist > 1440000.0f) {
            CALL_UNPROTOTYPED(s32, Vu0_ProjectWorldToScreen, (void *, void *))(model->pos, screen);
            if ((f32)screen[2] > 18000000.0f) {
                return 1;
            }

            if (dist > 3240000.0f) {
                if (screen[1] > 0xC000) {
                    return 1;
                }

                if (screen[1] < 0x4000) {
                    return 1;
                }

                if (screen[0] > 0xC000) {
                    return 1;
                }

                if (screen[0] < 0x4000) {
                    return 1;
                }

                if ((f32)screen[2] < 0.0f) {
                    return 1;
                }

                if (dist > 12960000.0f) {
                    model->flags |= 0x80;
                }

                return 0;
            }

            if (screen[1] > 0x10000) {
                return 1;
            }

            if (screen[1] < 0) {
                return 1;
            }

            if (screen[0] > 0x10000) {
                return 1;
            }

            if (screen[0] < 0) {
                return 1;
            }
        }
    }

    return 0;
}
