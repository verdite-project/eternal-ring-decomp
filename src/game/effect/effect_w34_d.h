/* Spell B lifecycle initialization and state dispatch helpers. */
#ifndef ER_EFFECT_EFFECT_W34_D_H
#define ER_EFFECT_EFFECT_W34_D_H

#include "common.h"
#include "actor.h"

typedef void (*EffectW34DSpellFunc)(Spell *spell);

extern EffectW34DSpellFunc D_0034C0F0[];

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
extern void effect_w33_c_find_spell_target(Spell *spell);
void effect_w34_d_spell_b_init(Spell *spell);
void effect_w34_d_spell_b_update(Spell *spell);
#endif
