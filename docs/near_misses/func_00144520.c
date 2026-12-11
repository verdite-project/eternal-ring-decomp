/*
 * func_00144520 (0x144520): near 14 of 125.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "entity/entity_ctrl.h"
#include "entity/entity_w31_d.h"
#include "entity/entity_w47_d.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"

void func_00144520(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 *target;
    f32 yaw;

    if (Vec_DistanceXZ(ctrl->anchor_pos, ctrl->target_pos) <= actor->engage_range) {
        target = ctrl->target_pos;
    } else {
        if (hover_entity_beacon_alerted(ctrl) == 0) {
            entity_w47_d_clamp_pos_radius(NULL, ctrl, actor->pos);
        }
        target = ctrl->anchor_pos;
    }
    if (target != NULL) {
        HoverEntity_TurnToward(ctrl, target, D_0035BC5C * PI / 180.0f, D_0035BC68 * PI / 180.0f);
    }
    actor->rot[1] += ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate;
    while (actor->rot[1] > PI) {
        actor->rot[1] -= TWO_PI;
    }
    while (actor->rot[1] < -PI) {
        actor->rot[1] += TWO_PI;
    }
    entity_act_h_ease_angle_toward(&ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[2],
            ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate * -(PI / 4.0f) / (D_0035BC68 * PI / 180.0f), 2.0f);
    map_w47_j_hover_ease_pitch(ctrl, ctrl->anchor_pos[1] - 200.0f, 30.0f);
    map_w47_j_hover_knockback_step(ctrl, actor);
    if (entity_ctrl_get_target_band(ctrl) == 1) {
        entity_w31_d_queue_step_handler(ctrl, func_00144718);
    }
}
