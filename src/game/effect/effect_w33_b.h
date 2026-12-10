/* Spell 5, 6, and 7 initialization helpers. */
#ifndef ER_EFFECT_EFFECT_W33_B_H
#define ER_EFFECT_EFFECT_W33_B_H

#include "common.h"
#include "actor.h"

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
extern void effect_w29_b_set_spell_faction(Spell *spell, s32 faction);
void effect_w33_b_spell_5_init(Spell *spell);
void effect_w33_b_spell_6_init(Spell *spell);
void effect_w33_b_spell_7_init(Spell *spell);
#endif
