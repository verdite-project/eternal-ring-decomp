/* Model approach and pursuit step state machine (0x00139EE0). */
#include "common.h"
#include "model/model_w43_e.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"

extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

void model_w43_e_approach_step(ActorCtrl *ctrl, ModelInstance *target) {
    if (entity_w41_b_set_band_step_handler(
                ctrl, model_act_a_attack_step, NULL, NULL, NULL, func_0013A050) != 0) {
        return;
    }

    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 25.0f);
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.25f) != 0) {
            ctrl->step_state += 1;
        }

        break;
    case 1:
        entity_w44_e_set_forward_velocity(ctrl, D_0035BA5C);
        ctrl->step_state += 1;
    /* fallthrough */
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 25.0f);
        entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BA60, D_0035BA64);
        if (target->bones->frame_timer == 0xB) {
            ctrl->step_state += 1;
        }

        break;
    case 3:
        entity_w44_e_set_forward_velocity(ctrl, D_0035BA5C);
        ctrl->step_state += 1;
    /* fallthrough */
    case 4:
        entity_w31_d_turn_toward_target(ctrl, 25.0f);
        entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BA60, D_0035BA64);
        if (target->bones->frame_timer == 0x2C) {
            ctrl->step_state = 1;
        }

        break;
    }
}
