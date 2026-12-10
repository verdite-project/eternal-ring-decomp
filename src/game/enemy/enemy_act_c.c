/* Enemy linked action callbacks: init, wait, and idle turn (0x00154B38 - 0x00154DD7). */
#include "common.h"
#include "enemy/enemy_act_c.h"
#include "actor.h"
#include "game/entity.h"
#include "game/enemy.h"

void enemy_act_c_init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 0;
    entity_act_c_blend_channels(ctrl, 3, 0, ctrl->step_timer, 0x5A, 1, 0.1f);
    if (enemy_w30_a_dispatch_by_band(ctrl, enemy_act_c_wait_step, 0) != 0) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 1;

        return;
    }

    if (enemy_act_c_has_linked_track(ctrl) != 0) {
        entity_set_step_state(ctrl, enemy_act_c_wait_step, entity_rand_range(0x14, 0x1E));
    }
}

void enemy_act_c_wait_step(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        Actor_PlaySfx(ctrl, 3);
        ctrl->step_state++;
    }

    if (entity_act_c_blend_channels(ctrl, 3, 9, ctrl->step_timer, 0xA, 0, 0.1f) != 0) {
        if (entity_motion_op_ba30(actor, 9) != 0) {
            entity_w41_b_set_band_step_handler(ctrl, enemy_act_c_lunge, Strafe_HopAroundTarget,
                    Strafe_HopAroundTarget, Strafe_HopAroundTarget, enemy_act_c_idle_turn);
        }

        if (actor->bones[0].frame_timer >= 0x28U) {
            entity_w31_d_turn_toward_target(ctrl, 20.0f);
        }
    }
}

void enemy_act_c_idle_turn(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 raw_yaw;
    f32 delta_yaw;

    if (ctrl->step_state == 0) {
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw = actor->rot[1];
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = 0;
    }

    if (entity_w41_b_set_band_step_handler(
                ctrl, enemy_act_c_lunge, Strafe_HopAroundTarget, Strafe_HopAroundTarget, Strafe_HopAroundTarget, NULL) != 0) {
        return;
    }

    if (entity_act_c_blend_channels(ctrl, 3, 0xC, ctrl->step_timer, 6, 0, 0.3f) == 0) {
        return;
    }

    raw_yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
    delta_yaw = entity_act_h_wrap_angle_diff((raw_yaw - (f32)(s32)(raw_yaw / TWO_PI) * TWO_PI) - PI,
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw);
    ACTOR_WORK(ctrl, ActorWorkLinked)->turn_yaw_diff = delta_yaw;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0]++;
    if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw, delta_yaw,
                ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0], 0x28) != 0) {
        entity_w31_d_queue_step_handler(ctrl, Strafe_HopAroundTarget);
    }
}
