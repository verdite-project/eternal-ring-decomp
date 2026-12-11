/*
 * func_00126A78 (0x126A78): near 2 of 138.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/math.h"
#include "include_asm.h"

void func_00126A78(void) {
    ModelInstance *slot;
    s32 i;
    s32 j;

    slot = &stage_model_slots[0x145];
    if (D_0020006B[0] == 0) {
        gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 9);
        for (i = 0; i < 16; i++) {
            slot->flags |= 1;
            if (slot->pos[2] < -1400.0f) {
                slot->rot[0] += 0.02617994f;
            } else {
                slot->rot[0] = 0.0f;
            }

            slot->pos[2] -= 8.0f;
            if (slot->pos[2] < -1700.0f) {
                slot->pos[2] = 3000.0f;
            }

            ModelXform_BuildWorldMatrixScaled(slot, slot->pos, slot->rot, slot->scale);
            for (j = 0; j < slot->part_count; j++) {
                ModelXform_BuildPartMatrix(slot, &slot->bones[j], slot->bones[j].mat);
                Matrix_Multiply(slot->bones[j].mat, slot->world_mat, slot->bones[j].mat);
            }

            slot++;
        }
    } else {
        for (i = 0; i < 16; i++) {
            slot->rot[0] = 0.0f;
            slot->flags |= 1;
            slot->pos[2] = slot->info->pos[2];
            ModelXform_BuildWorldMatrixScaled(slot, slot->pos, slot->rot, slot->scale);
            for (j = 0; j < slot->part_count; j++) {
                ModelXform_BuildPartMatrix(slot, &slot->bones[j], slot->bones[j].mat);
                Matrix_Multiply(slot->bones[j].mat, slot->world_mat, slot->bones[j].mat);
            }

            slot++;
        }
    }
}

INCLUDE_ASM(func_00126CA0);

void func_00126E40(void) {
    ModelInstance *prop;
    s32 i;

    for (i = 0; i < 16; i++) {
        prop = &stage_prop_model_slots[i + 0x35];
        prop->rot[1] += 0.005f;
        if (PI < prop->rot[1]) {
            prop->rot[1] -= TWO_PI;
        }

        if (prop->rot[1] < -PI) {
            prop->rot[1] += TWO_PI;
        }
    }
}
