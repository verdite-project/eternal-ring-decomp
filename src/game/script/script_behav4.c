/* Script-driven guard entity alert and attack states (part 4: 0x0013BA50 - 0x0013BD28). */
#include "common.h"
#include "script/script_behav.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern void entity_w44_e_set_forward_velocity(ActorCtrl *ctrl, f32 speed);
extern f32 entity_w31_d_move_forward_xz_velocity(ActorCtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(ActorCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

void script_behav_guard_alert(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_10 = entity_rand_range(0xB4, 0x12C);
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.1f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 1:
        entity_w44_e_set_forward_velocity(ctrl, D_0035BAB0);
        ctrl->step_timer = 0;
        ctrl->step_state++;
    /* fallthrough */
    case 2:
        entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BAB4, D_0035BAB8);
        if (ctrl->step_timer >= 0x1F) {
            ctrl->step_state++;
        }

        break;
    case 3:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_ba30(actor, 1) != 0) {
            if (entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack, NULL,
                        script_behav_guard_patrol, script_behav_guard_patrol,
                        script_behav_guard_patrol) != 0) {
                actor->anim_flags &= 0xFE;

                return;
            }

            ctrl->step_state = 1;
        }

        break;
    }

    if (--ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_10 < 0) {
        entity_w31_d_queue_step_handler(ctrl, script_behav_guard_patrol);
    }
}

void script_behav_guard_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    s16 state;

    state = ctrl->step_state;
    switch (state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 4, 0, 0.3f) != 0) {
            if (actor->bones[0].frame_timer >= 0x1E) {
                ACTOR_WORK(ctrl, ActorWorkAnchor)->hit_flag = 0;
                ctrl->step_state++;
                ctrl->wait_timer = 0;
            } else if (actor->bones[0].frame_timer == 0xF) {
                func_0012F9C0(ctrl, 2);
            }

            if (entity_ctrl_get_target_band(ctrl) >= 2) {
                entity_w31_d_queue_step_handler(ctrl, script_behav_guard_attack_end);

                return;
            }
        }

        break;
    case 1:
        if (ACTOR_WORK(ctrl, ActorWorkAnchor)->hit_flag == 0 &&
                func_0012FC38(ctrl, 0, 0x14, 0x32) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->hit_flag = (s8)state;
        }

        if (entity_motion_op_ba30(actor, 8) != 0) {
            ctrl->wait_timer++;
            if (ctrl->wait_timer >= 0xA) {
                entity_w31_d_call_step_handler(ctrl, script_behav_guard_patrol);

                return;
            }
        }

        break;
    default:
        break;
    }
}

void script_behav_guard_attack_end(ActorCtrl *ctrl) {
    if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x28, 0, 0.07f) != 0) {
        entity_w31_d_queue_step_handler(ctrl, script_behav_guard_patrol);
    }

    entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack, NULL, NULL, NULL, NULL);
}
