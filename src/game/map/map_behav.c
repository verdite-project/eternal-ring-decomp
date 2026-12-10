/* Map beholder eye-rotation update helper. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/map.h"
#include "game/entity.h"

void map_beholder_update_eye(ActorCtrl *ctrl, ModelInstance *actor) {
    Beholder_StepWrappedAngle(&actor->bones[1].rot[0], &ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2],
            ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1]);
    Beholder_StepWrappedAngle(&actor->bones[1].rot[2], &ACTOR_WORK(ctrl, ActorWorkAim)->move_speed,
            ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1]);
    entity_act_c_step_ctrl(ctrl, actor);
}
