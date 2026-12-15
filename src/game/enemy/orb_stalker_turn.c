#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/player.h"

void OrbStalker_TurnToTarget(ActorCtrl *ctrl) {
    f32 yaw_diff;
    f64 abs_diff;
    s32 anim;

    if (entity_w41_b_set_band_step_handler(ctrl, OrbStalker_StepTowardGoal,
                OrbStalker_StepTowardGoal, NULL, NULL, NULL) != NULL) {
        return;
    }

    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = -1;
        ctrl->step_state++;
    }

    yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
    abs_diff = (f64)yaw_diff;
    if (abs_diff < 0.0) {
        abs_diff = -abs_diff;
    }

    if (abs_diff > 1.7453292608261108) {
        anim = (yaw_diff > 0.0f) ? 13 : 14;
    } else {
        anim = 12;
    }

    if (anim != ACTOR_WORK(ctrl, ActorWorkAim)->action_timer) {
        ctrl->step_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = anim;
        ctrl->wait_timer = entity_rand_range(30, 180);
    }

    if (entity_motion_op_b890(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->action_timer, ctrl->step_timer,
                0xF, 0, 0.3f) != 0) {
        ctrl->wait_timer--;
        if (ctrl->wait_timer < 0) {
            entity_w41_b_set_band_step_handler(ctrl, OrbStalker_StepTowardGoal,
                    OrbStalker_StepTowardGoal, OrbStalker_StepTowardGoal,
                    map_w48_b_stalker_spit_attack, player_stalker_idle);
        }
    }
}
