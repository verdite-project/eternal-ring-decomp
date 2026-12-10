#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/math.h"
#include "game/model.h"
#include "game/script.h"

void Flyer_DiveDrop(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 speed;

    ACTOR_WORK(ctrl, ActorWorkAim)->max_height = 0.0f;
    switch (ctrl->step_state) {
    case 0:
        if (entity_motion_op_b890(ctrl, 0xE, ctrl->step_timer, 0xA, 0, 0.2f) != 0 &&
                actor->bones[0].frame_timer >= 0x54) {
            entity_motion_op_b540(actor, 0xF, 0);
            ctrl->step_state = 1;
            ctrl->step_timer = 0;
            actor->pos[1] += -124.319f;
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = -D_0035BAA4;
            script_behav_set_handlers_b(ctrl);
        }

        break;
    case 1:
        actor->anim_flags &= ~1;
        if (ctrl->step_timer > (s32)D_0035BAAC) {
            actor->anim_flags |= 1;
            ctrl->step_state++;
        }

        break;
    case 2:
        if (entity_motion_op_ba30(actor, 0xF) != 0) {
            entity_w31_d_queue_step_handler(ctrl, func_0013A490);
        }

        break;
    }

    if (ctrl->step_state > 0) {
        speed = ACTOR_WORK(ctrl, ActorWorkAim)->move_speed + D_0035BA70;
        ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = speed;
        if (speed > D_0035BA68) {
            ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = D_0035BA68;
        }

        entity_w44_e_set_forward_velocity(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->move_speed);
        Vector_Add(actor->pos, actor->pos, ctrl->velocity);
        actor->pos[1] += ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] += D_0035BAA8;
    }
}
