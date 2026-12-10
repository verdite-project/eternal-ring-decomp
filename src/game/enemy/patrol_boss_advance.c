#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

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
