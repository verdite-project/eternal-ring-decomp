/* Beam spell initialization and no-op callbacks. */
#ifndef ER_EFFECT_EFFECT_W35_C_H
#define ER_EFFECT_EFFECT_W35_C_H

#include "common.h"
#include "actor.h"

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void effect_w35_c_beam_init(Spell *spell);
#endif
