#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/input.h"

void ActorDebug_RunMenu(ActorCtrl *ctrl) {
    s32 cursor;
    u32 i;

    if (ctrl->step_state == 0) {
        ctrl->step_state++;
    }

    cursor = ACTOR_WORK(ctrl, ActorWorkDebugMenu)->cursor;
    debug_adjust_s32(
            pad_debug_buttons_held & pad_debug_buttons_pressed, 0x40, 0x10, &cursor, 1, 0, 4, 1);
    ACTOR_WORK(ctrl, ActorWorkDebugMenu)->cursor = cursor;
    /* retail keeps the empty loop over the five menu lines (their printing is compiled out) */
    for (i = 0; i < 5; i++) {
    }

    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x2000) {
        entity_w31_d_queue_step_handler(ctrl, actor_debug_menu[cursor].step);
    }
}
