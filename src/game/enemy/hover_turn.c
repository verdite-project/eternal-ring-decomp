#include "common.h"
#include "actor.h"
#include "entity/entity_ctrl.h"
#include "game/enemy.h"
#include "game/entity.h"

void HoverEntity_TurnToward(ActorCtrl *ctrl, f32 *target_pos, f32 turn_step, f32 max_rate) {
    ModelInstance *actor = ctrl->actor;
    f32 wrapped;
    f32 yaw;
    f32 rate;
    f32 clamped;

    wrapped = entity_calc_xz_yaw(actor->pos, target_pos) + TWO_PI;
    yaw = wrapped - (s32)(wrapped / TWO_PI) * TWO_PI - PI;
    turn_step = entity_actor_yaw_turn_step(actor, target_pos, turn_step);
    ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate += turn_step;
    rate = ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate;
    if (rate < -max_rate) {
        clamped = -max_rate;
    } else if (!(rate > max_rate)) {
        clamped = rate;
    } else {
        clamped = max_rate;
    }

    ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate = clamped;
    if (clamped * turn_step < 0.0f || entity_act_d_abs_angle_diff(yaw, actor->rot[1]) <= max_rate) {
        ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate *= 0.9f;
    }
}
