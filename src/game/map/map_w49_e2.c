/* Map guardian two-hit melee combo action (0x0014B898 - 0x0014BA74). */
#include "common.h"
#include "map/map_w49_e.h"
#include "actor.h"

extern s32 entity_act_c_blend_channels(
        ActorCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern f32 entity_w31_d_scale_xz_velocity_and_move(ActorCtrl *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(void *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void map_guardian_action_lunge(ActorCtrl *ctrl, ModelInstance *actor);

void map_w49_e_guardian_combo(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_scale_xz_velocity_and_move(ctrl, D_0035BDFC);
        entity_w31_d_turn_toward_target(ctrl, 50.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 8, ctrl->step_timer, 8, 0, 0.35f) != 0) {
            func_0012F9C0(ctrl, 2);
            ACTOR_WORK(ctrl, ActorWorkHover)->hit_flag_a = 0;
            ctrl->step_state += 1;
        }

        break;
    case 1:
        entity_w31_d_scale_xz_velocity_and_move(ctrl, D_0035BDFC);
        if ((ACTOR_WORK(ctrl, ActorWorkHover)->hit_flag_a == 0) &&
                (func_0012FC38(ctrl, 0, 2, 0x10) != 0)) {
            ACTOR_WORK(ctrl, ActorWorkHover)->hit_flag_a = 1;
        }

        if (entity_act_c_is_anim_finished(actor, 0, 8) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 9, ctrl->step_timer, 0xA, 0, 0.3f) != 0) {
            func_0012F9C0(ctrl, 3);
            ACTOR_WORK(ctrl, ActorWorkHover)->hit_flag_b = 0;
            ctrl->step_state += 1;
        }

        break;
    case 3:
        if ((ACTOR_WORK(ctrl, ActorWorkHover)->hit_flag_b == 0) &&
                (func_0012FC38(ctrl, 1, 1, 0xD) != 0)) {
            ACTOR_WORK(ctrl, ActorWorkHover)->hit_flag_b = 1;
        }

        if (entity_act_c_is_anim_finished(actor, 0, 9) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_guardian_action_lunge);
        }

        break;
    }
}
