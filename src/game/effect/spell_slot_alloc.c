#include "common.h"
#include "actor.h"
#include "game/effect.h"

Spell *Spell_AllocSlot(s32 *out_slot_id) {
    Spell *spell;
    s32 i;

    spell = menu_spell_slots;
    for (i = 0; i < 0x200; i++, spell++) {
        if (spell->active == 0) {
            break;
        }
    }

    if (i >= 0x200) {
        return NULL;
    }

    *out_slot_id = i + 1;

    return spell;
}
