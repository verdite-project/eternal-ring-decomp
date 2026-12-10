#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"
#include "entity/entity_w31_d.h"

void Sentinel_Init(ActorCtrl *ctrl) {
    ctrl->push_scale = 0.6f;
    ACTOR_WORK(ctrl, ActorWorkBeam)->turn_side = 0;
    ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase = 0;
    ACTOR_WORK(ctrl, ActorWorkBeam)->dash_count = 0;
    ACTOR_WORK(ctrl, ActorWorkBeam)->unk_2C = 0;
    ACTOR_WORK(ctrl, ActorWorkBeam)->work48.beam = NULL;
    ctrl->on_update = model_behav_sentinel_update;
    ctrl->unk_E0 = model_behav_sentinel_clear_beam;
    ctrl->on_hit_a = model_behav_sentinel_on_damage;
    ctrl->on_hit_b = model_behav_sentinel_on_damage;
    ctrl->unk_F8 = model_w46_i_sentinel_on_alert;
    ctrl->on_damage = model_behav_sentinel_on_death;
    entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
}
