/* Sentinel beacon linked entity active check (0x001450F8 - 0x0014511F). */
#include "common.h"
#include "collision/collision_ai.h"
#include "actor.h"
#include "game/collision.h"

s32 sentinel_beacon_linked_active(ActorCtrl *ctrl) {
    ActorCtrl *linked;

    linked = ctrl->child;
    if (linked->active == 0) {
        return 0;
    }

    return (ACTOR_STATUS_BITS(linked) & 0xC00000) == 0;
}
