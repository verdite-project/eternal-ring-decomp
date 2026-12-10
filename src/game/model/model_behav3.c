/* Model stalker combat states and update/damage callbacks. */
#include "common.h"
#include "model/model_behav.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern void entity_act_c_step_ctrl(void *ctrl, void *target);
// match: map_w38_h2.c declares s32 return matching callsite schedule
extern void *entity_w44_e_spawn_aimed_bone_spell(
        ActorCtrl *ctrl, s32 effect_id, s32 param_a, s32 param_b);
extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

void model_behav_stalk_approach(ActorCtrl *ctrl) {
    func_001378D8(ctrl, ctrl->target_range.thresholds[3]);
    entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x5A, 1, 0.08f);
    entity_w41_b_set_band_step_handler(ctrl, func_001374C8, NULL, model_behav_stalk_wait,
            model_behav_stalk_retreat, func_00137428);
}

void model_behav_stalk_wait(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        if (ctrl->entity_id == 0x3F) {
            ctrl->wait_timer = entity_rand_range(0xA, 0x1E);
        } else {
            ctrl->wait_timer = entity_rand_range(0x32, 0x50);
        }

        ctrl->step_state += 1;
    }

    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x5A, 1, 0.08f);
    func_001378D8(ctrl, ctrl->target_range.thresholds[3] - 1.0f);
    if (entity_w41_b_set_band_step_handler(ctrl, func_001374C8, model_behav_stalk_approach, NULL,
                model_behav_stalk_retreat, func_00137428) == 0) {
        if (ctrl->step_timer >= ctrl->wait_timer) {
            entity_w31_d_queue_step_handler(ctrl, model_behav_stalk_attack);
        }
    }
}

void model_behav_stalk_retreat(ActorCtrl *ctrl) {
    func_001378D8(ctrl, ctrl->target_range.thresholds[2] - 1.0f);
    entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x5A, 1, 0.08f);
    entity_w41_b_set_band_step_handler(ctrl, model_behav_stalk_approach, model_behav_stalk_approach,
            model_behav_stalk_wait, NULL, func_00137428);
}

void model_behav_stalk_attack(ActorCtrl *ctrl, ModelInstance *target) {
    func_001378D8(ctrl, ctrl->target_range.thresholds[2]);
    if (entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x14, 0, 0.1f) != 0) {
        if (target->bones[0].frame_timer == 0x12C) {
            entity_w44_e_spawn_aimed_bone_spell(ctrl, 0x81, 1, 0x1E);
        }

        if (entity_motion_op_ba30(target, 0xA) != 0) {
            entity_w31_d_call_step_handler(ctrl, func_00137428);
        }
    }
}

void model_behav_stalk_on_damage(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkBeam)->work48.raw = 0;
    ctrl->push_scale = 0.9f;
    if (effect_push_step_primary(ctrl, 3) != 0) {
        ctrl->push_scale = 0.2f;
        entity_w31_d_queue_step_handler(ctrl, func_00137428);
    }
}

void model_behav_stalk_update(ActorCtrl *ctrl, ModelInstance *target) {
    entity_act_c_step_ctrl(ctrl, target);
}
