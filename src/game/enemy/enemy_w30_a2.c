/* Wyvern boss alert and chase state machine (0x00155ED8 - 0x00156177). */
#include "common.h"
#include "enemy/enemy_w30_a.h"
#include "game/entity.h"
#include "actor.h"
#include "game/enemy.h"

void enemy_w30_a_wyvern_alert(ActorCtrl *ctrl) {
    s32 band;

    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 1;
    band = entity_ctrl_get_target_band(ctrl);
    if (band != 0) {
        if (band >= 0) {
            if (band < 5) {
                entity_w31_d_call_step_handler(ctrl, enemy_w30_a_wyvern_chase);
            }
        }
    } else {
        entity_w31_d_call_step_handler(ctrl, Wyvern_FlyToGoalAndLand);
    }
}

void enemy_w30_a_wyvern_chase(ActorCtrl *ctrl) {
    s32 band = entity_ctrl_get_target_band(ctrl);

    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = 0;
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[1] = 0;
        ctrl->wait_timer = entity_rand_range(0x3C, 0xB4);
        ctrl->step_state = 1;
    /* fall through */
    case 1:
        entity_act_c_blend_channels(ctrl, 0xF, 0xD, ctrl->step_timer, 0x14, 1, 0.2f);
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) > (D_0035C114 * PI) / 180.0f) {
            if (ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[1] != 0) {
                ACTOR_WORK(ctrl, ActorWorkLinked)->turn_count++;
            }

            enemy_wyvern_reset_swim(ctrl);
            ctrl->step_state = 2;
        } else if (band == 0) {
            entity_w31_d_queue_step_handler(ctrl, Wyvern_FlyToGoalAndLand);
        } else if (ctrl->step_timer > ctrl->wait_timer) {
            enemy_wyvern_check_dead(ctrl);
        }

        break;
    case 2:
        if (enemy_wyvern_step_swim(ctrl, ctrl->target_pos, 1) != 0) {
            ctrl->step_state = 1;
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[1]++;
        }

        break;
    }

    if (ACTOR_WORK(ctrl, ActorWorkLinked)->hit_flag != 0) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = 0;
    } else if ((void *)((ActorCtrl *)ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl) ==
               enemy_wyvern_action_idle) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0]++;
        if (D_0035C0F8 < (f32)ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0]) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = 0;
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_count++;
        }
    }

    if (ACTOR_WORK(ctrl, ActorWorkLinked)->turn_count >= 6 && ctrl->step_state == 1) {
        if (band == 0) {
            entity_w31_d_queue_step_handler(ctrl, Wyvern_FlyToGoalAndLand);
        } else {
            entity_w31_d_queue_step_handler(ctrl, enemy_w37_j_wyvern_sweep_step);
        }
    }
}
