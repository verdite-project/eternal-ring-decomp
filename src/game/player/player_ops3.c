/* Player/unit alert state initialization callback. */
#include "player/player_ops.h"
#include "actor.h"
#include "game/entity.h"
#include "game/player.h"

void player_init_alert(ActorCtrl *ctrl) {
    u64 flag = (u64)0x8000 << 34;

    ACTOR_ACTION_BITS(ctrl) |= flag;
    if (entity_w46_b_is_parent_alert_type(ctrl) != 0) {
        ctrl->on_damage = Player_AlertParentNearby;
        entity_w31_d_queue_step_handler(ctrl, Player_AlertParentNearby);
    } else {
        ctrl->on_damage = player_alert_noop;
        entity_w31_d_queue_step_handler(ctrl, player_alert_noop);
    }
}
