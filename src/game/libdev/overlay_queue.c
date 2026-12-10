#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/libdev.h"
#include "sdk/string.h"

/* Puts kind + 1 at the front of GameWork.overlay_queue (four entries, most recent first, no
 * repeats); stage_shift_overlay_queue takes entries off. Retail called memset without its
 * builtin (a call, not inline stores): CALL_UNPROTOTYPED. */

void Stage_PushOverlayQueue(s32 kind) {
    s8 old[8];
    s32 count;
    s32 i;

    CALL_UNPROTOTYPED(void *, memset, (void *, s32, u32))(old, 0, sizeof(old));
    if (game_work_state.overlay_queue[0] == 0) {
        game_work_state.overlay_queue[0] = kind + 1;

        return;
    }

    count = 0;
    for (i = 0; i < 4; i++) {
        if (game_work_state.overlay_queue[i] != kind + 1) {
            count++;
        }
    }

    if (count == 4) {
        for (i = 2; i >= 0; i--) {
            game_work_state.overlay_queue[i + 1] = game_work_state.overlay_queue[i];
        }

        game_work_state.overlay_queue[0] = kind + 1;
    } else {
        for (i = 0; i < 4; i++) {
            old[i] = game_work_state.overlay_queue[i];
        }

        game_work_state.overlay_queue[0] = kind + 1;
        count = 1;
        for (i = 0; i < 4; i++) {
            if (old[i] != kind + 1) {
                game_work_state.overlay_queue[count] = old[i];
                count++;
            }
        }
    }
}
