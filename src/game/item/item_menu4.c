/* Spell extra scratch buffer reset helper. */
#include "common.h"
#include "game/core.h"
#include "item/item_menu.h"
#include "actor.h"
#include "game/item.h"

void menu_spell_clear_extra(Spell *spell) {
    Memory_ZeroWords(SPELL_EXTRA(spell, SpellExtraWords)->extra, 8);
}
