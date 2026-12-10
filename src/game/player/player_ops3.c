/* Player/unit alert state initialization callback. */
#include "player/player_ops.h"
#include "actor.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 entity_w46_b_is_parent_alert_type(PlayerCtrl *ctrl);
extern void func_00134488(PlayerCtrl *ctrl, ModelInstance *actor);

void player_init_alert(PlayerCtrl *ctrl) {
    u64 flag = (u64)0x8000 << 34;

    ctrl->action_flags.raw |= flag;
    if (entity_w46_b_is_parent_alert_type(ctrl) != 0) {
        ctrl->on_hit = func_00134488;
        entity_w31_d_queue_step_handler(ctrl, func_00134488);
    } else {
        ctrl->on_hit = player_alert_noop;
        entity_w31_d_queue_step_handler(ctrl, player_alert_noop);
    }
}
