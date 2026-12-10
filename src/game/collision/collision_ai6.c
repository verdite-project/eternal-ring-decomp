/* Sentinel beacon idle and proximity detection callbacks (0x00144F10 - 0x00144F8F). */
#include "common.h"
#include "collision/collision_ai.h"
#include "math/vec_math.h"
#include "actor.h"
#include "game/collision.h"
#include "game/math.h"

extern void *entity_w31_d_get_step_handler(void *ctrl);

void sentinel_beacon_idle(void) {}

void sentinel_beacon_update(ActorCtrl *ctrl, ModelInstance *actor) {
    if ((ctrl->child->active == 0) && (entity_w31_d_get_step_handler(ctrl) != ctrl->on_damage)) {
        if (Vec_DistanceXZ(ctrl->anchor_pos, ctrl->target_pos) <= actor->engage_range) {
            ctrl->child->active = 1;
        }
    }
}
