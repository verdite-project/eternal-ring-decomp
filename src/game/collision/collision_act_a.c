/* Wing flap voice update and voice release (0x0013E678 - 0x0013E75F). */
#include "common.h"
#include "collision/collision_act_a.h"
#include "actor.h"
#include "game/entity.h"

extern void entity_free_voice(void *slot, s32 stop_flag);
extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 slot);

void collision_act_a_wing_flap_update(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 step_a;
    s32 step_b;
    f32 angle_a;
    f32 angle_b;
    Bone *model;

    if (ACTOR_WORK(ctrl, ActorWorkAim)->active_flag != 0) {
        step_a = entity_rand_range(0x1E, 0x32);
        step_b = entity_rand_range(0x1E, 0x2D);
        angle_a = entity_ping_pong_deg(&ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a,
                &ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer, step_a, -0xA, 0x3B);
        angle_b = entity_ping_pong_deg(&ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24,
                &ACTOR_WORK(ctrl, ActorWorkAim)->move_timer, step_b, -0xA, 0x3B);
        model = actor->bones;
        model[4].rot[1] = angle_b;
        model[14].rot[1] = -angle_a;
        model[3].rot[1] = -angle_b;
        model[24].rot[1] = angle_a;
        collision_act_a_alloc_voice(ctrl);
    } else {
        entity_free_voice(ctrl, 0);
    }

    entity_act_c_step_ctrl_masked(ctrl, 1);
}

void collision_act_a_free_voice(ActorCtrl *ctrl) {
    entity_free_voice(ctrl, 1);
}
