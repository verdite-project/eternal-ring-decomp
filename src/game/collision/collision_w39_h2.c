/* Winged flyer per-frame banking update (0x0013B170 - 0x0013B214). */
#include "common.h"
#include "collision/collision_w39_h.h"
#include "actor.h"

extern void entity_act_c_step_ctrl(CollisionW39HCtrl *ctrl, ModelInstance *actor);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);

void collision_w39_h_flyer_update(CollisionW39HCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->action_timer != 0) {
        ctrl->action_timer--;
    }

    entity_act_c_step_ctrl(ctrl, actor);
    entity_act_h_ease_angle_toward(&actor->bones[0].rot[2],
            (-((D_0035BA8C * D_003594B0) / 180.0f) * ctrl->turn_rate) /
                    ((D_0035BA7C * D_003594B0) / 180.0f),
            2.0f);
}
