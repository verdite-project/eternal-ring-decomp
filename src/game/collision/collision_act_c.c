/* Serpent tail pitch easing and head target helpers (part 1: 0x0013FF70 - 0x0014024F). */
#include "common.h"
#include "collision/collision_act_c.h"
#include "math/vu0.h"
#include "sdk/libvu0.h"

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void ModelXform_BuildPartMatrix(void *unused, void *part, sceVu0FMATRIX out_mat);
extern void entity_actor_calc_local_delta(f32 *out_delta, void *actor, f32 *local_delta);
extern s32 debug_adjust_f32(u16 buttons, u16 inc_mask, u16 dec_mask, f32 *target, s32 wrap,
        f32 step, f32 min_val, f32 max_val);
extern f32 entity_act_h_step_angle_toward(f32 *value, f32 target, f32 rate);
extern void func_0012EBB0(f32 *out, sceVu0FMATRIX mat);
extern void func_0012EEB0(f32 *out, sceVu0FMATRIX mat);

s32 collision_act_c_ease_tail_pitch_zero(
        CollisionActCCtrl *ctrl, CollisionActCActor *actor, f32 rate) {
    f32 angles[4];
    sceVu0FMATRIX unused_mat;
    sceVu0FMATRIX bone_mat;
    s32 bone_idx;

    for (bone_idx = 0x11; bone_idx < 0x17; bone_idx++) {
        ModelXform_BuildPartMatrix(actor, &actor->model->bones[bone_idx], bone_mat);
        func_0012EBB0(angles, bone_mat);
        if (angles[0] != 0.0f) {
            if (entity_act_h_step_angle_toward(&angles[0], 0.0f, rate) == 0.0f) {
                angles[0] = 0.0f;
            }

            sceVu0RotMatrixX(bone_mat, identity_matrix, angles[0]);
            sceVu0RotMatrixY(bone_mat, bone_mat, angles[1]);
            func_0012EEB0(actor->model->bones[bone_idx].euler, bone_mat);
            if (angles[0] != 0.0f) {
                return 0;
            }
        }
    }

    return 1;
}

void collision_act_c_calc_head_target(
        f32 *out_pos, CollisionActCCtrl *ctrl, CollisionActCActor *actor) {
    f32 offset[4];

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 0.0f;
    if (Vec_DistanceXZ(ctrl->target_pos, actor->model->bones[17].mat[3]) < D_0035BB50) {
        offset[1] = -D_0035BB40;
        offset[2] = -D_0035BB44 * 0.5f;
    } else {
        offset[2] = -D_0035BB44;
    }

    Vector_ApplyMatrix(out_pos, actor->model->bones[23].mat, offset);
    Vector_Add(out_pos, out_pos, actor->model->bones[23].mat[3]);
    if (actor->pos[1] < out_pos[1]) {
        out_pos[1] = actor->pos[1];
    }
}

void collision_act_c_debug_move_head(
        f32 *out_pos, CollisionActCCtrl *ctrl, CollisionActCActor *actor) {
    f32 local_delta[4];
    f32 min_val;
    f32 max_val;

    local_delta[0] = 0.0f;
    local_delta[1] = 0.0f;
    local_delta[2] = 0.0f;
    local_delta[3] = 0.0f;
    min_val = D_0035BB84[0];
    max_val = D_0035BB88[0];
    debug_adjust_f32(
            pad_debug_buttons_held, 0x20, 0x80, &local_delta[0], 0, D_0035BB38, min_val, max_val);
    debug_adjust_f32(
            pad_debug_buttons_held, 0x200, 0x800, &local_delta[1], 0, D_0035BB38, min_val, max_val);
    debug_adjust_f32(
            pad_debug_buttons_held, 0x10, 0x40, &local_delta[2], 0, D_0035BB38, min_val, max_val);
    entity_actor_calc_local_delta(out_pos, actor, local_delta);
    Vector_Add(out_pos, out_pos, actor->model->bones[23].mat[3]);
}
