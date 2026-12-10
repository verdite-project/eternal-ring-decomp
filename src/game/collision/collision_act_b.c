/* Serpent collision-action callbacks (part 1: 0x0013F360 - 0x0013F3AF). */
#include "common.h"
#include "collision/collision_act_b.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

void collision_act_b_idle_nop(ActorCtrl *ctrl) {}

void collision_act_b_on_die(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
    entity_play_sfx_1c4(ctrl);
    entity_w31_d_queue_step_handler(ctrl, collision_act_b_idle_nop);
}

void collision_act_b_on_hit(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
}
