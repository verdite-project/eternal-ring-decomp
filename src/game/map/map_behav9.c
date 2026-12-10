/* Map lurker cleanup, hit, extra, and death callbacks. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"
#include "game/effect.h"
#include "game/entity.h"
#include "game/map.h"

extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(ActorCtrl *ctrl);

void map_lurker_cleanup(ActorCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

void map_lurker_on_hit(ActorCtrl *ctrl) {
    if (effect_push_and_step_motion(ctrl, 3, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_lurker_action_step);
    }
}

void map_lurker_on_extra(ActorCtrl *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == map_lurker_action_idle) {
        entity_w31_d_queue_step_handler(ctrl, map_lurker_action_alert);
    }
}

void map_lurker_on_die(ActorCtrl *ctrl, void *target) {
    effect_burst_run(ctrl, target);
}
