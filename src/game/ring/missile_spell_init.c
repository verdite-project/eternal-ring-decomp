/* The missile spell's init: the spell starts in front of its caster, bound to its target. */
#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ring.h"

void MissileSpell_Init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->phase_timer = 0;
    spell->timer = 0xA;
    spell->active_flag = 1;
}
