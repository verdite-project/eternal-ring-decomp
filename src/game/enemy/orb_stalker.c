#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/math.h"

void OrbStalker_Alert(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        Actor_PlaySfx(ctrl, 3);
        ctrl->step_state++;
    }

    entity_motion_op_b890(ctrl, 0xF, ctrl->step_timer, 0xA, 1, 0.2f);
    if (entity_w41_b_set_band_step_handler(ctrl, OrbStalker_StepTowardGoal,
                OrbStalker_StepTowardGoal, NULL, NULL, player_stalker_idle) != NULL) {
        return;
    }

    if (ctrl->step_timer >= 31) {
        entity_w41_b_set_band_step_handler(ctrl, OrbStalker_StepTowardGoal,
                OrbStalker_StepTowardGoal, OrbStalker_StepTowardGoal, player_stalker_idle,
                player_stalker_idle);
    }
}

static inline f32 OrbStalker_WrapYawInline(f32 angle) {
    angle += TWO_PI;
    angle -= (s32)(angle / TWO_PI) * TWO_PI;

    return angle - PI;
}

void OrbStalker_StepTowardGoal(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 goal[4];
    f32 diff[4];
    f32 delta;
    f32 turn;
    f64 abs_diff;
    f32 yaw_diff;
    ActorCtrl *peer;

    if (ctrl->step_state == 0) {
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 5, 1, 0.3f) == 0) {
            return;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer =
                entity_rand_range(orb_stalker_move_min_frames, orb_stalker_move_max_frames);
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = entity_act_h_rand_signed_range_f32(
                D_0035BBEC * PI / 180.0f, D_0035BBEC * PI / 180.0f);
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = 0.0f;
        if (entity_act_d_rand_percent() < 20) {
            Actor_PlaySfx(ctrl, 3);
        }

        ctrl->step_state++;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1] =
            ctrl->target_pos[0] - orb_stalker_goal_offset * cosf(PI / 2.0f - ctrl->target_rot[1]);
    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2] =
            ctrl->target_pos[2] - orb_stalker_goal_offset * sinf(PI / 2.0f - ctrl->target_rot[1]);
    goal[0] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1];
    goal[1] = actor->pos[1];
    goal[2] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2];
    goal[3] = 0.0f;
    if (Vec_DistanceXZ(actor->pos, goal) > orb_stalker_goal_radius) {
        delta = entity_act_h_wrap_angle_diff(
                OrbStalker_WrapYawInline(entity_calc_xz_yaw(actor->pos, goal)), actor->rot[1]);
        turn = D_0035BBE4;
        if (!(delta >= 0.0f)) {
            turn = -turn;
        }

        func_00142788(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], turn, orb_stalker_max_turn_deg);
    } else {
        Vector_Subtract(diff, ctrl->target_pos, actor->pos);
        if (diff[0] * actor->world_mat[2][0] + diff[2] * actor->world_mat[2][2] >= 0.0f) {
            peer = entity_w49_c_find_nearest_peer(ctrl, orb_stalker_peer_distance);
            if (peer != NULL) {
                delta = entity_act_h_wrap_angle_diff(
                        OrbStalker_WrapYawInline(entity_calc_xz_yaw(actor->pos, peer->actor->pos)),
                        actor->rot[1]);
                turn = D_0035BBE4;
                if (delta >= 0.0f) {
                    turn = -turn;
                }

                func_00142788(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], turn,
                        orb_stalker_max_turn_deg);
            } else {
                Stalker_ScaleTurnSpeed(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0],
                        orb_stalker_turn_decay, D_0035BBEC);
            }
        } else {
            delta = entity_act_h_wrap_angle_diff(
                    OrbStalker_WrapYawInline(entity_calc_xz_yaw(actor->pos, ctrl->target_pos)),
                    actor->rot[1]);
            turn = D_0035BBE4;
            if (delta >= 0.0f) {
                turn = -turn;
            }

            func_00142788(
                    &ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], turn, orb_stalker_max_turn_deg);
        }
    }

    switch (actor->bones[0].frame_timer) {
    case 0:
    case 10:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = orb_stalker_step_speed;
        break;
    default:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset *= orb_stalker_speed_decay;
        break;
    }

    actor->rot[1] += ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0];
    while (actor->rot[1] > PI) {
        actor->rot[1] -= TWO_PI;
    }

    while (actor->rot[1] < -PI) {
        actor->rot[1] += TWO_PI;
    }

    entity_w44_e_set_forward_velocity(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset);
    Vector_Add(actor->pos, actor->pos, ctrl->velocity);
    if (--ACTOR_WORK(ctrl, ActorWorkAim)->action_timer < 0 &&
            entity_motion_op_ba30(actor, 1) != 0) {
        actor->anim_flags &= ~1;
        switch (entity_ctrl_get_target_band(ctrl)) {
        case 0:
        case 1:
        case 2:
            yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
            abs_diff = yaw_diff;
            if (abs_diff < 0.0) {
                abs_diff = -abs_diff;
            }

            /* DEG_TO_RAD rounds both thresholds one float lower. */
            if (abs_diff < (160.0f * PI / 180.0f)) {
                abs_diff = yaw_diff;
                if (abs_diff < 0.0) {
                    abs_diff = -abs_diff;
                }

                if (!(abs_diff <= (20.0f * PI / 180.0f))) {
                    entity_w31_d_queue_step_handler(ctrl, player_stalker_hover_pause);
                    break;
                }
            }

            if (entity_act_d_rand_percent() < 20) {
                entity_w31_d_queue_step_handler(ctrl, OrbStalker_TurnToTarget);
            } else if (entity_motion_op_ba30(actor, 1) != 0) {
                entity_w31_d_queue_step_handler(ctrl, player_stalker_hover_pause);
            }

            break;
        case 3:
            entity_w31_d_queue_step_handler(ctrl, map_w48_b_stalker_spit_attack);
            break;
        case 4:
            entity_w31_d_queue_step_handler(ctrl, player_stalker_hover_pause);
            break;
        }
    }
}
