/* The wave spell's init: the spell starts in front of its caster, bound to its target. */
#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ring.h"

void WaveSpell_Init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = spell->max_timer = spell->timer = 1;
    spell->sub_timer = 0;
    spell->state = 0;
    SPELL_WORK(spell, SpellWorkWave)->spin_a = SPELL_WORK(spell, SpellWorkWave)->spin_b = 0.0f;
    SPELL_WORK(spell, SpellWorkWave)->max_height = 1.0f;
}
