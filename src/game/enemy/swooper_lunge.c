#include "common.h"
#include "actor.h"
#include "entity/entity_w31_d.h"
#include "entity/entity_w41_b.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

void Swooper_Lunge(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 lunged = 0;

    switch (ctrl->step_state) {
    case 0:
        if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0 &&
                entity_w46_h_clamp_and_check_pos(NULL, ctrl, ctrl->target_pos) != 0) {
            entity_w31_d_call_step_handler(ctrl, map_zone_b_action_attack_b);

            return;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
        ctrl->step_state = 1;
    /* fallthrough */
    case 1:
        entity_ctrl_add_forward_xz_vel(ctrl, D_0035BD00, D_0035BD00);
        lunged = 1;
        ctrl->step_state = 2;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = D_0035BD08;
        ctrl->step_timer = 0;
    /* fallthrough */
    case 2:
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 4, 1, 0.4f) != 0) {
            if (actor->bones[0].frame_timer == 3) {
                ctrl->step_state = 3;
                ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = D_0035BD0C;
            }
        }

        break;
    case 3:
        if (actor->bones[0].frame_timer == 10) {
            entity_ctrl_add_forward_xz_vel(ctrl, D_0035BD04, D_0035BD04);
            lunged = 1;
            ctrl->step_state = 4;
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = D_0035BD08;
        }

    /* fallthrough */
    case 4:
        if (actor->bones[0].frame_timer == 20) {
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = D_0035BD0C;
            if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state = 5;
            }
        }

        if (actor->bones[0].frame_timer == 26) {
            ctrl->step_state = 1;
        }

        break;
    case 5:
        if (entity_motion_op_b890(ctrl, 10, ctrl->step_timer, 4, 0, 0.4f) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_zone_b_action_attack_b);
        }

        break;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer++;
    entity_w31_d_scale_velocity_and_move(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0]);
    if (lunged) {
        if (ctrl->prev_step_fn != map_zone_b_action_swoop_b ||
                (s32)D_0035BCFC < ACTOR_WORK(ctrl, ActorWorkAim)->action_timer) {
            entity_w41_b_set_band_step_handler(ctrl, map_zone_b_action_swoop_b,
                    map_zone_b_action_swoop_b, NULL, map_zone_b_action_attack_b, NULL);
        }
    } else {
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
    }
}
