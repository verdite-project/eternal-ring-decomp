#include "common.h"
#include "actor.h"
#include "entity/entity_act_c.h"
#include "entity/entity_w31_d.h"
#include "game/entity.h"
#include "game/map.h"

void Guardian_TurnToTarget(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 yaw;
    f32 delta;

    switch (ctrl->step_state) {
    case 0:
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) <= 0.17453294f) {
            entity_w31_d_turn_toward_target(ctrl, 15.0f);
            ctrl->step_state = 2;
        } else {
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1] = 0.0f;
            if (entity_act_c_blend_channels(ctrl, 3, 0xF, ctrl->step_timer, 0x14, 0, 0.2f) != 0) {
                ctrl->step_state = 1;
                ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = actor->rot[1];
                ctrl->step_timer = 0;
            }
        }

        break;
    case 2:
        break;
    case 1:
        yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
        yaw = yaw - (s32)(yaw / TWO_PI) * TWO_PI;
        delta = entity_act_h_wrap_angle_diff(yaw - PI, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0]);
        if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], delta,
                    ctrl->step_timer, 0x1E) != 0) {
            ctrl->step_state = 2;
        }

        break;
    }

    if (ctrl->step_state == 2) {
        if (map_guardian_check_transitions(ctrl) != 0) {
            return;
        }

        entity_w31_d_queue_step_handler(ctrl, map_guardian_action_idle);
    }
}
