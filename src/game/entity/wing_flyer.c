#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "game/entity.h"

void WingFlyer_FlyStep(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 goal[4];
    f32 yaw;
    f32 angle;
    f32 wrapped;
    f32 t;
    f32 flap_a;
    f32 flap_b;
    f32 dy;
    f32 dist;
    f32 clamped;
    u8 toward_target;
    s32 use_target_y;
    Bone *bones;

    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->wing_angle_a = -50;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->wing_angle_b = -40;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->dives = 0;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->unk_14 = 0;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->rest_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->wing_dir_a = 1;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->wing_dir_b = 1;
        ctrl->step_state++;
        break;
    case 1:
        if (entity_motion_op_b6b0(ctrl, 0, 1, 0.08f) == 0) {
            break;
        }

        if (--ACTOR_WORK(ctrl, ActorWorkWingFlight)->rest_timer >= 0) {
            break;
        }

        use_target_y = 0;
        if (entity_w47_d_clamp_pos_radius(NULL, ctrl, actor->pos) == 0) {
            dist = entity_ctrl_dist_xz_to_target(ctrl);
            if (dist < actor->engage_range) {
                toward_target = 1;
                use_target_y = 1;
            } else {
                toward_target = 1;
                if (ACTOR_WORK(ctrl, ActorWorkWingFlight)->unk_14 >= 3 &&
                        ACTOR_WORK(ctrl, ActorWorkWingFlight)->dives == 0) {
                    use_target_y = 1;
                } else {
                    toward_target = (rand() & 7) == 0;
                }

                if (toward_target || rand() % 100 > 50) {
                    use_target_y = 1;
                }
            }

            if (toward_target) {
                yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
                ACTOR_WORK(ctrl, ActorWorkWingFlight)->dives++;
            } else {
                yaw = actor->rot[1] + TWO_PI -
                      (f32)(s32)((actor->rot[1] + TWO_PI) / TWO_PI) * TWO_PI - PI +
                      entity_rand_signed_range(0, 60) * PI / 180.0f;
            }
        } else {
            yaw = entity_calc_xz_yaw(actor->pos, ctrl->anchor_pos);
        }

        angle = HALF_PI - yaw;
        goal[0] = actor->pos[0] + cosf(angle) * 400.0f;
        goal[2] = actor->pos[2] + sinf(angle) * 400.0f;
        if (use_target_y) {
            goal[1] = ctrl->target_pos[1];
        } else {
            goal[1] = actor->pos[1] + entity_rand_signed_range(0, 100);
        }

        goal[1] = entity_w36_h_clamp_y(ctrl, goal[1]);
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_yaw = yaw;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->hit_flag = 0;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->start_pos[0] = actor->pos[0];
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_frames = 0;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->start_pos[1] = actor->pos[1];
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->start_pos[2] = actor->pos[2];
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_delta[0] = goal[0] - actor->pos[0];
        dy = goal[1] - actor->pos[1];
        if (dy < -200.0f) {
            clamped = -200.0f;
        } else if (200.0f < dy) {
            clamped = 200.0f;
        } else {
            clamped = dy;
        }

        ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_delta[1] = clamped;
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_delta[2] = goal[2] - actor->pos[2];
        break;
    case 2:
        entity_motion_op_b6b0(ctrl, 1, 0, 0.3f);
        wrapped = ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_yaw + TWO_PI;
        entity_act_h_ease_angle_toward(
                &actor->rot[1], wrapped - (f32)(s32)(wrapped / TWO_PI) * TWO_PI - PI, 15.0f);
        if (ACTOR_WORK(ctrl, ActorWorkWingFlight)->hit_flag == 0 &&
                entity_try_apply(ctrl, 0) != 0) {
            ACTOR_WORK(ctrl, ActorWorkWingFlight)->hit_flag = 1;
        }

        if (++ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_frames <= 60) {
            t = entity_act_d_sin_quarter_turn(
                    ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_frames, 60);
            actor->pos[0] = ACTOR_WORK(ctrl, ActorWorkWingFlight)->start_pos[0] +
                            ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_delta[0] * t;
            actor->pos[1] = ACTOR_WORK(ctrl, ActorWorkWingFlight)->start_pos[1] +
                            ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_delta[1] * t;
            actor->pos[2] = ACTOR_WORK(ctrl, ActorWorkWingFlight)->start_pos[2] +
                            ACTOR_WORK(ctrl, ActorWorkWingFlight)->flight_delta[2] * t;
        } else {
            ACTOR_WORK(ctrl, ActorWorkWingFlight)->rest_timer =
                    entity_rand_signed_range(0, 60) + 90;
            if (ACTOR_WORK(ctrl, ActorWorkWingFlight)->unk_14 >= 3) {
                ctrl->step_state = 0;
            } else {
                ctrl->step_state = 1;
            }
        }

        break;
    }

    flap_a = entity_ping_pong_deg(&ACTOR_WORK(ctrl, ActorWorkWingFlight)->wing_angle_a,
            &ACTOR_WORK(ctrl, ActorWorkWingFlight)->wing_dir_a, 20, -50, 40);
    flap_b = entity_ping_pong_deg(&ACTOR_WORK(ctrl, ActorWorkWingFlight)->wing_angle_b,
            &ACTOR_WORK(ctrl, ActorWorkWingFlight)->wing_dir_b, 18, -50, 40);
    bones = actor->bones;
    bones[20].rot[2] = flap_a;
    bones[21].rot[2] = -flap_a;
    bones[23].rot[2] = flap_b;
    bones[22].rot[2] = -flap_b;
    entity_alloc_voice(ctrl, 2, 0x7F, actor->pos, 1000.0f);
}
