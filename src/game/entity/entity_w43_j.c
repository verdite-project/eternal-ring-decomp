/* Entity step-state dispatch, wait timer, no-op callbacks, and event dispatch (0x00132020 - 0x00132108). */
#include "common.h"
#include "entity/entity_w43_j.h"
#include "game/entity.h"
#include "actor.h"

s32 entity_w43_j_run_step_and_check_changed(ActorCtrl *ctrl) {
    ((EntityW43JStepFn)ctrl->step_fn)(ctrl);

    return ctrl->prev_step_fn != ctrl->step_fn;
}

s32 entity_w43_j_tick_wait_timer(ActorCtrl *ctrl) {
    if (ctrl->wait_timer == 0 || --ctrl->wait_timer == 0) {
        entity_w31_d_queue_step_handler(ctrl, ctrl->step_fn);

        return 0;
    }

    return 1;
}

void entity_w43_j_noop_a(void) {}

void entity_w43_j_noop_b(void) {}

void entity_w43_j_dispatch_event(ActorCtrl *ctrl, u16 event_flags) {
    if (event_flags & 0x10) {
        entity_act_e_init_targets(ctrl);
    }

    if (ACTOR_AUX(ctrl, ActorAuxEvent)->event_fn != NULL) {
        ((EntityW43JEventFn)ACTOR_AUX(ctrl, ActorAuxEvent)->event_fn)(ctrl, event_flags);
    }
}
