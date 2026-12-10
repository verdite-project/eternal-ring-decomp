#include "common.h"
#include "actor.h"
#include "entity/entity_w31_d.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

void Colossus_Init(ActorCtrl *ctrl) {
    ctrl->on_update = colossus_update;
    ctrl->unk_E0 = colossus_on_die_fx;
    ACTOR_WORK(ctrl, ActorWorkBoneFx)->primary_fx[0] = NULL;
    ACTOR_WORK(ctrl, ActorWorkBoneFx)->primary_fx[2] = NULL;
    ACTOR_WORK(ctrl, ActorWorkBoneFx)->primary_fx[1] = NULL;
    ACTOR_WORK(ctrl, ActorWorkBoneFx)->aux_fx[1] = NULL;
    ACTOR_WORK(ctrl, ActorWorkBoneFx)->aux_fx[0] = NULL;
    ctrl->on_hit_b = ctrl->on_hit_a = colossus_on_push;
    ctrl->unk_F8 = colossus_on_wake;
    ctrl->on_damage = colossus_on_death;
    entity_w31_d_queue_step_handler(ctrl, colossus_idle_sleep);
}
