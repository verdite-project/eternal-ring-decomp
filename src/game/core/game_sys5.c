/* Stage effect slot clearing helper. */
#include "common.h"
#include "core/game_sys.h"
#include "game/core.h"

void stage_clear_effect_slots(void) {
    u8 *slot;
    u8 *end;

    slot = menu_spell_slots;
    end = (u8 *)((s32)slot + 0x14000);
    do {
        Memory_ZeroWords(slot, 0x28);
        slot += 0xA0;
    } while ((s32)slot < (s32)end);
}
