#include "common.h"
#include "actor.h"
#include "include_asm.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

void HoverFlyer_Init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 1;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 1;
    ctrl->flags = (ctrl->flags & 0xFC) | 0xC;
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    ctrl->velocity[0] = 0.0f;
    ctrl->velocity[1] = 0.0f;
    ctrl->velocity[2] = 0.0f;
    ctrl->velocity[3] = 0.0f;
    ctrl->active = 0;
    ctrl->on_hit_a = collision_act_a_push_recover;
    ctrl->on_hit_b = collision_act_a_push_recover;
    ctrl->on_update = collision_w37_a_wing_flap_update;
    ctrl->unk_E0 = collision_w37_a_free_voice;
    ctrl->on_damage = collision_w37_a_fall_step;
    entity_w31_d_queue_step_handler(ctrl, func_0013EBA8);
}

INCLUDE_ASM(func_0013EBA8);
