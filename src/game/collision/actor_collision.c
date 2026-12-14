#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/collision.h"

INCLUDE_ASM(func_0011E488);
INCLUDE_ASM(func_0011F818);

void Actor_FallToFloor(ActorCtrl *ctrl) {
    ModelInstance *actor;
    f32 step;

    actor = ctrl->actor;
    ctrl->falling = 1;
    if (actor->pos[1] < ctrl->floor_height) {
        step = (f32)(ctrl->reset_flag * ctrl->reset_flag);
        step *= 0.0625f;
        if (step < 4.0f) {
            step = 4.0f;
        }

        if (32.0f < step) {
            step = 32.0f;
        }

        actor->pos[1] += step;
        step = ctrl->floor_height - actor->pos[1];
        if (step < 0.0002f) {
            actor->pos[1] = ctrl->floor_height;
            ctrl->falling = 0;
            ctrl->reset_flag = 0;
        }
    }

    ctrl->reset_flag++;
}

void Actor_ClimbToFloor(ActorCtrl *ctrl) {
    ModelInstance *actor;
    f32 step;

    actor = ctrl->actor;
    ctrl->climbing = 1;
    if (ctrl->floor_height < actor->pos[1]) {
        step = (f32)(ctrl->climb_frames * ctrl->climb_frames);
        step *= 0.125f;
        step += 1.0f;
        if (8.0f < step) {
            step = 8.0f;
        }

        actor->pos[1] -= step;
        step = actor->pos[1] - ctrl->floor_height;
        if (step < 0.0002f) {
            actor->pos[1] = ctrl->floor_height;
        }
    }

    ctrl->climb_frames++;
}
