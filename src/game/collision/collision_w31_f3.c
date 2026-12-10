/* Collision entity behavior callbacks and motion timer reset (0x0013D7A8 - 0x0013D834). */
#include "common.h"
#include "collision/collision_w31_f.h"
#include "actor.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/entity.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

void collision_w31_f_step_update(ActorCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

void collision_w31_f_on_hit(ActorCtrl *ctrl) {
    if (effect_sfx_and_step_motion(ctrl, 3, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, collision_w47_i_part_idle);
    }
}

void collision_w31_f_on_damage(ActorCtrl *ctrl, ModelInstance *actor) {
    effect_burst_run(ctrl, actor);
}

void collision_w31_f_reset_motion_timers(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
}
