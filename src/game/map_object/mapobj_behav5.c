/* Drake aim target, breath emission, and leap movement helpers (0x0014FBA0 - 0x0014FE00). */
#include "common.h"
#include "map_object/mapobj_behav.h"
#include "entity/entity_ctrl.h"
#include "math/vu0.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map_object.h"
#include "game/math.h"

extern s32 entity_motion_op_b890(ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags,
        f32 speed); // match: retail caller passes 6 args
extern void entity_act_h_rot_matrix_x(sceVu0FMATRIX out_mat, Bone *bone, f32 angle);

void mapobj_drake_set_aim_target(ActorCtrl *ctrl, f32 y_offset) {
    f32 *target = ctrl->target_pos;

    ACTOR_WORK(ctrl, ActorWorkAim)->phase = 1;
    ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = target[0];
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = target[1];
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = target[2];
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = y_offset;
}

void mapobj_drake_emit_breath(ActorCtrl *ctrl, ModelInstance *actor) {
    sceVu0FMATRIX mats[2];
    f32 dir[4];

    entity_act_h_rot_matrix_x(mats[1], &actor->bones[8],
            ((D_0035BF0C * PI) / 180.0f) * ACTOR_WORK(ctrl, ActorWorkAim)->move_speed);
    Vector_Scale(dir, mats[1][2], -1.0f);
    entity_ctrl_spawn_bone_offset_fx(ctrl, 0xA8, 0, 8, dir, D_0035BF14, D_0035BF18);
}

s32 mapobj_leap_move_step(ActorCtrl *ctrl, ModelInstance *actor, MapObjBehavMoveCfg *move_cfg) {
    ctrl->reset_flag = 0;
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = actor->pos[0];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1] = actor->pos[1];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2] = actor->pos[2];
        Vector_Copy(ctrl->velocity, move_cfg->vel);
        ctrl->gravity = move_cfg->rise_accel;
        ctrl->step_state += 1;
    /* fallthrough */
    case 1:
        entity_motion_op_b890(ctrl, move_cfg->rise_anim, ctrl->step_timer, 0xA, 0, 0.2f);
        ctrl->velocity[1] += ctrl->gravity;
        actor->pos[1] += ctrl->velocity[1];
        ACTOR_WORK(ctrl, ActorWorkAim)->height_offset += ctrl->velocity[1];
        entity_actor_move_strafe(actor, ctrl->velocity[0], ctrl->velocity[2]);
        if (ACTOR_WORK(ctrl, ActorWorkAim)->max_height <= actor->pos[1]) {
            actor->pos[1] = ACTOR_WORK(ctrl, ActorWorkAim)->max_height;
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        return 0;
    case 2:
        if (entity_motion_op_b890(ctrl, move_cfg->fall_anim, ctrl->step_timer, 0xA, 0, 0.2f) != 0) {
            f32 start_pos[4];

            start_pos[0] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0];
            start_pos[1] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1];
            start_pos[2] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2];
            start_pos[3] = 0.0f;
            move_cfg->dist_xz = Vec_DistanceXZ(start_pos, actor->pos);

            return 1;
        }

        return 0;
    default:
        return 0;
    }
}

s32 mapobj_behav_get_default_mode(void) {
    return 2;
}
