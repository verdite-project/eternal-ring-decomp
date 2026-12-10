/* Model sentinel idle and turn-target evaluation state. */
#include "common.h"
#include "model/model_behav.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, ActorCtrl *ctrl, f32 *pos);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void func_00137CE0(ActorCtrl *ctrl, ModelInstance *target);
extern void model_w46_i_sentinel_beam(ActorCtrl *ctrl, ModelInstance *target);
extern void model_w41_d_sentinel_start_dash(ActorCtrl *ctrl, s32 band);

void model_behav_sentinel_idle(ActorCtrl *ctrl, ModelInstance *target) {
    s32 band;
    f32 raw_angle;
    f32 delta_yaw;
    f64 abs_yaw;

    switch (ctrl->step_state) {
    case 0:
        ctrl->wait_timer = entity_rand_range(0x1E, 0xF0);
        ACTOR_WORK(ctrl, ActorWorkBeam)->idle_frames = 0;
        ctrl->step_state += 1;

        return;
    case 1:
        model_behav_step_wing_flap(ctrl);
        if (ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase != 0) {
            model_w41_d_sentinel_start_dash(ctrl, entity_ctrl_get_target_band(ctrl));

            return;
        }

        band = entity_ctrl_get_target_band(ctrl);
        if (band == 4) {
            ACTOR_WORK(ctrl, ActorWorkBeam)->idle_frames = 0;
        } else {
            ACTOR_WORK(ctrl, ActorWorkBeam)->idle_frames += 1;
        }

        ctrl->wait_timer -= 1;
        if (ctrl->wait_timer <= 0) {
            if (ACTOR_WORK(ctrl, ActorWorkBeam)->idle_frames >= 0x79) {
                if (band == 0) {
                    entity_w31_d_queue_step_handler(ctrl, func_001381D0);
                } else {
                    entity_w31_d_queue_step_handler(ctrl, model_w46_i_sentinel_beam);
                }

                return;
            }

            if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, target->pos) != 0) {
                raw_angle = entity_calc_xz_yaw(target->pos, ctrl->anchor_pos) + TWO_PI;
                raw_angle -= (f32)(s32)(raw_angle / TWO_PI) * TWO_PI;
                delta_yaw = entity_act_h_wrap_angle_diff(raw_angle - PI, target->rot[1]);
                delta_yaw = (delta_yaw < -HALF_PI) ? -HALF_PI
                                                   : ((delta_yaw > HALF_PI) ? HALF_PI : delta_yaw);
            } else {
                delta_yaw = (f32)entity_rand_signed_range(0x1E, 0x5A) * PI / 180.0f;
            }

            abs_yaw = delta_yaw;
            if (abs_yaw < 0.0) {
                abs_yaw = -abs_yaw;
            }

            if (abs_yaw <= (f64)((5.0f * PI) / 180.0f)) {
                ACTOR_WORK(ctrl, ActorWorkBeam)->dash_count = entity_rand_range(1, 6);
                ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw = target->rot[1];
                entity_w31_d_queue_step_handler(ctrl, func_00137CE0);
            } else {
                ACTOR_WORK(ctrl, ActorWorkBeam)->dash_count = entity_rand_range(1, 6);
                ACTOR_WORK(ctrl, ActorWorkBeam)->target_yaw = target->rot[1] + delta_yaw;
                entity_w31_d_queue_step_handler(ctrl, func_00137CE0);
            }
        }

        break;
    }
}
