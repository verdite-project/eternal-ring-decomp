/* Colossus melee attack, core beam attack, and hover wait states (0x00143790 - 0x00143CFB). */
#include "common.h"
#include "map/map_w37_d.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"

extern f64 fabs(f64 value);
extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern f32 entity_ctrl_yaw_diff_to_target(void *ctrl);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_pick_step_handler(
        void *ctrl, s32 weight, void *handler_a, void *handler_b);
extern void *func_0012C360(void *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
/* retail compiled this caller against a void declaration (the function returns s32) */
extern void func_0012F9C0(void *ctrl, s32 channel);
extern s32 func_0012FC38(void *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void colossus_idle_sleep(ActorCtrl *ctrl);
extern void colossus_patrol_step(ActorCtrl *ctrl, ModelInstance *actor);
extern void colossus_select_attack(ActorCtrl *ctrl, ModelInstance *actor);
extern void colossus_hover_track(ActorCtrl *ctrl);
extern void func_00143480(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_w47_j_colossus_slam_attack(ActorCtrl *ctrl, ModelInstance *actor);

void map_w37_d_colossus_melee_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    s16 step_state;
    s32 bone_state;

    step_state = ctrl->step_state;
    bone_state = actor->bones[0].frame_timer;
    switch (step_state) {
    case 0:
        ctrl->step_state = 1;
        ctrl->wait_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
    /* fallthrough */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 4.0f);
        if ((entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x10, 0, 0.15f) != 0) &&
                (bone_state >= 0x28)) {
            ctrl->step_state = 2;
        }

        break;
    case 2:
        if (entity_motion_op_ba30(actor, 8) != 0) {
            ctrl->wait_timer += 1;
            if ((s16)ctrl->wait_timer >= 0x15) {
                ctrl->step_timer = 0;
                ctrl->step_state = 3;
            }
        } else {
            if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) {
                if (func_0012FC38(ctrl, 0, 0x2E, 0x3E7) != 0) {
                    ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
                }
            }

            if (bone_state == 0x32) {
                func_0012F9C0(ctrl, 3);
            }

            if (bone_state == 0x3C) {
                func_0012F9C0(ctrl, 2);
            }
        }

        break;
    case 3:
        if (entity_motion_op_b890(ctrl, 0xE, ctrl->step_timer, 0xA, 0, 0.3f) != 0) {
            if (entity_motion_op_ba30(actor, 0xE) != 0) {
                entity_w31_d_queue_step_handler(ctrl, func_00143480);
            }
        }

        break;
    }
}

void map_w37_d_colossus_beam_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 yaw_diff;
    f32 max_yaw;
    f32 clamped_yaw;
    s32 next_timer;

    switch (ctrl->step_state) {
    case 0:
        func_0012F9C0(ctrl, 4);
        ctrl->step_state = 1;
    /* fallthrough */
    case 1:
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x32, 0, 0.08f) != 0) {
            if (entity_motion_op_ba30(actor, 9) != 0) {
                ctrl->wait_timer = 0;
                ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = -1;
                ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = actor->rot[1];
                colossus_set_core_visible(actor, 0);
                ctrl->step_state = 2;
            }
        } else {
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
        }

        break;
    case 2:
        yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
        max_yaw = (D_0035BC48 * PI) / 180.0f;
        clamped_yaw = -max_yaw;
        if (!(yaw_diff < clamped_yaw)) {
            clamped_yaw = yaw_diff;
            if (max_yaw < yaw_diff) {
                clamped_yaw = max_yaw;
            }
        }

        entity_act_h_ease_angle_toward(
                &ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], actor->rot[1] + clamped_yaw, 20.0f);
        colossus_aim_core_bone(actor, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0]);
        if ((fabs((f64)yaw_diff) <= (f64)((D_0035BC48 * PI) / 180.0f)) &&
                (ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer < 0xB5) &&
                (entity_ctrl_get_target_band(ctrl) < 2)) {
            break;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = entity_rand_range(0x14, 0x3C);
        ctrl->step_state = 3;
        break;
    case 3:
        next_timer = ACTOR_WORK(ctrl, ActorWorkAim)->action_timer - 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = next_timer;
        if (next_timer < 0) {
            colossus_set_core_visible(actor, 1);
            entity_w31_d_queue_step_handler(ctrl, func_00143480);
        }

        break;
    }

    if ((u32)((u16)ctrl->step_state - 2) < 2U) {
        ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer += 1;
        if ((ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer & 0xF) == 0) {
            f32 beam_rot[4];

            beam_rot[0] = 0.0f;
            beam_rot[1] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0];
            beam_rot[2] = 0.0f;
            beam_rot[3] = 0.0f;
            func_0012C360(ctrl, 0x8D, 1, actor->bones[14].mat[3], beam_rot);
        }
    }
}

void map_w37_d_colossus_hover_wait(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = entity_rand_range(0x1E, 0xB4);
        ctrl->step_state += 1;
    }

    if ((entity_motion_op_b890(ctrl, 0xC, ctrl->step_timer, 0xA, 1, 0.3f) != 0) &&
            (ctrl->step_timer >= 0x3D)) {
        entity_w31_d_queue_step_handler(ctrl, map_w47_j_colossus_slam_attack);
    }

    if (entity_w41_b_set_band_step_handler(ctrl, colossus_select_attack, NULL, NULL,
                colossus_hover_track, colossus_idle_sleep) != 0) {
        return;
    }

    ctrl->wait_timer -= 1;
    if ((s16)ctrl->wait_timer < 0) {
        entity_w31_d_pick_step_handler(
                ctrl, 0x50, colossus_patrol_step, map_w47_j_colossus_slam_attack);
    }
}
