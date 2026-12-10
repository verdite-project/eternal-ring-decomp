/* Map zone C guardian attack B, update, head aiming, and hit handler (0x00150D40 - 0x001511FF). */
#include "common.h"
#include "map/map_zone_c.h"
#include "math/vu0.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"

extern s32 effect_sfx_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern void entity_act_c_step_ctrl_masked(ActorCtrl *ctrl, s32 channel_mask);
// match: entity_util.h declares s16 wait_limit, but retail caller passes s32 without narrowing
extern void entity_set_step_state(ActorCtrl *ctrl, void *handler, s32 wait_limit);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, Bone *bone);
extern void func_0012EEB0(f32 *out_euler, sceVu0FMATRIX mat);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern s32 func_00151330(ActorCtrl *ctrl, s32 flag);
extern s32 map_w47_a_is_target_in_aim_cone(ActorCtrl *ctrl);
// match: caller passes s32 param_b without u16 narrowing matching retail callsite
extern void map_w35_i_fire_beam(ActorCtrl *ctrl, s32 param_a, s32 param_b, s32 param_c);

void map_zone_c_guardian_attack_b(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 target_band;
    f32 blend_speed;

    target_band = func_00151330(ctrl, ctrl->step_state != 0);
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
    /* fallthrough */
    case 1:
        blend_speed = 0.1f;
        entity_act_c_blend_or_play(ctrl, 3, 0xA, ctrl->step_timer, 0x28, blend_speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0x1E, blend_speed, 0) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        if (actor->bones[19].frame_timer == 0x14) {
            func_0012F9C0(ctrl, 3);
        }

        if (map_w47_a_is_target_in_aim_cone(ctrl) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->action_timer++;
        } else {
            ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
        }

        if (target_band < 3) {
            if (((f32)ctrl->step_timer >= D_0035BF30) ||
                    (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer >= (s32)D_0035BF2C)) {
                map_w35_i_fire_beam(ctrl, 0xB, 0x98, 1);
                entity_set_step_state(
                        ctrl, map_zone_c_guardian_idle, entity_rand_range(0x28, 0x50));
            }
        }

        break;
    }
}

void map_zone_c_guardian_update(ActorCtrl *ctrl, ModelInstance *actor) {
    ModelInstance *linked_actor;
    Bone *bones;

    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 4);
    if (ACTOR_WORK(ctrl, ActorWorkAim)->active_flag != 0) {
        Vec4 offset = D_00354A90;

        func_00130D68(actor, 5, 4, offset.vec, 0.0f);
    } else {
        entity_act_c_step_ctrl_masked(ctrl, 8);
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = 0.0f;
    }

    entity_act_h_ease_angle_toward(
            actor->bones[3].rot, ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2], D_0035BF54);
    map_zone_c_guardian_aim_head(actor, ACTOR_WORK(ctrl, ActorWorkAim)->move_speed);
    if (actor->anim_flags & 4) {
        bones = actor->bones;
        if ((bones[8].anim_id == 0) && (bones[8].frame_timer == 0x15)) {
            func_0012F9C0(ctrl, 2);
        }
    }

    linked_actor = ctrl->actor;
    if (linked_actor->clip_dist == 0.0f) {
        linked_actor->clip_dist = 500.0f;
    }

    if (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 != 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24--;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer++;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer++;
}

void map_zone_c_guardian_aim_head(ModelInstance *actor, f32 pitch_rad) {
    sceVu0FMATRIX basis_mat;
    sceVu0FMATRIX bone_mat;
    sceVu0FMATRIX rot_mat;
    sceVu0FVECTOR dir;
    sceVu0FVECTOR euler;
    s32 i;

    entity_w31_a_update_actor_matrices(actor);
    dir[0] = actor->world_mat[2][0];
    dir[2] = actor->world_mat[2][2];
    dir[1] = 0.0f;
    dir[3] = 0.0f;
    Vector_Normalize(basis_mat[2], dir);
    basis_mat[1][0] = 0.0f;
    basis_mat[1][1] = 1.0f;
    basis_mat[1][2] = 0.0f;
    basis_mat[1][3] = 0.0f;
    Vector_Cross(basis_mat[0], basis_mat[1], basis_mat[2]);
    sceVu0RotMatrixX(rot_mat, identity_matrix, pitch_rad);
    Matrix_Multiply(basis_mat, basis_mat, rot_mat);
    entity_act_h_transpose_matrix(bone_mat, &actor->bones[4]);
    Matrix_Multiply(basis_mat, bone_mat, basis_mat);
    func_0012EEB0(euler, basis_mat);
    for (i = 0; i < 4; i++) {
        entity_act_h_ease_angle_toward(&actor->bones[7].rot[i], euler[i], 1.0f);
        entity_act_h_ease_angle_toward(&actor->bones[11].rot[i], euler[i], 1.0f);
    }
}

void map_zone_c_guardian_on_hit(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
    }

    ctrl->velocity[1] += 0.1f;
    if (effect_sfx_and_step_motion(ctrl, 3, 0xB) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_zone_c_guardian_idle);
    }
}
