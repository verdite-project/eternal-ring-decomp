/* Model sentinel update, clear-beam, and damage reaction callbacks. */
#include "common.h"
#include "model/model_behav.h"
#include "actor.h"
#include "game/entity.h"

extern void entity_aim_bone_clamped_deg(
        ModelInstance *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 model_w46_i_sentinel_set_beam_alpha(ActorCtrl *ctrl, f32 alpha);
extern void model_w41_d_sentinel_start_dash(ActorCtrl *ctrl, s32 band);

void model_behav_sentinel_update(ActorCtrl *ctrl, ModelInstance *target) {
    if (ctrl->entity_id == 0x3C) {
        ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase = 1;
    }

    if (ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase != 0) {
        target->bones[4].skip_anim = 1;
        entity_act_c_step_ctrl(ctrl, target);
        entity_w31_a_update_actor_matrices(target);
        entity_aim_bone_clamped_deg(target, 4, 3, ctrl->target_pos, D_0032FE58, 10.0f);
    } else {
        target->bones[4].skip_anim = 0;
        entity_act_c_step_ctrl(ctrl, target);
    }
}

void model_behav_sentinel_clear_beam(ActorCtrl *ctrl) {
    model_w46_i_sentinel_set_beam_alpha(ctrl, 0.0f);
}

void model_behav_sentinel_on_damage(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase = 0;
        ctrl->push_scale = 1.0f;
        model_w46_i_sentinel_set_beam_alpha(ctrl, 0.0f);
    }

    if (effect_push_step_primary(ctrl, 3) != 0) {
        ctrl->push_scale = 0.6f;
        ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase = 1;
        entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
        model_w41_d_sentinel_start_dash(ctrl, entity_ctrl_get_target_band(ctrl));
    }
}
