/* Hover entity beacon alert state check (0x00144BB8 - 0x00144BEF). */
#include "common.h"
#include "collision/collision_ai.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"

s32 hover_entity_beacon_alerted(ActorCtrl *ctrl) {
    ActorCtrl *beacon;

    beacon = ctrl->parent;

    return entity_w31_d_get_step_handler(beacon) == beacon->on_hit_b;
}
