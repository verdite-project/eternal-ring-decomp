/* Spell projectile kind initialization (0x0018A488). */
#ifndef ER_EFFECT_EFFECT_W40_J_H
#define ER_EFFECT_EFFECT_W40_J_H

#include "common.h"
#include "actor.h"

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void effect_w40_j_spell_init(Spell *spell);
#endif
