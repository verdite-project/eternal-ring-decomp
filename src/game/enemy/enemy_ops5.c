/* Wyvern stub, life timer check, and action state setter. */
#include "enemy/enemy_ops.h"
#include "actor.h"
#include "game/enemy.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void enemy_w37_j_wyvern_sweep_step(ActorCtrl *ctrl, void *actor);

void enemy_wyvern_nop(void) {
    volatile u8 pad;
}

s32 enemy_wyvern_check_dead(ActorCtrl *ctrl) {
    if (ACTOR_WORK(ctrl, ActorWorkWalk)->walk_timer <= 0) {
        entity_w31_d_queue_step_handler(ctrl, enemy_w37_j_wyvern_sweep_step);

        return 1;
    }

    return 0;
}

void enemy_wyvern_set_action(ActorCtrl *ctrl, EnemyActionFn action_fn) {
    ACTOR_WORK(ctrl, ActorWorkWalk)->sub_handler = action_fn;
    ACTOR_WORK(ctrl, ActorWorkWalk)->sub_state = 0;
    ACTOR_WORK(ctrl, ActorWorkWalk)->aim_sub_flag = 0;
}
