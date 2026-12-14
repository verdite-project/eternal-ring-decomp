#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/entity.h"
#include "game/input.h"

void func_00132A08(ActorCtrl *ctrl, ModelInstance *actor) {
    AnimBank *bank;
    s32 clip;
    s32 reverse;
    s32 frame;
    s32 duration;
    s32 slot;

    bank = actor->anim_bank;
    if (bank->clip_count == 0) {
        return;
    }

    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->playing = 0;
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->reverse = 0;
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_held = 0;
        slot = actor->anim_bank->active_slot;
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_x = game_camera.pos[0];
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->frame = 0;
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->clip = slot;
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_z = game_camera.pos[2];
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_rot[0] = game_camera.rot[0];
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_rot[1] = game_camera.rot[1];
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_rot[2] = game_camera.rot[2];

        return;
    }

    clip = ACTOR_WORK(ctrl, ActorWorkDebugAnim)->clip;
    reverse = ACTOR_WORK(ctrl, ActorWorkDebugAnim)->reverse;
    if (debug_adjust_s32(pad_buttons_held & pad_buttons_pressed, 0x40, 0x10, &clip, 1, 0,
                bank->clip_count - 1, 1) != 0) {
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->frame = 0;
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->clip = clip;
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->playing = 0;
    }

    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x8000) {
        if (ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_held == 0) {
            ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_held = 1;
            ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_x = game_camera.pos[0];
            ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_z = game_camera.pos[2];
            ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_rot[0] = game_camera.rot[0];
            ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_rot[1] = game_camera.rot[1];
            ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_rot[2] = game_camera.rot[2];
        } else {
            ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_held = 0;
        }
    }

    if (pad_buttons_held & 0x8000) {
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_x = game_camera.pos[0];
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_z = game_camera.pos[2];
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_rot[0] = game_camera.rot[0];
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_rot[1] = game_camera.rot[1];
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->camera_rot[2] = game_camera.rot[2];
    }

    if (pad_buttons_held & pad_buttons_pressed & 0x2000) {
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->playing = 1;
    }

    if (pad_buttons_held & pad_buttons_pressed & 0xA0) {
        ACTOR_WORK(ctrl, ActorWorkDebugAnim)->playing = 0;
    }

    if (pad_buttons_held & pad_buttons_pressed & 0x1000) {
        reverse = !reverse;
    }

    ACTOR_WORK(ctrl, ActorWorkDebugAnim)->clip = clip;
    ACTOR_WORK(ctrl, ActorWorkDebugAnim)->reverse = reverse;
    frame = ACTOR_WORK(ctrl, ActorWorkDebugAnim)->frame;
    duration = actor->anim_bank->clips[clip]->duration;
    if (ACTOR_WORK(ctrl, ActorWorkDebugAnim)->playing != 0 || (pad_buttons_held & 0x20)) {
        frame++;
    } else if (pad_buttons_held & 0x80) {
        frame--;
        if (frame < 0) {
            frame = reverse ? duration : 0;
        }
    }

    if (frame > duration) {
        frame = reverse ? 0 : duration;
    }

    ACTOR_WORK(ctrl, ActorWorkDebugAnim)->frame = frame;
    entity_motion_op_b540(actor, clip, reverse);
    entity_motion_op_b5f8(actor, clip, frame, reverse);
    entity_act_c_advance_ctrl(ctrl, 0);
    ctrl->actor->anim_flags = 0;
}

ActorStepFn DebugMode_Update(ActorCtrl *ctrl) {
    ctrl->health = 30000;

    return entity_w31_d_get_step_handler(ctrl);
}
