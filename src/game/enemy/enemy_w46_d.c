/* Wyvern boss takeoff step handler (0x00156B60 - 0x00156C87). */
#include "common.h"
#include "enemy/enemy_w46_d.h"
#include "actor.h"

void enemy_w46_d_wyvern_takeoff_step(EnemyW46DCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        enemy_wyvern_set_action(ctrl, enemy_w40_g_update_wing_aim);
        func_0012FA18(ctrl, 1, D_00359C10);
        ctrl->track_target = 0;
        ctrl->step_state++;
    /* fall through */
    case 1:
        if (entity_act_c_blend_channels(ctrl, 0xF, 2, ctrl->step_timer, 0xA, 0, D_00359C14) != 0) {
            if (actor->bones[11].frame_timer == 0x4E) {
                func_0012FA18(ctrl, 6, D_00359C18);
            }

            if (entity_motion_op_ba30(actor, 2) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
        }

        break;
    case 2:
        if (ctrl->step_timer >= 0x5B) {
            entity_act_e_deactivate(ctrl);
        }

        break;
    }
}
