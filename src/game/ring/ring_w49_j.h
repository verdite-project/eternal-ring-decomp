/* Ring spell bound-target initialization and triple ring emitter. */
#ifndef ER_RING_RING_W49_J_H
#define ER_RING_RING_W49_J_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

extern const Vec4 D_00356020;
extern const Vec4 D_00356030;

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void ring_w49_j_init_bound_spell(Spell *spell);
void ring_w49_j_emit_triple_ring(Spell *spell);
#endif
