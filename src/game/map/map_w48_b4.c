/* Sentry scout hit reaction callback (0x001431A0). */
#include "common.h"
#include "map/map_w48_b.h"
#include "actor.h"

extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

void map_w48_b_sentry_on_hit(ActorCtrl *ctrl) {
    ActorCtrl *master;

    if ((ctrl->step_state == 0) && (ACTOR_WORK(ctrl, ActorWorkCombat)->track_target != 0)) {
        master = ctrl->child;
        entity_w31_d_queue_step_handler(master, master->on_hit_b);
        master->health = 0x7530;
        master->hit_damage += 1;
    }

    if (effect_push_step_primary(ctrl, 3) != 0) {
        ACTOR_WORK(ctrl, ActorWorkCombat)->cooldown = 0;
        entity_w31_d_call_step_handler(ctrl, ACTOR_WORK(ctrl, ActorWorkCombat)->on_defend);
    }
}
