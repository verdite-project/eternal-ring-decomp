/* Hover entity trail FX release helper (0x00144E48 - 0x00144E67). */
#include "common.h"
#include "collision/collision_ai.h"
#include "actor.h"
#include "game/collision.h"

void hover_entity_release_trail_fx(ActorCtrl *ctrl) {
    BoneFxHandle *trail;

    trail = ACTOR_WORK(ctrl, ActorWorkAnchor)->anchor_pos;
    if (trail != NULL) {
        ACTOR_WORK(ctrl, ActorWorkAnchor)->anchor_pos = NULL;
        trail->remove_flag = 1;
    }
}
