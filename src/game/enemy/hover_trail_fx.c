#include "common.h"
#include "actor.h"
#include "entity/entity_ctrl.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/entity.h"

void HoverEntity_UpdateTrailFx(ActorCtrl *ctrl, ModelInstance *actor) {
    Spell *trail = ACTOR_WORK(ctrl, ActorWorkAnchor)->anchor_pos;

    if (trail == NULL) {
        trail = entity_spawn_effect_simple(0x70, actor->pos, actor->rot);
        if (trail == NULL) {
            return;
        }

        ACTOR_WORK(ctrl, ActorWorkAnchor)->anchor_pos = trail;
    }

    Vector_Copy(trail->pos, actor->pos);
}
