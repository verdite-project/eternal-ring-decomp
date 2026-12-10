/* Hover entity forward velocity damping and integration (0x00144D18 - 0x00144D77). */
#include "common.h"
#include "collision/collision_ai.h"
#include "actor.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/entity.h"

f32 hover_entity_apply_velocity(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 speed;

    speed = ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed * D_0035BC50;
    ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed = speed;
    entity_w44_e_set_forward_velocity(ctrl, speed);
    Vector_Add(actor->pos, actor->pos, ctrl->velocity);

    return ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed;
}
