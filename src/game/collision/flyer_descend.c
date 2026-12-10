#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/input.h"
#include "game/math.h"
#include "game/model.h"
#include "game/script.h"

void Flyer_Descend(ActorCtrl *ctrl, ModelInstance *actor) {
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = 0.0f;
    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = 0.0f;
        ctrl->step_state = 1;
    /* fall through */
    case 1:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] =
                MAX(ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] + D_0035BA94, D_0035BA98);
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x14, 0, 0.2f) != 0 &&
                entity_motion_op_ba30(actor, 9) != 0) {
            entity_motion_op_b540(actor, 0xA, 0);
            actor->pos[1] += 128.599;
            ctrl->step_state = 2;
            ctrl->step_timer = 0;
        }

        break;
    case 2:
        actor->anim_flags &= ~1;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] =
                MAX(ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] + D_0035BA94, D_0035BA98);
        if (ACTOR_WORK(ctrl, ActorWorkAim)->max_height - D_0035BA9C <= actor->pos[1]) {
            entity_motion_op_b540(actor, 0xA, 0);
            ctrl->step_state = 3;
        }

        break;
    case 3:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] =
                MAX(ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] + D_0035BA94, D_0035BA98);
        if (actor->bones[7].frame_timer >= 0x3D) {
            ctrl->step_state = 4;
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] -= D_0035BAA0;
        }

        break;
    case 4:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] =
                MAX(ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] + D_0035BA94, D_0035BA98);
        if (ACTOR_WORK(ctrl, ActorWorkAim)->max_height <= actor->pos[1]) {
            ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = 0.0f;
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = 0.0f;
            ctrl->step_timer = 0;
            ctrl->step_state = 5;
            script_behav_set_handlers_a(ctrl);
        }

        break;
    case 5:
        if (entity_motion_op_b890(ctrl, 0xB, ctrl->step_timer, 4, 0, 0.2f) != 0 &&
                entity_motion_op_ba30(actor, 0xB) != 0) {
            entity_w31_d_queue_step_handler(ctrl, collision_w41_f_flyer_hover_step);
        }

        break;
    case 6:
        if (pad_buttons_held & pad_buttons_pressed & 0x2000) {
            Vector_Copy(actor->pos, ctrl->anchor_pos);
            entity_w31_d_queue_step_handler(ctrl, func_0013A490);
        }

        break;
    case 7:
        if (pad_buttons_held & pad_buttons_pressed & 0x2000) {
            entity_w31_d_queue_step_handler(ctrl, Flyer_DiveDrop);
        }

        break;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed *= D_0035BA90;
    entity_w44_e_set_forward_velocity(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->move_speed);
    Vector_Add(actor->pos, actor->pos, ctrl->velocity);
    if (ctrl->step_state < 5) {
        actor->pos[1] += ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0];
    }
}
