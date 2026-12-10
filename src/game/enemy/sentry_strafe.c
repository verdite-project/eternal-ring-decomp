#include "common.h"
#include "actor.h"
#include "entity/entity_w41_b.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

void SentryScout_StrafeFire(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 yaw_diff;
    f32 dir;
    f32 next_x;
    f32 next_z;

    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkCombat)->action_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkCombat)->burst_shots =
                (entity_act_d_rand_percent() >= 0x42) ? 4 : 3;
        ctrl->step_state++;
    }

    ACTOR_WORK(ctrl, ActorWorkCombat)->action_timer++;
    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x78, 1, 0.05f);
    yaw_diff = entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos);
    dir = 1.0f;
    if (yaw_diff >= 0.0f) {
        dir = -1.0f;
    }

    next_x = ACTOR_WORK(ctrl, ActorWorkCombat)->vel_x + (dir * D_0035BC18);
    ACTOR_WORK(ctrl, ActorWorkCombat)->vel_x = next_x;
    ACTOR_WORK(ctrl, ActorWorkCombat)->vel_x =
            (next_x < -D_0035BC20) ? -D_0035BC20 : ((next_x > D_0035BC20) ? D_0035BC20 : next_x);
    next_z = ACTOR_WORK(ctrl, ActorWorkCombat)->vel_z - D_0035BC1C;
    ACTOR_WORK(ctrl, ActorWorkCombat)->vel_z =
            (next_z < -D_0035BC24) ? -D_0035BC24 : ((next_z > D_0035BC24) ? D_0035BC24 : next_z);
    if (map_w48_b_sentry_fire_shot(ctrl, 0x8B, 1, 0x19, 0x28) != 0) {
        ACTOR_WORK(ctrl, ActorWorkCombat)->burst_shots--;
        if (ACTOR_WORK(ctrl, ActorWorkCombat)->burst_shots <= 0) {
            ACTOR_WORK(ctrl, ActorWorkCombat)->burst_shots =
                    (entity_act_d_rand_percent() >= 0x42) ? 4 : 3;
            sentry_scout_set_cooldown(ctrl, 0x78, 0xB4);
        }

        if (ACTOR_WORK(ctrl, ActorWorkCombat)->action_timer > 60) {
            entity_w41_b_set_band_step_handler(ctrl, NULL, NULL,
                    ACTOR_WORK(ctrl, ActorWorkCombat)->on_attack,
                    ACTOR_WORK(ctrl, ActorWorkCombat)->on_defend, NULL);
        }
    }
}
