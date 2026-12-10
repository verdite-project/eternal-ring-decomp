/* Orb emitter effect initializer and state dispatcher (0x0018F170 - 0x0018F1FB). */
#include "common.h"
#include "effect/effect_emit_b.h"
#include "actor.h"
#include "game/effect.h"

void effect_emit_b_orb_init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->timer = 0xA;
    SPELL_WORK(spell, SpellWorkEmit)->radius_scale = 1.0f;
    spell->active_flag = 0;
}

void effect_emit_b_orb_update(Spell *spell) {
    D_0034C1D8[spell->state](spell);
}
