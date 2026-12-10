/* Orb C emitter initializer and dispatcher (0x00181A58 - 0x00181AEF). */
#include "common.h"
#include "effect/effect_emit_f.h"
#include "actor.h"
#include "game/effect.h"

void effect_emit_f_orb_c_init(Spell *spell) {
    s32 active;

    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    active = 1;
    spell->timer = active;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->max_timer = 0x78;
    spell->active_flag = active;
}

void effect_emit_f_orb_c_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C110[spell->state](spell);
}
