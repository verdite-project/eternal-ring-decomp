#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"

void ModelAct_FaceTarget(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 yaw_diff;
    f64 abs_diff;

    switch (ctrl->step_state) {
    case 0:
        if (entity_w41_b_set_band_step_handler(ctrl, model_act_a_attack_step,
                    model_w43_e_approach_step, model_w43_e_approach_step, model_w43_e_approach_step,
                    model_act_a_patrol_turn) != NULL) {
            return;
        }

        model_act_a_step_turn_anim(ctrl);
        yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
        abs_diff = (f64)yaw_diff;
        if (abs_diff < 0.0) {
            abs_diff = -abs_diff;
        }

        if (abs_diff >= (f64)((10.0f * PI) / 180.0f)) {
            ctrl->step_state++;
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw = actor->rot[1];
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_yaw_diff = yaw_diff;
            ctrl->step_timer = 0;
        }

        break;
    case 1:
        entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 6, 1, 0.3f);
        if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw,
                    ACTOR_WORK(ctrl, ActorWorkLinked)->turn_yaw_diff, ctrl->step_timer, 40) != 0) {
            ctrl->step_state = 0;
            ctrl->step_timer = 0;
        }

        break;
    }
}
