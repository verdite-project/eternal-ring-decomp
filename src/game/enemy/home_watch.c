#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "sdk/math.h"

void HomeReturn_WatchTarget(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 yaw_diff;
    f32 raw_yaw;
    f32 delta_yaw;

    switch (ctrl->step_state) {
    case 0:
        ctrl->wait_timer = 0;
        ctrl->step_state++;
    case 1:
        switch (entity_ctrl_get_target_band(ctrl)) {
        case 0:
            entity_w31_d_queue_step_handler(ctrl, enemy_act_c_lunge);

            return;
        case 1:
        case 2:
        case 3:
            if (entity_w30_e_is_target_visible(ctrl) != 0) {
                entity_w31_d_queue_step_handler(ctrl, Strafe_HopAroundTarget);

                return;
            }

            break;
        }

        if (ctrl->wait_timer > (s32)home_return_watch_time ||
                enemy_act_c_get_linked_handler(ctrl) == HomeReturn_WalkHome) {
            entity_w31_d_queue_step_handler(ctrl, HomeReturn_WalkHome);

            return;
        }

        entity_act_c_blend_channels(ctrl, 3, 0xB, ctrl->step_timer, 0x14, 1, 0.1f);
        yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
        if (fabs(yaw_diff) >= 0.17453294f ||
                (fabs(yaw_diff) >= 0.017453292f && ctrl->step_timer > 0x78)) {
            ctrl->step_timer = 0;
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw = actor->rot[1];
            ctrl->step_state++;
        }

        break;
    case 2:
        if (entity_act_c_blend_channels(ctrl, 3, 0xC, ctrl->step_timer, 6, 0, 0.3f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 3:
        raw_yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
        delta_yaw =
                entity_act_h_wrap_angle_diff((raw_yaw - (f32)(s32)(raw_yaw / TWO_PI) * TWO_PI) - PI,
                        ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw);
        ACTOR_WORK(ctrl, ActorWorkLinked)->turn_yaw_diff = delta_yaw;
        if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw,
                    delta_yaw, ctrl->step_timer, 0x28) != 0) {
            ctrl->step_state = 0;
            ctrl->step_timer = 0;
        }

        break;
    }

    ctrl->wait_timer++;
}
