/* Colossus callbacks and bone transform helpers (0x00143EB8 - 0x001440A0). */
#include "common.h"
#include "collision/collision_ops.h"
#include "math/vu0.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/entity.h"

extern s32 effect_burst_run(void *ctrl, void *target);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern s32 entity_play_sfx_1c4(void *ctrl);
extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *bone);
// match: retail func_0012EEB0 takes 2 args
extern void func_0012EEB0(f32 *out, sceVu0FMATRIX mat);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void func_00143480(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_w47_j_colossus_update_bone_fx(void *actor, s32 *timer, s32 bone_idx, f32 *offset);
// match: caller forwards implicit $a0 ctrl into bone_fx_release_all
extern void bone_fx_release_all(void);

void colossus_update(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
    if (entity_w31_d_get_step_handler(ctrl) != ctrl->on_damage) {
        colossus_update_bone_fx(ctrl, actor);
    }
}

void colossus_on_die_fx(void) {
    bone_fx_release_all();
}

void colossus_on_push(ActorCtrl *ctrl, ModelInstance *actor) {
    colossus_set_core_visible(actor, 1);
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, func_00143480);
    }
}

void colossus_on_wake(ActorCtrl *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == colossus_idle_sleep) {
        entity_play_sfx_1c4(ctrl);
        entity_w31_d_queue_step_handler(ctrl, func_00143480);
    }
}

void colossus_on_death(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        bone_fx_release_all();
    }

    effect_burst_run(ctrl, actor);
}

void colossus_set_core_visible(ModelInstance *actor, s32 hidden) {
    actor->bones[13].skip_anim = (u32)hidden < 1;
}

void colossus_aim_core_bone(ModelInstance *actor, f32 yaw) {
    sceVu0FMATRIX rot_mat;
    sceVu0FMATRIX bone_mat;

    sceVu0RotMatrixY(rot_mat, identity_matrix, yaw);
    Vector_Copy(rot_mat[3], actor->bones[13].mat[3]);
    entity_act_h_transpose_matrix(bone_mat, &actor->bones[4]);
    Matrix_Multiply(rot_mat, bone_mat, rot_mat);
    func_0012EEB0(actor->bones[13].rot, rot_mat);
}

void colossus_update_bone_fx(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_w31_a_update_actor_matrices(actor);
    map_w47_j_colossus_update_bone_fx(
            actor, &ACTOR_WORK(ctrl, ActorWorkAim)->move_timer, 9, D_0032FEE0);
    map_w47_j_colossus_update_bone_fx(
            actor, &ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer, 0x13, D_0032FEF0);
}
