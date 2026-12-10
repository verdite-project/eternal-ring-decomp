/* Player/unit idle reset and state check callbacks. */
#include "player/player_ops.h"
#include "actor.h"
#include "game/effect.h"
#include "game/entity.h"
#include "game/player.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);

void player_idle_reset(ActorCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

void player_check_reset(ActorCtrl *ctrl) {
    if (effect_sfx_motion_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, player_idle_wait);
    }
}

void player_check_idle_state(ActorCtrl *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == player_motion_idle_blend) {
        entity_w31_d_queue_step_handler(ctrl, player_idle_wait);
    }
}
