#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"

void Sentinel_MeleeStrike(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        Actor_PlaySfx(ctrl, 1);
        ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase = 1;
        ACTOR_WORK(ctrl, ActorWorkBeam)->hit_flag = 0;
        ctrl->step_state++;
    case 1:
        if (entity_motion_op_b890(ctrl, 0x10, ctrl->step_timer, 8, 0, 0.3f) != 0 &&
                actor->bones[0].frame_timer >= 20) {
            if (entity_ctrl_get_target_band(ctrl) == 0) {
                Actor_PlaySfx(ctrl, 0);
                ctrl->step_state++;
            } else {
                ctrl->step_state = 3;
            }
        } else {
            entity_w31_d_turn_toward_target(ctrl, 20.0f);
        }

        break;
    case 2:
        if (ACTOR_WORK(ctrl, ActorWorkBeam)->hit_flag == 0 &&
                actor->bones[3].frame_timer - 30 < 14U && entity_try_apply(ctrl, 0) != 0) {
            ACTOR_WORK(ctrl, ActorWorkBeam)->hit_flag = 1;
        }

        if (entity_motion_op_ba30(actor, 0x10) != 0) {
            ctrl->step_state++;
        }

        break;
    case 3:
        ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase = 0;
        ACTOR_WORK(ctrl, ActorWorkBeam)->turn_side = 0;
        entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
        break;
    }
}
