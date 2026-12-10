/* Spell extra scratch buffer reset helper. */
#include "common.h"
#include "item/item_menu.h"
#include "actor.h"

extern void Memory_ZeroWords(void *dst, s32 word_count);

void menu_spell_clear_extra(Spell *spell) {
    Memory_ZeroWords(SPELL_EXTRA(spell, SpellExtraWords)->extra, 8);
}
