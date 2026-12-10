#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"
#include "game/script.h"
#include "sdk/math.h"

void Guard_ShieldTurn(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 from[4];
    f32 dir[4];
    f32 goal[4];
    f32 facing[4];
    f32 moved[4];
    f32 raw;
    f32 angle;
    f32 len_facing;
    f32 len_moved;
    f32 scale;
    f64 abs_delta;

    switch (ctrl->step_state) {
    case 0:
        entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
        ctrl->step_timer = 0;
        ctrl->step_state = 1;
        break;
    case 1:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2] = ctrl->target_pos[0];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = ctrl->target_pos[2];
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x14, 0, 0.15f) != 0) {
            if (actor->bones[16].frame_timer == 0x11) {
                Actor_PlaySfxRange(ctrl, 3, D_0035BAC0);
            }

            if (actor->bones[16].frame_timer < 0x55) {
                entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack,
                        script_behav_guard_patrol, NULL, NULL, NULL);
                break;
            }

            script_behav_set_shield_flag(ctrl, 1);
        }

        if (entity_motion_op_ba30(actor, 9) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state = 2;
        }

        break;
    case 2:
        from[0] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2];
        from[1] = ctrl->target_pos[1];
        from[2] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset;
        from[3] = 0.0f;
        Vector_Subtract(dir, ctrl->target_pos, from);
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2] = (s32)ctrl->target_pos[0];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = (s32)ctrl->target_pos[2];
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = dir[0];
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = dir[2];
        Vector_Scale(dir, dir, ACTOR_WORK(ctrl, ActorWorkAim)->move_speed);
        Vector_Add(goal, ctrl->target_pos, dir);
        raw = entity_calc_xz_yaw(actor->pos, goal) + TWO_PI;
        angle = raw - (s32)(raw / TWO_PI) * TWO_PI - PI;
        while (angle > PI) {
            angle -= TWO_PI;
        }

        while (angle < -PI) {
            angle += TWO_PI;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = actor->rot[1];
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0x28;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1] =
                entity_act_h_wrap_angle_diff(angle, actor->rot[1]);
        ctrl->step_timer = 0;
        abs_delta = (f64)ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1];
        if (abs_delta < 0.0) {
            abs_delta = -abs_delta;
        }

        if (abs_delta > (f64)DEG_TO_RAD(15.0f)) {
            ctrl->step_state = 3;
            entity_motion_op_b540(actor, 0xA, 0);
        } else {
            actor->rot[1] = angle;
            ctrl->step_state = 4;
        }

        break;
    case 3:
        if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0],
                    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1], ctrl->step_timer,
                    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state = 4;
        }

        break;
    case 4:
        if (entity_motion_op_b890(ctrl, 0xB, ctrl->step_timer, 0xA, 0, 0.25f) != 0 &&
                actor->bones[16].frame_timer >= 0x16) {
            script_behav_drop_shield(ctrl, 0.0f);
            ctrl->step_timer = 0;
            ctrl->step_state = 5;
        }

        break;
    case 5:
        if (ctrl->step_timer >= 0x3D) {
            facing[0] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0];
            facing[1] = 0.0f;
            facing[2] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1];
            facing[3] = 0.0f;
            moved[0] = ctrl->target_pos[0] - ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2];
            moved[1] = 0.0f;
            moved[2] = ctrl->target_pos[2] - ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset;
            moved[3] = 0.0f;
            len_facing = sqrtf(facing[0] * facing[0] + facing[2] * facing[2]);
            len_moved = sqrtf(moved[0] * moved[0] + moved[2] * moved[2]);
            if (len_facing > 1.0f) {
                scale = len_moved / len_facing;
                ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = scale;
                if (facing[0] * moved[0] + facing[1] * moved[1] + facing[2] * moved[2] < 0.0f) {
                    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = -scale;
                }
            } else {
                ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = 1.0f;
            }

            entity_w31_d_queue_step_handler(ctrl, script_behav_guard_patrol);
        }

        break;
    }
}
