/*
 * func_00144718 (0x144718): near 2 of 133.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "entity/entity_w31_d.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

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
            func_0012F9C0(ctrl, 6);
            ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed = D_0035BC70;
            ctrl->step_state++;
            ctrl->step_timer = 0;
            ACTOR_WORK(ctrl, ActorWorkAnchor)->hit_flag = 0;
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
