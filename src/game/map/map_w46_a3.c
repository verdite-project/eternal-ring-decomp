/* Enemy stalker death step handler (0x00148DB8 - 0x00148EE3). */
#include "common.h"
#include "map/map_w46_a.h"
#include "actor.h"

extern void entity_act_e_deactivate(ActorCtrl *ctrl);
extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);

void map_w46_a_stalker_die_step(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x1E, 0, 0.1f) != 0) {
            func_0012F9C0(ctrl, 3);
            ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
            ctrl->step_state += 1;
        }

        break;
    case 1:
        if ((ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) &&
                (func_0012FC38(ctrl, 0, 1, 0x1E) != 0)) {
            ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
        }

        if (entity_motion_op_ba30(actor, 8) != 0) {
            ctrl->wait_timer = 0x1E;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        ctrl->wait_timer -= 1;
        if (ctrl->wait_timer < 0) {
            entity_act_e_deactivate(ctrl);
        }

        break;
    }
}
