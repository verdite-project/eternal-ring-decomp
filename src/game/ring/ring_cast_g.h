/* Ring cast spell initialization and state dispatchers. */
#ifndef ER_RING_RING_CAST_G_H
#define ER_RING_RING_CAST_G_H

#include "common.h"
#include "actor.h"

typedef void (*RingCastGStateFunc)(Spell *spell);

extern RingCastGStateFunc D_0034C760[];
extern RingCastGStateFunc D_0034C778[];

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void ring_cast_g_spell_a_init(Spell *spell);
void ring_cast_g_spell_a_update(Spell *spell);
void ring_cast_g_spell_b_init(Spell *spell);
void ring_cast_g_spell_b_update(Spell *spell);
void ring_cast_g_spell_c_init(Spell *spell);
#endif
