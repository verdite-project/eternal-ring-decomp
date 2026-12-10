/* Model attack step, event callbacks, turn animation, and flyer setup (part 2: 0x0013A1A0 - 0x0013A490). */
#include "common.h"
#include "model/model_act_a.h"
#include "actor.h"

// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(
        ModelActACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern void *entity_actor_spawn_local_effect(ModelInstance *actor, s8 effect_id, f32 *local_pos);
extern s32 entity_play_sfx_1c4(ModelActACtrl *ctrl);
extern s32 effect_push_step_primary(ModelActACtrl *ctrl, s32 anim_base);
extern s32 effect_burst_run(ModelActACtrl *ctrl, ModelInstance *actor);
extern void script_behav_set_handlers_b(ModelActACtrl *ctrl);
extern void entity_act_c_step_ctrl(ModelActACtrl *ctrl, ModelInstance *actor);
extern void func_0012F9C0(ModelActACtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ModelActACtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_turn_toward_target(ModelActACtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(ModelActACtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(ModelActACtrl *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(ModelActACtrl *ctrl);
extern void func_0013A490(ModelActACtrl *ctrl);

void model_act_a_attack_step(ModelActACtrl *ctrl, ModelInstance *target) {
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = 0;
        ctrl->step_state += 1;
        ctrl->hit_flag = 0;
    }

    if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x14, 0, D_00359458) != 0) {
        if (target->bones[0].frame_timer == 0xF) {
            func_0012F9C0(ctrl, 2);
        }

        if (ctrl->hit_flag == 0) {
            if (func_0012FC38(ctrl, 0, 0x13, 0x1C) != 0) {
                ctrl->hit_flag = 1;
            }
        }

        if (entity_motion_op_ba30(target, 8) != 0) {
            ctrl->wait_timer += 1;
            if (ctrl->wait_timer >= 0x1E) {
                entity_w31_d_call_step_handler(ctrl, model_act_a_check_alert);
            }
        }
    } else {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
    }
}

void model_act_a_on_update(ModelActACtrl *ctrl, ModelInstance *target) {
    entity_act_c_step_ctrl(ctrl, target);
}

void model_act_a_on_damage(ModelActACtrl *ctrl) {
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, model_act_a_check_alert);
    }
}

void model_act_a_on_alert(ModelActACtrl *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == model_act_a_idle_anim) {
        entity_play_sfx_1c4(ctrl);
        entity_w31_d_queue_step_handler(ctrl, model_act_a_check_alert);
    }
}

void model_act_a_on_death(ModelActACtrl *ctrl, ModelInstance *target) {
    if (ctrl->step_state == 0) {
        entity_actor_spawn_local_effect(target, 0x13, NULL);
    }

    effect_burst_run(ctrl, target);
}

s32 model_act_a_step_turn_anim(ModelActACtrl *ctrl) {
    s32 done = entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x14, 0, D_0035945C);

    if (done != 0) {
        ctrl->actor->anim_flags &= 0xFE;
    }

    return done;
}

void model_act_a_init_flyer(ModelActACtrl *ctrl) {
    ctrl->sub_phase = 0;
    ctrl->work_24 = 0;
    ctrl->dash_count = 0;
    ctrl->orbit_target = NULL;
    ctrl->turn_rate = 0.0f;
    ctrl->move_speed = 0.0f;
    script_behav_set_handlers_b(ctrl);
    if (ctrl->actor->clip_dist == 0.0f) {
        ctrl->actor->clip_dist = 1000.0f;
    }

    ctrl->ctrl_flags = (ctrl->ctrl_flags | 8) & 0xFD;
    entity_w31_d_queue_step_handler(ctrl, func_0013A490);
}
