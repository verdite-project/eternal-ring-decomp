#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/input.h"
#include "game/math.h"
#include "game/player.h"

void Player_DebugMove(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 delta[4];
    f32 speed;

    if (pad_debug_buttons_held == 0x8000) {
        delta[0] = 0.0f;
        delta[2] = 100.0f;
        delta[1] = 0.0f;
        delta[3] = 0.0f;
    }

    speed = 50.0f;
    if (pad_debug_buttons_held & 0x10) {
        delta[2] = speed;
    }

    if (pad_debug_buttons_held & 0x40) {
        delta[2] = -speed;
    }

    if (pad_debug_buttons_held & 0x20) {
        actor->rot[1] += DEG_TO_RAD(1.0f);
    }

    if (pad_debug_buttons_held & 0x80) {
        actor->rot[1] -= DEG_TO_RAD(1.0f);
    }

    if (pad_debug_buttons_held & 0x800) {
        delta[0] = speed;
    }

    if (pad_debug_buttons_held & 0x400) {
        delta[0] = -speed;
    }

    if (pad_debug_buttons_held & 0x100) {
        delta[1] = speed;
    }

    if (pad_debug_buttons_held & 0x200) {
        delta[1] = -speed;
    }

    entity_actor_move_local(actor, delta);
    if (pad_debug_buttons_held & 0x4000) {
        Vector_Copy(ctrl->anchor_pos, actor->pos);
    }

    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x8000) {
        Vector_Copy(actor->pos, ctrl->anchor_pos);
    }
}
