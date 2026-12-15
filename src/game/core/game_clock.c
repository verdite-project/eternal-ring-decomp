/* In-game time-of-day frame counter update helper. */
#include "common.h"
#include "core/game.h"
#include "game/core.h"

void TimeOfDay_Tick(void) {
    if (game_work_state.clock_pause_a != 0) {
        return;
    }

    if ((game_work_state.accessory_flags & ACCESSORY_POWER_OF_TIME) != 0) {
        if (game_work_state.clock_pause_b != 0) {
            return;
        }

        if ((game_frame_counter & 3) != 0) {
            return;
        }
    } else if (game_work_state.clock_pause_b != 0) {
        return;
    }

    game_clock_state.frames++;
}
