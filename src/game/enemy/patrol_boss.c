#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "include_asm.h"

f32 patrol_boss_charge_start_speed = 4.8f;
f32 patrol_boss_charge_accel = 0.12f;
f32 patrol_boss_charge_max_speed = 5.0f;
f32 patrol_boss_advance_start_speed = 1.0f;
f32 patrol_boss_advance_accel = 0.02f;
f32 patrol_boss_advance_max_speed = 3.5f;
f32 patrol_boss_max_turn_deg = 60.0f;
f32 patrol_boss_tracking_rate = 20.0f;

void PatrolBoss_Die(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        PatrolBoss_RequestMode(ctrl, PATROL_BOSS_ADVANCE);
        if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_mode == PATROL_BOSS_ADVANCE) {
            ctrl->wait_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 1:
        ctrl->wait_timer++;
        if (ctrl->wait_timer >= 41 && entity_act_c_try_play_anim(ctrl, 0, 2, 0.1f, 0) != 0) {
            entity_play_sfx_1c6(ctrl);
            ctrl->wait_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 2:
        if (entity_motion_op_ba30(actor, 2) != 0) {
            ctrl->wait_timer++;
            if (ctrl->wait_timer >= 61) {
                entity_act_e_deactivate(ctrl);
            }
        }

        break;
    }

    if (ctrl->step_state != 2 && entity_act_c_try_play_anim(ctrl, 0, 2, 0.1f, 0) != 0) {
        actor->anim_flags &= 0xFE;
    }
}

void PatrolBoss_Advance(ActorCtrl *ctrl, ModelInstance *actor) {
    /* unused: PatrolBoss_UpdateMovement passes the model instance to every mode step */
    (void)actor;
    switch (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_phase) {
    case 0:
        collision_w42_d_play_channel_anim_b(ctrl);
        entity_w44_e_set_forward_velocity(ctrl, patrol_boss_advance_start_speed);
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_phase++;
        break;
    case 1:
        if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_timer == 46) {
            Actor_PlaySfx(ctrl, 2);
        }

        if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_timer < 47) {
            entity_w31_d_move_forward_xz_velocity(
                    ctrl, patrol_boss_advance_accel, patrol_boss_advance_max_speed);
        }

        if (collision_w31_f_is_channel_anim_finished(ctrl) != 0) {
            ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_phase++;
        }

        break;
    case 2:
        if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->requested_mode != PATROL_BOSS_ADVANCE) {
            PatrolBoss_SetMode(ctrl, ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->requested_mode);
        }

        break;
    }
}

void PatrolBoss_WaitForModeChange(ActorCtrl *ctrl, ModelInstance *actor) {
    s8 requested_mode;

    (void)actor;
    requested_mode = ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->requested_mode;
    if (requested_mode != PATROL_BOSS_WAIT) {
        PatrolBoss_SetMode(ctrl, requested_mode);
    }
}

INCLUDE_ASM(func_0013D088);
