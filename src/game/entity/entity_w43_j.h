/* Entity step-state dispatch, wait timer, no-op callbacks, and event dispatch. */
#ifndef ER_ENTITY_ENTITY_W43_J_H
#define ER_ENTITY_ENTITY_W43_J_H

#include "common.h"
#include "actor.h"

typedef void (*EntityW43JStepFn)(ActorCtrl *ctrl);
typedef void (*EntityW43JEventFn)(ActorCtrl *ctrl, u16 event_flags);

extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, EntityW43JStepFn handler);
extern void entity_act_e_init_targets(ActorCtrl *ctrl);
s32 entity_w43_j_run_step_and_check_changed(ActorCtrl *ctrl);
s32 entity_w43_j_tick_wait_timer(ActorCtrl *ctrl);
void entity_w43_j_dispatch_event(ActorCtrl *ctrl, u16 event_flags);
#endif
