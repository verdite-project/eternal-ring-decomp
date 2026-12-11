/*
 * func_001418B8 (0x1418B8): near (25 short).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/math.h"

extern f32 D_0035BBB8;
extern f32 D_0035BBBC;
extern f32 D_0035BBD0;
extern f32 D_0035BBD4;
extern f32 D_0035BBD8;
extern f32 D_0035BBDC;
extern f32 D_0035BBE0;
extern f32 D_0035BBE8;
extern f32 D_0035BBF0;

void OrbStalker_Alert(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        Actor_PlaySfx(ctrl, 3);
        ctrl->step_state++;
    }

    entity_motion_op_b890(ctrl, 0xF, ctrl->step_timer, 0xA, 1, 0.2f);
    if (entity_w41_b_set_band_step_handler(
                ctrl, func_001418B8, func_001418B8, NULL, NULL, player_stalker_idle) != NULL) {
        return;
    }

    if (ctrl->step_timer >= 31) {
        entity_w41_b_set_band_step_handler(ctrl, func_001418B8, func_001418B8, func_001418B8,
                player_stalker_idle, player_stalker_idle);
    }
}

void func_001418B8(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 goal[4];
    f32 diff[4];
    f32 raw;
    f32 turn;
    f64 abs_diff;
    f32 yaw_diff;
    ActorCtrl *peer;

    if (ctrl->step_state == 0) {
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 5, 1, 0.3f) == 0) {
            return;
        }
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = entity_rand_range((s32)D_0035BBDC, (s32)D_0035BBE0);
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] =
                entity_act_h_rand_signed_range_f32(D_0035BBEC * PI / 180.0f, D_0035BBEC * PI / 180.0f);
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = 0.0f;
        if (entity_act_d_rand_percent() < 20) {
            Actor_PlaySfx(ctrl, 3);
        }
        ctrl->step_state++;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1] = ctrl->target_pos[0] - D_0035BBD4 * cosf(PI / 2.0f - ctrl->target_rot[1]);
    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2] = ctrl->target_pos[2] - D_0035BBD4 * sinf(PI / 2.0f - ctrl->target_rot[1]);
    goal[0] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1];
    goal[1] = actor->pos[1];
    goal[2] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2];
    goal[3] = 0.0f;
    if (Vec_DistanceXZ(actor->pos, goal) > D_0035BBD8) {
        turn = D_0035BBE4;
        raw = entity_calc_xz_yaw(actor->pos, goal) + TWO_PI;
        if (!(entity_act_h_wrap_angle_diff(raw - (s32)(raw / TWO_PI) * TWO_PI - PI, actor->rot[1]) >= 0.0f)) {
            turn = -turn;
        }
        func_00142788(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], turn, D_0035BBF0);
    } else {
        Vector_Subtract(diff, ctrl->target_pos, actor->pos);
        if (!(diff[0] * actor->world_mat[2][0] + diff[2] * actor->world_mat[2][2] >= 0.0f)) {
            turn = D_0035BBE4;
            raw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
            if (entity_act_h_wrap_angle_diff(raw - (s32)(raw / TWO_PI) * TWO_PI - PI, actor->rot[1]) >= 0.0f) {
                turn = -turn;
            }
            func_00142788(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], turn, D_0035BBF0);
        } else {
            peer = entity_w49_c_find_nearest_peer(ctrl, D_0035BBD0);
            if (peer != NULL) {
                turn = D_0035BBE4;
                raw = entity_calc_xz_yaw(actor->pos, peer->actor->pos) + TWO_PI;
                if (entity_act_h_wrap_angle_diff(raw - (s32)(raw / TWO_PI) * TWO_PI - PI, actor->rot[1]) >= 0.0f) {
                    turn = -turn;
                }
                func_00142788(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], turn, D_0035BBF0);
            } else {
                func_001427F0(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], D_0035BBE8, D_0035BBEC);
            }
        }
    }

    switch (actor->bones[0].frame_timer) {
    case 0:
    case 10:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = D_0035BBB8;
        break;
    default:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset *= D_0035BBBC;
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
    if (--ACTOR_WORK(ctrl, ActorWorkAim)->action_timer < 0 && entity_motion_op_ba30(actor, 1) != 0) {
        actor->anim_flags &= ~1;
        switch (entity_ctrl_get_target_band(ctrl)) {
        case 3:
            entity_w31_d_queue_step_handler(ctrl, map_w48_b_stalker_spit_attack);
            break;
        case 4:
            entity_w31_d_queue_step_handler(ctrl, player_stalker_hover_pause);
            break;
        default:
            yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
            abs_diff = yaw_diff;
            if (abs_diff < 0.0) {
                abs_diff = -abs_diff;
            }
            if (abs_diff < (f64)DEG_TO_RAD(160.0f)) {
                abs_diff = yaw_diff;
                if (abs_diff < 0.0) {
                    abs_diff = -abs_diff;
                }
                if (!(abs_diff <= (f64)DEG_TO_RAD(20.0f))) {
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
        }
    }
}
