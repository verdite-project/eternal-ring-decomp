/* Enemy stalker death step handler (0x00148DB8 - 0x00148EE3). */
#include "common.h"
#include "map/map_w46_a.h"
#include "actor.h"

extern void entity_act_e_deactivate(MapW46ACtrl *ctrl);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(
        MapW46ACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(MapW46ACtrl *ctrl, s32 channel);
extern s32 func_0012FC38(MapW46ACtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);

void map_w46_a_stalker_die_step(MapW46ACtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x1E, 0, 0.1f) != 0) {
            func_0012F9C0(ctrl, 3);
            ctrl->anim_sub = 0;
            ctrl->step_state += 1;
        }

        break;
    case 1:
        if ((ctrl->anim_sub == 0) && (func_0012FC38(ctrl, 0, 1, 0x1E) != 0)) {
            ctrl->anim_sub = 1;
        }

        if (entity_motion_op_ba30(actor, 8) != 0) {
            ctrl->wait_limit = 0x1E;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        ctrl->wait_limit -= 1;
        if (ctrl->wait_limit < 0) {
            entity_act_e_deactivate(ctrl);
        }

        break;
    }
}
