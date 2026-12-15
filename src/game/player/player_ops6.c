/* Player/unit debug movement mode entry callback. */
#include "player/player_ops.h"
#include "actor.h"
#include "game/entity.h"
#include "game/player.h"

void player_enter_debug_move(ActorCtrl *ctrl) {
    ACTOR_ACTION_BITS(ctrl) |= (u64)0x8000 << 34;
    ctrl->motion.fields.flags |= 2;
    entity_motion_op_b540(ctrl->actor, 0, 1);
    entity_w31_d_queue_step_handler(ctrl, Player_DebugMove);
}
