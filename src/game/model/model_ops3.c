/* Model combat slash and combo slash attack states. */
#include "common.h"
#include "model/model_ops.h"
#include "sdk/stdlib.h"
#include "actor.h"

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(ActorCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_pick_step_handler(
        ActorCtrl *ctrl, s32 chance, void *handler, void *alt_handler);
extern s32 model_behav_try_dodge(ActorCtrl *ctrl);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);

void model_combat_slash(ActorCtrl *ctrl, ModelInstance *target) {
    f32 speed;
    s32 combo_chance;
    s32 dodge_chance;

    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
        ctrl->step_state += 1;
    }

    speed = 0.08f;
    entity_act_c_blend_or_play(ctrl, 0, 8, ctrl->step_timer, 0x14, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 1, 8, ctrl->step_timer, 0x14, speed, 0) == 0) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if ((player_combat_flag[0] != 0) && ((rand() % 0x65) < 0xB) &&
                (model_behav_try_dodge(ctrl) != 0)) {
            return;
        }
    } else if (ctrl->step_timer == 0x14) {
        func_0012F9C0(ctrl, 2);
        if (entity_ctrl_get_target_band(ctrl) >= 2) {
            return;
        }
    }

    if ((ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) &&
            (func_0012FC38(ctrl, 0, 0x14, 0x32) != 0)) {
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
    }

    if (entity_motion_op_ba30(target, 8) != 0) {
        ctrl->actor->anim_flags &= ~1;
        if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag != 0) {
            combo_chance = 0x50;
            dodge_chance = 0xA;
        } else {
            combo_chance = 0x28;
            dodge_chance = 0x32;
        }

        if (entity_w31_d_pick_step_handler(ctrl, combo_chance, model_combat_combo_slash, NULL) !=
                0) {
            return;
        }

        if (entity_w31_d_pick_step_handler(ctrl, dodge_chance, model_combat_dodge_back, NULL) !=
                0) {
            return;
        }

        entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
    }
}

void model_combat_combo_slash(ActorCtrl *ctrl, ModelInstance *target) {
    f32 speed;

    if (ctrl->step_state == 0) {
        if (entity_ctrl_get_target_band(ctrl) >= 2) {
            entity_w31_d_call_step_handler(ctrl, model_combat_idle);

            return;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
        ctrl->step_state += 1;
    }

    speed = 0.08f;
    entity_act_c_blend_or_play(ctrl, 0, 9, ctrl->step_timer, 0x14, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 0x14, speed, 0) == 0) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if ((player_combat_flag[0] != 0) && ((rand() % 0x65) < 0xB)) {
            model_behav_try_dodge(ctrl);
        }

        return;
    } else if (ctrl->step_timer == 0x14) {
        func_0012F9C0(ctrl, 2);
    }

    if ((ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) && (func_0012FC38(ctrl, 1, 1, 0x32) != 0)) {
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
    }

    if (entity_motion_op_ba30(target, 9) != 0) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag != 0) {
            entity_w31_d_queue_step_handler(ctrl, model_combat_dodge_back);
        } else {
            entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
        }
    }
}
