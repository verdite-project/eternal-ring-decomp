/* Parent alert type check (0x00134460 - 0x00134480). */
#include "common.h"
#include "entity/entity_w46_b.h"
#include "actor.h"
#include "game/entity.h"

s32 entity_w46_b_is_parent_alert_type(ActorCtrl *ctrl) {
    if (ctrl->parent == NULL) {
        return 0;
    }

    return ctrl->parent->entity_id == 3;
}
