/* Trail emitter effect initializer and state dispatcher (0x0018EDF0 - 0x0018EE6B). */
#include "common.h"
#include "effect/effect_emit_b.h"
#include "actor.h"
#include "game/effect.h"

void effect_emit_b_trail_init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->timer = 0xA;
    spell->active_flag = 0;
}

void effect_emit_b_trail_update(Spell *spell) {
    D_0034C1D0[spell->state](spell);
}
