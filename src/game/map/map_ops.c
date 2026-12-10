/* Map stalker voice allocation helper. */
#include "map/map_ops.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map.h"

void map_stalker_alloc_voice(ActorCtrl *ctrl) {
    entity_alloc_voice(ctrl, 4, 0x7F, ctrl->actor->bones[13].mat[3], 1500.0f);
}
