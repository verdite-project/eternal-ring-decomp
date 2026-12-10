/* Map beholder eye-rotation update helper. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"
#include "game/map.h"

extern void entity_act_c_step_ctrl(ActorCtrl *ctrl, ModelInstance *actor);

void map_beholder_update_eye(ActorCtrl *ctrl, ModelInstance *actor) {
    func_00149330(&actor->bones[1].rot[0], &ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2],
            ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1]);
    func_00149330(&actor->bones[1].rot[2], &ACTOR_WORK(ctrl, ActorWorkAim)->move_speed,
            ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1]);
    entity_act_c_step_ctrl(ctrl, actor);
}
