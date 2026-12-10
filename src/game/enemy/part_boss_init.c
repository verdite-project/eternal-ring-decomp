#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

void PartBoss_Init(ActorCtrl *ctrl) {
    s32 i;

    for (i = 17; i < 24; i++) {
        ctrl->actor->bones[i].skip_anim = 1;
    }

    ctrl->actor->bones[24].skip_anim = 1;
    entity_set_part_flag(ctrl->actor, 0x1A, 2);
    ctrl->velocity[0] = 0.0f;
    ctrl->velocity[1] = 0.0f;
    ctrl->velocity[2] = 0.0f;
    ctrl->velocity[3] = 0.0f;
    ctrl->on_update = collision_act_b_boss_release;
    ACTOR_AUX(ctrl, ActorAuxEvent)->event_fn = collision_act_b_boss_sync_parts;
    ctrl->on_hit_a = collision_act_b_boss_on_die;
    ctrl->on_hit_b = collision_act_b_boss_on_die;
    ctrl->on_damage = func_0013FCF8;
    entity_w31_d_queue_step_handler(ctrl, collision_act_b_boss_idle);
}
