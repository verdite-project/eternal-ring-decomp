#include "common.h"
#include "actor.h"
#include "entity/entity_w31_d.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

void Colossus_TurnToTarget(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 yaw;
    f32 delta;

    switch (ctrl->step_state) {
    case 0:
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) <= 0.17453294f) {
            entity_w31_d_turn_toward_target(ctrl, 15.0f);
            entity_w31_d_queue_step_handler(ctrl, colossus_walk_alert);

            return;
        }

        if (entity_motion_op_b890(ctrl, 0xD, ctrl->step_timer, 0x14, 0, 0.2f) != 0) {
            ACTOR_WORK(ctrl, ActorWorkHover)->start_yaw = actor->rot[1];
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 1:
        yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
        yaw = yaw - (s32)(yaw / TWO_PI) * TWO_PI;
        delta = entity_act_h_wrap_angle_diff(yaw - PI, ACTOR_WORK(ctrl, ActorWorkHover)->start_yaw);
        if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkHover)->start_yaw, delta,
                    ctrl->step_timer, 0x28) != 0) {
            entity_w31_d_call_step_handler(ctrl, colossus_walk_alert);
        }

        break;
    }
}
