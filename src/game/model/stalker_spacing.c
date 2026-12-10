#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"

void Stalker_KeepDistance(ActorCtrl *ctrl, f32 target_dist) {
    f32 dist;

    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    dist = entity_ctrl_dist_xz_to_target(ctrl);
    if ((dist - target_dist) * ACTOR_WORK(ctrl, ActorWorkStalker)->move_speed < 0.0f) {
        ACTOR_WORK(ctrl, ActorWorkStalker)->move_speed *= stalker_speed_damping;
    }

    if (dist < target_dist) {
        ACTOR_WORK(ctrl, ActorWorkStalker)->move_speed =
                MAX(ACTOR_WORK(ctrl, ActorWorkStalker)->move_speed - 0.02f, -3.0f);
    } else {
        ACTOR_WORK(ctrl, ActorWorkStalker)->move_speed =
                MIN(ACTOR_WORK(ctrl, ActorWorkStalker)->move_speed + 0.03f, 4.0f);
    }

    entity_actor_move_forward(ctrl->actor, ACTOR_WORK(ctrl, ActorWorkStalker)->move_speed);
}
