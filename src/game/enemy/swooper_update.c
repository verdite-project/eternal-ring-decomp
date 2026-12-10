#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

void Swooper_Update(ActorCtrl *ctrl, ModelInstance *actor) {
    if (actor->pos[1] > 0.0f) {
        actor->pos[1] = 0.0f;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->max_height = 0.0f;
    entity_act_c_step_ctrl(ctrl, actor);
}
