#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"

void func_00144520(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 *target;

    if (Vec_DistanceXZ(ctrl->anchor_pos, ctrl->target_pos) <= actor->engage_range) {
        target = ctrl->target_pos;
    } else if (hover_entity_beacon_alerted(ctrl) == 0) {
        entity_w47_d_clamp_pos_radius(NULL, ctrl, actor->pos);
        target = ctrl->anchor_pos;
    } else {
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
            ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate * -(PI / 4.0f) /
                    (D_0035BC68 * PI / 180.0f),
            2.0f);
    map_w47_j_hover_ease_pitch(ctrl, ctrl->anchor_pos[1] - 200.0f, 30.0f);
    map_w47_j_hover_knockback_step(ctrl, actor);
    if (entity_ctrl_get_target_band(ctrl) == 1) {
        entity_w31_d_queue_step_handler(ctrl, func_00144718);
    }
}

void func_00144718(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        HoverEntity_TurnToward(
                ctrl, ctrl->target_pos, D_0035BC5C * PI / 180.0f, D_0035BC68 * PI / 180.0f);
        actor->rot[1] += ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate;
        while (actor->rot[1] > PI) {
            actor->rot[1] -= TWO_PI;
        }

        while (actor->rot[1] < -PI) {
            actor->rot[1] += TWO_PI;
        }

        if (entity_motion_op_b890(ctrl, 0xB, ctrl->step_timer, 0x1E, 0, 0.08f) != 0) {
            Actor_PlaySfx(ctrl, 6);
            ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed = D_0035BC70;
            ctrl->step_state++;
            ctrl->step_timer = ACTOR_WORK(ctrl, ActorWorkAnchor)->hit_flag = 0;
        } else {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed *= D_0035BC6C;
        }

        entity_act_h_ease_angle_toward(&ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[2], 0.0f, 10.0f);
        break;
    case 1:
        if (ACTOR_WORK(ctrl, ActorWorkAnchor)->hit_flag == 0) {
            if (entity_try_apply(ctrl, 0) != 0) {
                ACTOR_WORK(ctrl, ActorWorkAnchor)->hit_flag = 1;
            }
        }

        if (ctrl->step_timer >= (s32)D_0035BC74) {
            entity_w31_d_queue_step_handler(ctrl, func_00144520);
        }

        break;
    }

    map_w47_j_hover_ease_pitch(ctrl, ctrl->target_pos[1] + 50.0f, 1.0f);
    hover_entity_apply_velocity(ctrl, actor);
}
