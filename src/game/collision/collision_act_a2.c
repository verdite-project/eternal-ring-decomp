/* Wing voice allocation helper (0x0013E818 - 0x0013E837). */
#include "common.h"
#include "collision/collision_act_a.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"

void collision_act_a_alloc_voice(ActorCtrl *ctrl) {
    entity_alloc_voice(ctrl, 2, 0x73, ctrl->actor->pos, 1000.0f);
}
