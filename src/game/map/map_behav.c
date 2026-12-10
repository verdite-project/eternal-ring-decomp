/* Map beholder eye-rotation update helper. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"
#include "game/map.h"

extern void entity_act_c_step_ctrl(MapBehavCtrl *ctrl, ModelInstance *actor);

void map_beholder_update_eye(MapBehavCtrl *ctrl, ModelInstance *actor) {
    func_00149330(&actor->bones[1].rot[0], &ctrl->hover_vel_x, ctrl->hover_turn_limit);
    func_00149330(&actor->bones[1].rot[2], &ctrl->hover_vel_y, ctrl->hover_turn_limit);
    entity_act_c_step_ctrl(ctrl, actor);
}
