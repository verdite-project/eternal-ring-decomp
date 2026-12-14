/* Sentinel turn and hop: turns to the target yaw over a timed ease, then hops sideways and picks
   the next attack by the target band. */
#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"
#include "sdk/math.h"

void Sentinel_TurnAndHop(ActorCtrl *ctrl, ModelInstance *actor) {
    f64 abs_turn;
    s32 anim;

    switch (ctrl->step_state) {
    case 0:
        while (ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw > PI) {
            ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw -= TWO_PI;
        }

        while (ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw < -PI) {
            ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw += TWO_PI;
        }

        if (entity_act_d_abs_angle_diff(actor->rot[1],
                    ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw) <= 10.0f * PI / 180.0f) {
            ctrl->step_state = 3;
        } else {
            ACTOR_WORK(ctrl, ActorWorkBeam)->start_yaw = actor->rot[1];
            ACTOR_WORK(ctrl, ActorWorkBeam)->turn_frames =
                    (ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase != 0) ? 24 : 30;
            ACTOR_WORK(ctrl, ActorWorkBeam)->turn_delta = entity_act_h_wrap_angle_diff(
                    ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw, actor->rot[1]);
            abs_turn = ACTOR_WORK(ctrl, ActorWorkBeam)->turn_delta;
            if (abs_turn < 0.0) {
                abs_turn = -abs_turn;
            }

            if (abs_turn > (f64)HALF_PI) {
                ACTOR_WORK(ctrl, ActorWorkBeam)->turn_delta =
                        (ACTOR_WORK(ctrl, ActorWorkBeam)->turn_delta < -HALF_PI)
                                ? -HALF_PI
                                : ((ACTOR_WORK(ctrl, ActorWorkBeam)->turn_delta > HALF_PI)
                                                  ? HALF_PI
                                                  : ACTOR_WORK(ctrl, ActorWorkBeam)->turn_delta);
            }

            if (ACTOR_WORK(ctrl, ActorWorkBeam)->turn_delta >= 0.0f) {
                anim = (ACTOR_WORK(ctrl, ActorWorkBeam)->turn_side != 0) ? 12 : 13;
            } else {
                anim = (ACTOR_WORK(ctrl, ActorWorkBeam)->turn_side != 0) ? 10 : 11;
            }

            entity_motion_op_b540(actor, anim, 0);
            ctrl->step_state++;
        }

        ctrl->step_timer = 0;
        break;
    case 1:
        actor->rot[1] = ACTOR_WORK(ctrl, ActorWorkBeam)->start_yaw;
        actor->rot[1] += ACTOR_WORK(ctrl, ActorWorkBeam)->turn_delta *
                         entity_act_d_sin_quarter_turn(
                                 ctrl->step_timer, ACTOR_WORK(ctrl, ActorWorkBeam)->turn_frames);
        if (ctrl->step_timer < ACTOR_WORK(ctrl, ActorWorkBeam)->turn_frames) {
            return;
        }

        if (actor->rot[1] != ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw) {
            if (ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase != 0) {
                model_w41_d_sentinel_start_dash(ctrl, ACTOR_WORK(ctrl, ActorWorkBeam)->dash_count);

                return;
            }

            entity_w31_d_queue_step_handler(ctrl, Sentinel_TurnAndHop);

            return;
        }

        ctrl->wait_timer = entity_rand_range(10, 30);
        ctrl->step_state++;
        break;
    case 2:
        ctrl->wait_timer--;
        if (ctrl->wait_timer < 0) {
            ctrl->step_state++;
        }

        break;
    case 3:
        ctrl->step_timer = 0;
        if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0 &&
                entity_w30_e_is_point_in_front(actor, ctrl->anchor_pos) == 0) {
            ACTOR_WORK(ctrl, ActorWorkBeam)->dash_count = 0;
            ctrl->step_state = 5;
            break;
        }

        ACTOR_WORK(ctrl, ActorWorkBeam)->hop_anim =
                (ACTOR_WORK(ctrl, ActorWorkBeam)->turn_side != 0) ? 8 : 9;
        ACTOR_WORK(ctrl, ActorWorkBeam)->turn_side =
                ACTOR_WORK(ctrl, ActorWorkBeam)->turn_side == 0;
        entity_w31_a_actor_forward_offset(ctrl->velocity, actor, 50.0f);
        entity_motion_op_b540(actor, ACTOR_WORK(ctrl, ActorWorkBeam)->hop_anim, 0);
        ctrl->step_timer = 0;
        ctrl->step_state++;
        break;
    case 4:
        entity_act_h_ease_angle_toward(
                &actor->rot[1], ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw, 30.0f);
        entity_actor_move_forward(actor, sinf((f32)ctrl->step_timer * PI / 10.0f) * 8.5f);
        if (ctrl->step_timer < 10) {
            return;
        }

        ctrl->step_state++;
        break;
    case 5:
        ACTOR_WORK(ctrl, ActorWorkBeam)->dash_count--;
        switch (entity_ctrl_get_target_band(ctrl)) {
        case 0:
            if (++ACTOR_WORK(ctrl, ActorWorkBeam)->unk_2C >= 3 ||
                    ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase != 0) {
                ACTOR_WORK(ctrl, ActorWorkBeam)->unk_2C = 0;
                entity_w31_d_queue_step_handler(ctrl, Sentinel_MeleeStrike);

                return;
            }

            break;
        case 1:
        case 2:
        case 3:
            if (ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase != 0 &&
                    ACTOR_WORK(ctrl, ActorWorkBeam)->dash_count == 0) {
                entity_w31_d_queue_step_handler(ctrl, model_w46_i_sentinel_beam);

                return;
            }

            break;
        case 4:
            if (ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase != 0) {
                model_w41_d_sentinel_start_dash(ctrl, ACTOR_WORK(ctrl, ActorWorkBeam)->dash_count);

                return;
            }

            break;
        }

        if (ACTOR_WORK(ctrl, ActorWorkBeam)->dash_count <= 0) {
            ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase = 0;
            entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
        } else {
            entity_w31_d_queue_step_handler(ctrl, Sentinel_TurnAndHop);
        }

        break;
    }
}
