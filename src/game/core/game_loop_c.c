/* Effect slot pool clearing helper. */
#include "common.h"
#include "core/game_loop_c.h"
#include "game/core.h"

void game_loop_c_clear_effect_slots(void) {
    u8 *slot;
    u8 *end;

    slot = (u8 *)memory_work_buf_primary;
    end = (u8 *)((s32)slot + 0x12000);
    do {
        Memory_ZeroWords(slot, 0x24);
        slot += 0x90;
    } while ((s32)slot < (s32)end);
}
