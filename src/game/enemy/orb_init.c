#include "common.h"
#include "actor.h"
#include "effect/effect_behav.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"

void Orb_Init(ActorCtrl *ctrl, ModelInstance *actor) {
    func_0012B0D0(actor);
    ctrl->on_update = effect_orb_update;
    ctrl->on_check_guard = effect_orb_check_child_hit;
    ACTOR_WORK(ctrl, ActorWorkLinkedFx)->linked = NULL;
    ctrl->on_hit_b = ctrl->on_hit_a = effect_orb_on_hit;
    ctrl->on_damage = effect_orb_on_damage;
    ctrl->actor->bones[5].skip_anim = 1;
    ctrl->flags |= 8;
    ctrl->actor->clip_dist = 1100.0f;
    effect_orb_choose_mode(ctrl);
}
