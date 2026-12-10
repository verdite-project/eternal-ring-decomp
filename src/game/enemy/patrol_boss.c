#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

void PatrolBoss_Die(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        collision_w31_f_set_track_flag(ctrl, 0);
        if (ACTOR_WORK(ctrl, ActorWorkAim)->active_flag == 0) {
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
    /* unused: collision_w29_d_update passes the model instance to every mode step */
    (void)actor;
    switch (ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer) {
    case 0:
        collision_w42_d_play_channel_anim_b(ctrl);
        entity_w44_e_set_forward_velocity(ctrl, D_0035BAD4);
        ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer++;
        break;
    case 1:
        if (ACTOR_WORK(ctrl, ActorWorkAim)->move_timer == 46) {
            Actor_PlaySfx(ctrl, 2);
        }

        if (ACTOR_WORK(ctrl, ActorWorkAim)->move_timer < 47) {
            entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BAD8, D_0035BADC);
        }

        if (collision_w31_f_is_channel_anim_finished(ctrl) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer++;
        }

        break;
    case 2:
        if (ACTOR_WORK(ctrl, ActorWorkAim)->track_target != 0) {
            collision_w31_f_set_sub_mode(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->track_target);
        }

        break;
    }
}
