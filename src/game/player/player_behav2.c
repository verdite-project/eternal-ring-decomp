/* Player/unit flyer behavior: perch wait state. */
#include "common.h"
#include "player/player_behav.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/player.h"

void player_flyer_perch_wait(ActorCtrl *ctrl, ModelInstance *target) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = target->pos[1];
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x78, 1, 0.05f);
    target->rot[0] = -HALF_PI;
    if (ctrl->step_timer >= 0x3D) {
        entity_w41_b_set_band_step_handler(ctrl, PerchFlyer_TakeOff, PerchFlyer_TakeOff,
                PerchFlyer_TakeOff, PerchFlyer_TakeOff, NULL);
    }
}
