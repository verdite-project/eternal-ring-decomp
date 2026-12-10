/* Wing-boss idle turn, action selection, strafe circle, and dash attack (0x00132E80 - 0x00133457). */
#include "common.h"
#include "entity/entity_act_f.h"
#include "actor.h"
#include "game/entity.h"
#include "sdk/stdlib.h"

void entity_act_f_idle_turn(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.1f) != 0) {
            entity_w44_e_set_forward_velocity(ctrl, D_0035B9DC);
            ctrl->step_state++;
        }

        break;
    case 1:
        if (actor->bones[0].frame_timer == 0x14 || actor->bones[0].frame_timer == 0x50) {
            entity_w44_e_set_forward_velocity(ctrl, D_0035B9DC);
            if (entity_ctrl_get_target_band(ctrl) != 3) {
                entity_w31_d_queue_step_handler(ctrl, entity_w42_h_select_band_action);
            }
        }

        entity_w31_d_turn_toward_target(ctrl, 50.0f);
        entity_w31_d_move_forward_xz_velocity(ctrl, D_0035B9E0, D_0035B9E4);
        break;
    }
}

void entity_act_f_select_next(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer =
                (ctrl->prev_step_fn == entity_act_f_dash_attack);
        Actor_PlaySfx(ctrl, 4);
    }

    if (entity_act_f_jump_arc(ctrl, actor, &D_0032FCF0) == 0) {
        return;
    }

    if ((ACTOR_WORK(ctrl, ActorWorkAim)->action_timer != 0) && ((rand() % 100) < 0x33)) {
        entity_w31_d_queue_step_handler(ctrl, ActorCombat_LeapAttack);

        return;
    }

    if (D_0032FD08[0] < 100.0f) {
        entity_w31_d_queue_step_handler(ctrl, entity_act_f_dash_attack);

        return;
    }

    entity_w31_d_queue_step_handler(ctrl, entity_w42_h_select_band_action);
}

void entity_act_f_strafe_circle(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 yaw_diff;
    s32 prev_state;
    f32 dir;
    f32 speed;
    f32 max_speed;

    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1] = 0.08f;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2] = 1.5f;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = -1;
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = 0.0f;
        ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = 0;
    }

    yaw_diff = entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos);
    if (((20.0f * PI) / 180.0f) < entity_w31_d_abs_turn_toward_target(ctrl, 15.0f)) {
        entity_motion_op_b930(ctrl, 0, ctrl->step_timer, 8, 1, 0.1f);

        return;
    }

    prev_state = ACTOR_WORK(ctrl, ActorWorkAim)->action_timer;
    if (prev_state == 0xA) {
        if (yaw_diff <= DEG_TO_RAD(2.0f)) {
            dir = 1.0f;
        } else {
            dir = -1.0f;
        }
    } else {
        if (-DEG_TO_RAD(2.0f) <= yaw_diff) {
            dir = -1.0f;
        } else {
            dir = 1.0f;
        }
    }

    if (dir >= 1.0f) {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0xA;
    } else {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0xB;
    }

    speed = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] +
            (dir * ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1]);
    max_speed = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2];
    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = speed;
    if (speed < -max_speed) {
        speed = -max_speed;
    } else if (max_speed < speed) {
        speed = max_speed;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = speed;
    if (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer != prev_state) {
        ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = 0;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer++;
    entity_motion_op_b930(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->action_timer,
            ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer, 0xA, 1, 0.1f);
    entity_actor_move_strafe(actor, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], 1.0f);
    entity_w41_b_set_band_step_handler(ctrl, entity_act_f_dash_attack, entity_act_f_dash_attack,
            NULL, entity_act_f_idle_turn, entity_w42_h_select_band_action);
}

void entity_act_f_dash_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 delta_y;

    if (ctrl->step_state == 0) {
        delta_y = (ctrl->target_pos[1] + 150.0f) - actor->pos[1];
        if ((delta_y > 50.0f) || (delta_y < -150.0f)) {
            entity_w31_d_queue_step_handler(ctrl, ActorCombat_LeapAttack);

            return;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
        ctrl->step_state++;
    }

    if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x14, 0, 0.08f) == 0) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if ((player_combat_flag[0] != 0) && ((rand() % 100) < 0x1F)) {
            entity_w31_d_queue_step_handler(ctrl, entity_act_f_select_next);
        }

        return;
    }

    if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) {
        if (func_0012FC38(ctrl, 0, 0xA, 0x23) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
        }
    }

    if (entity_motion_op_ba30(actor, 8) != 0) {
        ctrl->actor->anim_flags &= 0xFE;
        entity_w31_d_pick_step_handler(ctrl,
                (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag != 0) ? 0xA : 0x23,
                ActorCombat_LeapAttack, entity_w42_h_select_band_action);
    } else if (actor->bones[0].frame_timer == 0xA) {
        Actor_PlaySfx(ctrl, 2);
    }
}
