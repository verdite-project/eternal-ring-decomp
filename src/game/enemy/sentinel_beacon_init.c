#include "common.h"
#include "actor.h"
#include "entity/entity_w31_d.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

void SentinelBeacon_Init(ActorCtrl *ctrl) {
    if (entity_w41_b_has_entity_id(ctrl->child, 0x19) != 0) {
        ctrl->on_hit_b = ctrl->on_hit_a = map_w46_g_beacon_alert_step;
        ctrl->on_update = sentinel_beacon_update;
        ctrl->on_damage = map_w46_g_beacon_shrink_step;
        if (ctrl->actor->engage_range == 0.0f) {
            ctrl->actor->engage_range = D_0035BC90;
        }

        ctrl->child->actor->engage_range = ctrl->actor->engage_range;
        entity_w31_d_queue_step_handler(ctrl, sentinel_beacon_idle);
    }
}
