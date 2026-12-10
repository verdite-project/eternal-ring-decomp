/* Model stalker combat states and update/damage callbacks. */
#include "common.h"
#include "model/model_behav.h"
#include "actor.h"

// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(
        ModelBehavCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern void entity_act_c_step_ctrl(void *ctrl, void *target);
// match: map_w38_h2.c declares s32 return matching callsite schedule
extern void entity_w44_e_spawn_aimed_bone_spell(
        ModelBehavCtrl *ctrl, s32 effect_id, s32 param_a, s32 param_b);
extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void func_00137428(ModelBehavCtrl *ctrl);
extern void func_001374C8(ModelBehavCtrl *ctrl, ModelInstance *target);
extern void func_001378D8(ModelBehavCtrl *ctrl, f32 target_dist);

void model_behav_stalk_approach(ModelBehavCtrl *ctrl) {
    func_001378D8(ctrl, ctrl->range_max);
    entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x5A, 1, D_00359380);
    entity_w41_b_set_band_step_handler(ctrl, func_001374C8, NULL, model_behav_stalk_wait,
            model_behav_stalk_retreat, func_00137428);
}

void model_behav_stalk_wait(ModelBehavCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        if (ctrl->state_flags == 0x3F) {
            ctrl->wait_timer = entity_rand_range(0xA, 0x1E);
        } else {
            ctrl->wait_timer = entity_rand_range(0x32, 0x50);
        }

        ctrl->step_state += 1;
    }

    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x5A, 1, D_00359384);
    func_001378D8(ctrl, ctrl->range_max - 1.0f);
    if (entity_w41_b_set_band_step_handler(ctrl, func_001374C8, model_behav_stalk_approach, NULL,
                model_behav_stalk_retreat, func_00137428) == 0) {
        if (ctrl->step_timer >= ctrl->wait_timer) {
            entity_w31_d_queue_step_handler(ctrl, model_behav_stalk_attack);
        }
    }
}

void model_behav_stalk_retreat(ModelBehavCtrl *ctrl) {
    func_001378D8(ctrl, ctrl->range_min - 1.0f);
    entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x5A, 1, D_00359388);
    entity_w41_b_set_band_step_handler(ctrl, model_behav_stalk_approach, model_behav_stalk_approach,
            model_behav_stalk_wait, NULL, func_00137428);
}

void model_behav_stalk_attack(ModelBehavCtrl *ctrl, ModelInstance *target) {
    func_001378D8(ctrl, ctrl->range_min);
    if (entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x14, 0, D_0035938C) != 0) {
        if (target->bones[0].frame_timer == 0x12C) {
            entity_w44_e_spawn_aimed_bone_spell(ctrl, 0x81, 1, 0x1E);
        }

        if (entity_motion_op_ba30(target, 0xA) != 0) {
            entity_w31_d_call_step_handler(ctrl, func_00137428);
        }
    }
}

void model_behav_stalk_on_damage(ModelBehavCtrl *ctrl) {
    ctrl->work48.raw = 0;
    ctrl->push_scale = D_00359390;
    if (effect_push_step_primary(ctrl, 3) != 0) {
        ctrl->push_scale = D_00359394;
        entity_w31_d_queue_step_handler(ctrl, func_00137428);
    }
}

void model_behav_stalk_update(ModelBehavCtrl *ctrl, ModelInstance *target) {
    entity_act_c_step_ctrl(ctrl, target);
}
