#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/entity.h"
#include "game/input.h"
#include "game/math.h"
#include "game/player.h"

void ActorDebug_PlaceAtCamera(ActorCtrl *ctrl, ModelInstance *actor) {
    sceVu0FMATRIX rot;
    f32 offset[4];
    f32 step;
    f32 angle;

    if (pad_debug_buttons_held & 0x4000) {
        ctrl->step_state = 0;
    }

    if (ctrl->step_state == 0) {
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkDebugPlace)->offset[2] = 500.0f;
        ACTOR_WORK(ctrl, ActorWorkDebugPlace)->offset[0] = 0.0f;
        ACTOR_WORK(ctrl, ActorWorkDebugPlace)->offset[1] = 0.0f;
        ACTOR_WORK(ctrl, ActorWorkDebugPlace)->yaw_offset = 0.0f;
    }

    step = 10.0f;
    if (pad_debug_buttons_held & 0x8000) {
        step = 1.0f;
    }

    debug_adjust_f32(pad_debug_buttons_held, 0x800, 0x400,
            &ACTOR_WORK(ctrl, ActorWorkDebugPlace)->offset[0], step, 0, -FLT_MAX, FLT_MAX);
    debug_adjust_f32(pad_debug_buttons_held, 0x100, 0x200,
            &ACTOR_WORK(ctrl, ActorWorkDebugPlace)->offset[1], step, 0, -FLT_MAX, FLT_MAX);
    debug_adjust_f32(pad_debug_buttons_held, 0x10, 0x40,
            &ACTOR_WORK(ctrl, ActorWorkDebugPlace)->offset[2], step, 0, -FLT_MAX, FLT_MAX);
    angle = game_camera.rot[1] + TWO_PI;
    offset[0] = ACTOR_WORK(ctrl, ActorWorkDebugPlace)->offset[0];
    offset[1] = ACTOR_WORK(ctrl, ActorWorkDebugPlace)->offset[1];
    offset[2] = ACTOR_WORK(ctrl, ActorWorkDebugPlace)->offset[2];
    offset[3] = 0.0f;
    sceVu0RotMatrixY(rot, identity_matrix, angle - (f32)(s32)(angle / TWO_PI) * TWO_PI - PI);
    Vector_ApplyMatrix(actor->pos, rot, offset);
    actor->pos[0] += game_camera.pos[0];
    actor->pos[1] += player_eye_height_offset[0];
    actor->pos[2] += game_camera.pos[2];
    actor->rot[1] = game_camera.rot[1] + ACTOR_WORK(ctrl, ActorWorkDebugPlace)->yaw_offset;
    if (pad_debug_buttons_held & 0x1000) {
        entity_w31_d_turn_toward_target(ctrl, 1.0f);
    }

    while (actor->rot[1] > PI) {
        actor->rot[1] -= TWO_PI;
    }

    while (actor->rot[1] < -PI) {
        actor->rot[1] += TWO_PI;
    }

    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x2000) {
        entity_w31_d_queue_step_handler(ctrl, ActorDebug_RunMenu);
    }
}
