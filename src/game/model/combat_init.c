#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"
#include "entity/entity_w31_d.h"
#include "model/model_ops.h"

void ModelCombat_Init(ActorCtrl *ctrl) {
    ctrl->on_update = model_combat_pause;
    ctrl->on_hit_a = model_combat_update_a;
    ctrl->on_hit_b = model_combat_update_b;
    ctrl->on_damage = model_combat_on_hit;
    ctrl->on_alert = model_combat_evade_check;
    ctrl->sight_range = 25000000.0f;
    ctrl->push_scale = 0.4f;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 3, 15, 2);
    entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
}
