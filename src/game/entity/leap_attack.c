#include "common.h"
#include "actor.h"
#include "game/entity.h"

void ActorCombat_LeapAttack(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        if (ctrl->target_pos[1] + 150.0f - actor->pos[1] < -150.0f) {
            entity_w31_d_queue_step_handler(ctrl, entity_w42_h_select_band_action);

            return;
        }

        ctrl->step_state++;
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x1E, 0, 0.1f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 2:
        if (ctrl->step_timer >= 0) {
            entity_act_f_launch_jump(ctrl);
            Actor_PlaySfx(ctrl, 3);
            ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 3:
        if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0 && func_0012FC38(ctrl, 1, 30, 999) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
        }

        actor->pos[0] += ctrl->velocity[0];
        actor->pos[2] += ctrl->velocity[2];
        ctrl->velocity[1] += ctrl->gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 4:
        entity_w31_d_turn_toward_target(ctrl, 50.0f);
        if (entity_motion_op_b890(ctrl, 0xD, ctrl->step_timer, 0x14, 0, 0.2f) != 0) {
            entity_w31_d_pick_step_handler(
                    ctrl, 60, entity_act_f_select_next, entity_w42_h_select_band_action);
        }

        break;
    }
}
