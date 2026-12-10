#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

void Beholder_DriftTowardTarget(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 local_target[4];
    f32 accel[4];
    f32 speed;
    f32 step;
    f32 value;
    f32 *out;
    s32 i;

    Actor_WorldToLocalPos(local_target, actor, ctrl->target_pos);
    out = accel;
    for (i = 0; i < 3; i++) {
        speed = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2];
        if (!(local_target[i] >= 0.0f)) {
            speed = -speed;
        }

        out[i] = speed;
    }

    step = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0];
    value = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2];
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = (accel[0] < 0.0f) ? value - step : value + step;
    value = ACTOR_WORK(ctrl, ActorWorkAim)->move_speed;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = (accel[2] < 0.0f) ? value - step : value + step;
    entity_w31_d_move_local_velocity(ctrl, out, ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset);
}
