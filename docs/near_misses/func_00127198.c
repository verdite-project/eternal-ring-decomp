/*
 * func_00127198 (0x127198): near (one-register shift).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/entity.h"
#include "game/map.h"
#include "include_asm.h"

void func_00127198(void) {
    ModelInstance *slots;
    ModelInstance *model;
    Bone *bones;
    s32 i;

    slots = stage_model_slots;
    slots[1].flags |= 1;
    slots[1].rot[1] += 0.015f;
    slots[3].flags |= 1;
    slots[3].rot[1] -= 0.015f;
    slots[4].flags |= 1;
    slots[4].rot[1] -= 0.005f;
    slots[5].flags |= 1;
    slots[5].rot[1] += 0.005f;
    slots[6].flags |= 1;
    if (PI < slots[1].rot[1]) {
        slots[1].rot[1] -= TWO_PI;
    }
    if (slots[1].rot[1] < -PI) {
        slots[1].rot[1] += TWO_PI;
    }
    if (PI < slots[3].rot[1]) {
        slots[3].rot[1] -= TWO_PI;
    }
    if (slots[3].rot[1] < -PI) {
        slots[3].rot[1] += TWO_PI;
    }
    if (PI < slots[4].rot[1]) {
        slots[4].rot[1] -= TWO_PI;
    }
    if (slots[4].rot[1] < -PI) {
        slots[4].rot[1] += TWO_PI;
    }
    if (PI < slots[5].rot[1]) {
        slots[5].rot[1] -= TWO_PI;
    }
    if (slots[5].rot[1] < -PI) {
        slots[5].rot[1] += TWO_PI;
    }
    if (PI < slots[6].rot[1]) {
        slots[6].rot[1] -= TWO_PI;
    }
    if (slots[6].rot[1] < -PI) {
        slots[6].rot[1] += TWO_PI;
    }

    stage_prop_model_slots[1].flags |= 1;
    stage_prop_model_slots[2].flags |= 1;
    for (i = 0; i < 2; i++) {
        model = &stage_prop_model_slots[i + 1];
        bones = model->bones;
        if (i == 0) {
            bones[1].rot[1] += 0.01f;
            if (PI < bones[1].rot[1]) {
                bones[1].rot[1] -= TWO_PI;
            }
            if (bones[1].rot[1] < -PI) {
                bones[1].rot[1] += TWO_PI;
            }
            bones[2].rot[1] -= 0.01f;
            if (PI < bones[2].rot[1]) {
                bones[2].rot[1] -= TWO_PI;
            }
            if (bones[2].rot[1] < -PI) {
                bones[2].rot[1] += TWO_PI;
            }
            model->rot[2] -= 0.005f;
        } else {
            bones[1].rot[1] -= 0.01f;
            if (PI < bones[1].rot[1]) {
                bones[1].rot[1] -= TWO_PI;
            }
            if (bones[1].rot[1] < -PI) {
                bones[1].rot[1] += TWO_PI;
            }
            bones[2].rot[1] += 0.01f;
            if (PI < bones[2].rot[1]) {
                bones[2].rot[1] -= TWO_PI;
            }
            if (bones[2].rot[1] < -PI) {
                bones[2].rot[1] += TWO_PI;
            }
            model->rot[2] += 0.005f;
        }
        if (PI < model->rot[2]) {
            model->rot[2] -= TWO_PI;
        }
        if (model->rot[2] < -PI) {
            model->rot[2] += TWO_PI;
        }
    }

    model = &stage_actor_model_slots[2];
    model->bones[21].hidden = 1;
    model->bones[21].skip_anim = 1;
    entity_w31_a_update_actor_matrices(model);
    CALL_UNPROTOTYPED(void, Bone_AimAtPoint, (ModelInstance *, s32, s32, f32 *, AimLimits *, f64))(
            model, 0x15, 2, game_camera.pos, NULL, 1.0);
    entity_w31_a_update_actor_matrices(model);
    CALL_UNPROTOTYPED(void, Bone_AimAtPoint, (ModelInstance *, s32, s32, f32 *, AimLimits *, f64))(
            model, 0x15, 2, game_camera.pos, NULL, 1.0);
    entity_w31_a_update_actor_matrices(model);
    CALL_UNPROTOTYPED(void, Bone_AimAtPoint, (ModelInstance *, s32, s32, f32 *, AimLimits *, f64))(
            model, 0x15, 2, game_camera.pos, NULL, 1.0);
}

void func_001275B0(void) {
    gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 1);
    stage_actor_model_slots[1].flags |= 0x100;
    stage_actor_model_slots[2].flags |= 0x100;
    if (stage_actor_model_slots[1].pos[0] < -510.0f) {
        stage_actor_model_slots[1].flags |= 2;
    } else if (!(stage_actor_model_slots[1].flags & 1)) {
        stage_actor_model_slots[1].flags &= ~2;
    }

    if (stage_actor_model_slots[2].pos[0] < -510.0f) {
        stage_actor_model_slots[2].flags |= 2;
    } else {
        stage_actor_model_slots[2].flags &= ~2;
    }
}
