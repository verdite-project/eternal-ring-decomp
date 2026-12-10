/* Map guardian two-hit melee combo action (0x0014B898 - 0x0014BA74). */
#include "common.h"
#include "map/map_w49_e.h"
#include "actor.h"

extern s32 entity_act_c_blend_channels(
        MapW49ECtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(MapW49ECtrl *ctrl, void *handler);
extern f32 entity_w31_d_scale_xz_velocity_and_move(MapW49ECtrl *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(MapW49ECtrl *ctrl, f32 speed);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(void *ctrl, s32 channel);
extern s32 func_0012FC38(MapW49ECtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void map_guardian_action_lunge(MapW49ECtrl *ctrl, ModelInstance *actor);

void map_w49_e_guardian_combo(MapW49ECtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_scale_xz_velocity_and_move(ctrl, D_0035BDFC);
        entity_w31_d_turn_toward_target(ctrl, 50.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 8, ctrl->step_timer, 8, 0, D_003599A0) != 0) {
            func_0012F9C0(ctrl, 2);
            ctrl->hit_flag_a = 0;
            ctrl->step_state += 1;
        }

        break;
    case 1:
        entity_w31_d_scale_xz_velocity_and_move(ctrl, D_0035BDFC);
        if ((ctrl->hit_flag_a == 0) && (func_0012FC38(ctrl, 0, 2, 0x10) != 0)) {
            ctrl->hit_flag_a = 1;
        }

        if (entity_act_c_is_anim_finished(actor, 0, 8) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 9, ctrl->step_timer, 0xA, 0, D_003599A4) != 0) {
            func_0012F9C0(ctrl, 3);
            ctrl->hit_flag_b = 0;
            ctrl->step_state += 1;
        }

        break;
    case 3:
        if ((ctrl->hit_flag_b == 0) && (func_0012FC38(ctrl, 1, 1, 0xD) != 0)) {
            ctrl->hit_flag_b = 1;
        }

        if (entity_act_c_is_anim_finished(actor, 0, 9) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_guardian_action_lunge);
        }

        break;
    }
}
