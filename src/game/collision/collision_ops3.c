/* Sentry scout death callback and cooldown helpers (0x00143230 - 0x001432D8). */
#include "common.h"
#include "collision/collision_ops.h"
#include "game/entity.h"
#include "actor.h"

extern s32 effect_burst_run(void *ctrl, void *target);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

void sentry_scout_on_death(ActorCtrl *ctrl, void *target) {
    ActorCtrl *master;

    if (ctrl->step_state == 0) {
        master = ctrl->child;
        master->health = 0;
        entity_w31_d_queue_step_handler(master, master->on_damage);
    }

    effect_burst_run(ctrl, target);
}

void sentry_scout_set_cooldown(ActorCtrl *ctrl, s32 min_val, s32 max_val) {
    s32 cooldown = entity_rand_range(min_val, max_val);

    ACTOR_WORK(ctrl, ActorWorkCombat)->cooldown = cooldown;
    if (ctrl->entity_id == 0x40) {
        ACTOR_WORK(ctrl, ActorWorkCombat)->cooldown = cooldown / 3;
    }
}

s32 sentry_scout_cooldown_ready(ActorCtrl *ctrl) {
    return ACTOR_WORK(ctrl, ActorWorkCombat)->cooldown < 1;
}
