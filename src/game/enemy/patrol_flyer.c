#include "common.h"
#include "actor.h"
#include "include_asm.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

void PatrolFlyer_Init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 1;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 1;
    ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase = 0;
    ctrl->flags = (ctrl->flags | 8) & 0xFC;
    ctrl->on_damage = collision_w47_h_fall_and_deactivate;
    ctrl->on_update = collision_act_a_wing_flap_update;
    ctrl->unk_E0 = collision_act_a_free_voice;
    collision_act_a_sync_spawn_pos(ctrl);
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = ctrl->actor->rot[1];
    ctrl->actor->bones[24].skip_anim = 1;
    ctrl->actor->bones[3].skip_anim = 1;
    ctrl->actor->bones[4].skip_anim = 1;
    ctrl->actor->bones[14].skip_anim = 1;
    ctrl->actor->bones[14].rot[0] = 0.0f;
    if (ctrl->actor->clip_dist == 0.0f) {
        ctrl->actor->clip_dist = 2000.0f;
    }

    if (ctrl->actor->engage_range == 0.0f) {
        ctrl->actor->engage_range = 300.0f;
    }

    if (map_zone_c_is_parent_dead(ctrl) != 0) {
        entity_act_e_deactivate(ctrl);

        return;
    }

    entity_w31_d_queue_step_handler(ctrl, func_0013DCF0);
}

INCLUDE_ASM(func_0013DCF0);
