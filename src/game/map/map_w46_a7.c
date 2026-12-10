/* Map sentry initializer (0x001498D8 - 0x0014991B). */
#include "common.h"
#include "map/map_w46_a.h"
#include "actor.h"

extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void map_sentry_action_idle(ActorCtrl *ctrl);
extern void map_sentry_cleanup(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_sentry_on_die(ActorCtrl *ctrl, void *target);
extern void map_sentry_on_hit(ActorCtrl *ctrl);

void map_w46_a_sentry_init(ActorCtrl *ctrl) {
    ctrl->on_update = map_sentry_cleanup;
    ctrl->on_hit_b = ctrl->on_hit_a = map_sentry_on_hit;
    ctrl->on_damage = map_sentry_on_die;
    ctrl->flags |= 8;
    entity_w31_d_queue_step_handler(ctrl, map_sentry_action_idle);
}
