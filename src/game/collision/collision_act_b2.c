/* Parent collision flag synchronization helper (part 2: 0x0013F468 - 0x0013F4BF). */
#include "common.h"
#include "collision/collision_act_b.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"

void collision_act_b_sync_parent_flag(ActorCtrl *ctrl) {
    ActorCtrl *parent;

    if (entity_act_d_has_parent_id(ctrl, 0x10) != 0) {
        parent = ctrl->parent;
        if (parent->active == 0) {
            parent->active = 1;
            ctrl->parent->motion.fields.flags &= ~4;
        }
    }
}
