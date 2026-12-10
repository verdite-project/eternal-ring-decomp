#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/math.h"

void HomeReturn_WalkHome(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 target_yaw;
    f32 raw_yaw;

    switch (entity_ctrl_get_target_band(ctrl)) {
    case 0:
        entity_w31_d_queue_step_handler(ctrl, enemy_act_c_lunge);

        return;
    case 1:
    case 2:
        if (entity_w30_e_is_target_visible(ctrl) != 0) {
            entity_w31_d_queue_step_handler(ctrl, Strafe_HopAroundTarget);

            return;
        }

        break;
    case 3:
    case 4:
        break;
    }

    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 0;
    switch (ctrl->step_state) {
    case 0:
        if (entity_act_c_blend_channels(ctrl, 3, 0xC, ctrl->step_timer, 6, 0, 0.3f) != 0) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw = actor->rot[1];
            target_yaw = entity_calc_xz_yaw(actor->pos, ctrl->anchor_pos);
            raw_yaw = actor->rot[1] + TWO_PI;
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_yaw_diff = entity_act_h_wrap_angle_diff(
                    target_yaw, (raw_yaw - (f32)(s32)(raw_yaw / TWO_PI) * TWO_PI) - PI);
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 1:
        if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw,
                    ACTOR_WORK(ctrl, ActorWorkLinked)->turn_yaw_diff, ctrl->step_timer,
                    0x24) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 2:
        if (entity_act_c_blend_channels(ctrl, 3, 1, ctrl->step_timer, 0x1E, 1, 0.1f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 3:
        entity_w31_d_abs_turn_toward_pos(ctrl, ctrl->anchor_pos, 10.0f);
        entity_actor_move_forward(actor, 1.2f);
        if (Vec_DistanceXZ(actor->pos, ctrl->anchor_pos) <= 300.0f) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 4:
        entity_act_c_blend_channels(ctrl, 3, 0xB, ctrl->step_timer, 0x14, 1, 0.1f);
        if (ctrl->step_timer >= 0x3D) {
            ctrl->step_timer = 0;
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw = actor->rot[1];
            ctrl->wait_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 5:
        if (entity_act_c_blend_channels(ctrl, 3, 0xC, ctrl->step_timer, 0xA, 0, 0.1f) != 0) {
            if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw, PI,
                        ++ctrl->wait_timer, 0x28) != 0 &&
                    ctrl->wait_timer >= 0x47) {
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
        }

        break;
    case 6:
        entity_act_c_blend_channels(ctrl, 3, 0xD, ctrl->step_timer, 0xA, 0, 0.1f);
        if (ctrl->step_timer >= 0x3D) {
            entity_w31_d_queue_step_handler(ctrl, enemy_act_c_init);
        }

        break;
    }
}
