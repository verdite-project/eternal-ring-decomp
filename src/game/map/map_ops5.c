/* Map guardian lunge attack, cleanup, hit reaction, and transition helpers. */
#include "map/map_ops.h"
#include "actor.h"

extern void entity_act_c_step_ctrl_masked(MapEntityCtrl *ctrl, s32 slot);
extern s32 entity_act_c_blend_channels(
        MapEntityCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern void func_0012F9C0(MapEntityCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(MapEntityCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_move_forward_xz_velocity(MapEntityCtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_scale_xz_velocity_and_move(MapEntityCtrl *ctrl, f32 dist);
extern f32 entity_w31_d_turn_toward_target(MapEntityCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(MapEntityCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_change_band_step_handler typedef
extern s32 entity_w41_b_change_band_step_handler(MapEntityCtrl *ctrl, void *branch_a,
        void *branch_b, void *branch_c, void *branch_d, void *branch_e);
extern void func_0014B528(MapEntityCtrl *ctrl, ModelInstance *actor);
extern void map_w49_e_guardian_cast(MapEntityCtrl *ctrl, ModelInstance *actor);
extern s32 effect_push_and_step_motion(MapEntityCtrl *ctrl, s32 param_a, s32 param_b);

void map_guardian_action_lunge(MapEntityCtrl *ctrl, ModelInstance *actor) {
    s16 state;

    state = ctrl->step_state;
    switch (state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 0xA, ctrl->step_timer, 0x1E, 0, D_003599A8) != 0) {
            ctrl->hit_flag_a = 0;
            func_0012F9C0(ctrl, 4);
            entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BE00, D_0035BE08);
            ctrl->step_state += 1;
        } else {
            entity_w31_d_scale_xz_velocity_and_move(ctrl, D_003599AC);
        }

        break;
    case 1:
        entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BE04, D_0035BE08);
        if (ctrl->hit_flag_a == 0) {
            if (func_0012FC38(ctrl, 2, 8, 0x3E7) != 0) {
                ctrl->hit_flag_a = state;
            }
        }

        if (entity_act_c_is_anim_finished(actor, 1, 0xA) != 0) {
            ctrl->step_state += 1;
        }

        break;
    case 2:
        if (entity_w31_d_scale_xz_velocity_and_move(ctrl, D_0035BE0C) < D_0035BE10) {
            entity_w31_d_queue_step_handler(ctrl, map_guardian_action_idle);
        }

        break;
    }
}

void map_guardian_cleanup(MapEntityCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);
    ctrl->swim_timer -= 1;
}

void map_guardian_on_hit(MapEntityCtrl *ctrl) {
    if (effect_push_and_step_motion(ctrl, 3, 7) != 0) {
        entity_w31_d_call_step_handler(ctrl, map_guardian_action_idle);
    }
}

s32 map_guardian_check_transitions(MapEntityCtrl *ctrl) {
    return entity_w41_b_change_band_step_handler(ctrl, map_guardian_branch_lunge,
            map_guardian_branch_approach, map_guardian_branch_patrol, map_guardian_branch_guard,
            func_0014B528);
}

void map_guardian_play_idle(MapEntityCtrl *ctrl) {
    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    entity_act_c_blend_channels(ctrl, 3, 0xE, ctrl->step_timer, 0x14, 1, D_003599B0);
}

s32 map_guardian_check_wait(MapEntityCtrl *ctrl) {
    if ((D_001FFB06[0] != 0) || (ctrl->swim_timer > 0)) {
        return 0;
    }

    entity_w31_d_queue_step_handler(ctrl, map_w49_e_guardian_cast);

    return 1;
}
