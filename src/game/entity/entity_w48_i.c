/* Entity debug mode setup (0x00132200 - 0x00132264). */
#include "common.h"
#include "entity/entity_w48_i.h"
#include "actor.h"
#include "game/entity.h"

void entity_w48_i_init_debug_mode(ActorCtrl *ctrl) {
    ctrl->on_update = DebugMode_Update;
    ACTOR_ACTION_BITS(ctrl) &= ~((u64)0x40000 << 32);
    ctrl->on_default_mode = entity_act_e_debug_enter_cam;
    ctrl->on_check_guard = entity_act_e_debug_enter_menu;
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = 0;
    ctrl->on_damage = entity_act_e_init_health;
    entity_w31_d_queue_step_handler(ctrl, entity_act_e_init_health);
}
