#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"

void Stalker_ChaseTarget(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 frame_pad[4]; /* never read: gives the retail stack frame size */
    f32 dist;
    f32 angle;
    f32 delta;
    f32 turn;
    f64 abs_delta;
    u16 frame;

    (void)frame_pad;
    if (ctrl->step_state == 0) {
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 5, 1, 0.3f) == 0) {
            return;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = entity_act_h_rand_signed_range_f32(
                D_0035BBEC * PI / 180.0f, D_0035BBEC * PI / 180.0f);
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = D_0035BBC8;
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = 0.0f;
    }

    dist = Vec_DistanceXZ(actor->pos, ctrl->target_pos);
    angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
    angle = angle - (s32)(angle / TWO_PI) * TWO_PI;
    delta = entity_act_h_wrap_angle_diff(angle - PI, actor->rot[1]);
    if (ctrl->step_timer >= 0x79) {
        turn = D_0035BBE4;
        if (!(delta >= 0.0f)) {
            turn = -turn;
        }

        func_00142788(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], turn, D_0035BC00);
    } else {
        Stalker_ScaleTurnSpeed(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], D_0035BBF8, D_0035BBFC);
    }

    frame = actor->bones[0].frame_timer;
    if (frame == 1) {
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = D_0035BBC0;
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = D_0035BBC4;
    } else if (frame == 0xC) {
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = D_0035BBC8;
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
    ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset *= ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0];
    if (ctrl->step_timer >= 0x79) {
        abs_delta = (f64)delta;
        if (abs_delta < 0.0) {
            abs_delta = -abs_delta;
        }

        if (abs_delta <= (f64)DEG_TO_RAD(30.0f) && dist <= D_0035BC08) {
            entity_w31_d_queue_step_handler(ctrl, map_w48_b_stalker_leap_attack);
        }
    }
}
