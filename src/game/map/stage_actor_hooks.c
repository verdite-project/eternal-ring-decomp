#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/map.h"

/* retail calls it with no prototype in scope */
extern s32 entity_w31_a_update_actor_matrices(ModelInstance *actor);
/* retail calls it with no prototype in scope (the rate goes over as a double) */
extern void Bone_AimAtPoint(
        ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, ...);

void func_00127198(void) {
    ModelInstance *model;
    s32 i;

    stage_model_slots[1].flags |= 1;
    stage_model_slots[1].rot[1] += 0.015f;
    stage_model_slots[3].flags |= 1;
    stage_model_slots[3].rot[1] -= 0.015f;
    stage_model_slots[4].flags |= 1;
    stage_model_slots[4].rot[1] -= 0.005f;
    stage_model_slots[5].flags |= 1;
    stage_model_slots[5].rot[1] += 0.005f;
    stage_model_slots[6].flags |= 1;
    if (PI < stage_model_slots[1].rot[1]) {
        stage_model_slots[1].rot[1] -= TWO_PI;
    }

    if (stage_model_slots[1].rot[1] < -PI) {
        stage_model_slots[1].rot[1] += TWO_PI;
    }

    if (PI < stage_model_slots[3].rot[1]) {
        stage_model_slots[3].rot[1] -= TWO_PI;
    }

    if (stage_model_slots[3].rot[1] < -PI) {
        stage_model_slots[3].rot[1] += TWO_PI;
    }

    if (PI < stage_model_slots[4].rot[1]) {
        stage_model_slots[4].rot[1] -= TWO_PI;
    }

    if (stage_model_slots[4].rot[1] < -PI) {
        stage_model_slots[4].rot[1] += TWO_PI;
    }

    if (PI < stage_model_slots[5].rot[1]) {
        stage_model_slots[5].rot[1] -= TWO_PI;
    }

    if (stage_model_slots[5].rot[1] < -PI) {
        stage_model_slots[5].rot[1] += TWO_PI;
    }

    if (PI < stage_model_slots[6].rot[1]) {
        stage_model_slots[6].rot[1] -= TWO_PI;
    }

    if (stage_model_slots[6].rot[1] < -PI) {
        stage_model_slots[6].rot[1] += TWO_PI;
    }

    stage_prop_model_slots[1].flags |= 1;
    stage_prop_model_slots[2].flags |= 1;
    model = &stage_prop_model_slots[1];
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            model->bones[1].rot[1] += 0.01f;
            if (PI < model->bones[1].rot[1]) {
                model->bones[1].rot[1] -= TWO_PI;
            }

            if (model->bones[1].rot[1] < -PI) {
                model->bones[1].rot[1] += TWO_PI;
            }

            model->bones[2].rot[1] -= 0.01f;
            if (PI < model->bones[2].rot[1]) {
                model->bones[2].rot[1] -= TWO_PI;
            }

            if (model->bones[2].rot[1] < -PI) {
                model->bones[2].rot[1] += TWO_PI;
            }

            model->rot[2] -= 0.005f;
            if (PI < model->rot[2]) {
                model->rot[2] -= TWO_PI;
            }

            if (model->rot[2] < -PI) {
                model->rot[2] += TWO_PI;
            }
        } else {
            model->bones[1].rot[1] -= 0.01f;
            if (PI < model->bones[1].rot[1]) {
                model->bones[1].rot[1] -= TWO_PI;
            }

            if (model->bones[1].rot[1] < -PI) {
                model->bones[1].rot[1] += TWO_PI;
            }

            model->bones[2].rot[1] += 0.01f;
            if (PI < model->bones[2].rot[1]) {
                model->bones[2].rot[1] -= TWO_PI;
            }

            if (model->bones[2].rot[1] < -PI) {
                model->bones[2].rot[1] += TWO_PI;
            }

            model->rot[2] += 0.005f;
            if (PI < model->rot[2]) {
                model->rot[2] -= TWO_PI;
            }

            if (model->rot[2] < -PI) {
                model->rot[2] += TWO_PI;
            }
        }

        model++;
    }

    model = &stage_actor_model_slots[2];
    model->bones[21].hidden = 1;
    model->bones[21].skip_anim = 1;
    entity_w31_a_update_actor_matrices(model);
    Bone_AimAtPoint(model, 0x15, 2, game_camera.pos, NULL, 1.0);
    entity_w31_a_update_actor_matrices(model);
    Bone_AimAtPoint(model, 0x15, 2, game_camera.pos, NULL, 1.0);
    entity_w31_a_update_actor_matrices(model);
    Bone_AimAtPoint(model, 0x15, 2, game_camera.pos, NULL, 1.0);
}

void func_001275B0(void) {
    GsVram_ShiftDown(0x3240, 0x80, 0x80, 0x13, 1);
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
