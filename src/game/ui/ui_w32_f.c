/* Spell A initializer and state dispatcher (0x001B5298 - 0x001B5334). */
#include "common.h"
#include "ui/ui_w32_f.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ui.h"

void ui_w32_f_spell_a_init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 0xA;
    spell->max_timer = 0xA;
    spell->sub_timer = 0;
    spell->state = 0;
    SPELL_WORK(spell, SpellWorkSlot)->unk_24 = 0;
    spell->active_flag = 1;
}

void ui_w32_f_spell_a_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C848[spell->state](spell);
}
