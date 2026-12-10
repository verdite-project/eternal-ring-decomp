/* Model creature footstep SFX trigger and sub-handler setter (0x00139C28 - 0x00139CA8). */
#include "common.h"
#include "model/model_w32_a.h"
#include "actor.h"
#include "game/model.h"

extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);

void model_w32_a_play_step_sfx_on_frames(ActorCtrl *ctrl, s32 frame_a, s32 frame_b) {
    u16 state = ctrl->actor->bones[3].frame_timer;

    if (state == frame_a) {
        func_0012F9C0(ctrl, 4);
    }

    if (state == frame_b) {
        func_0012F9C0(ctrl, 5);
    }
}

void model_w32_a_set_sub_handler(ActorCtrl *ctrl, void *sub_handler) {
    ACTOR_WORK(ctrl, ActorWorkWalk)->sub_handler = sub_handler;
    ACTOR_WORK(ctrl, ActorWorkWalk)->sub_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkWalk)->sub_state = 0;
}
