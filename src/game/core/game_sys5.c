/* Stage effect slot clearing helper. */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"

void stage_clear_effect_slots(void) {
    Spell *slot;
    Spell *end;

    slot = menu_spell_slots;
    end = slot + 0x200;
    do {
        Memory_ZeroWords(slot, 0x28);
        slot++;
    } while ((s32)slot < (s32)end);
}
