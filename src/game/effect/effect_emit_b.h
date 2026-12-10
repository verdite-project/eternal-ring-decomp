/* Spell emitter effect behaviors: ring, trail, orb, and ground-aligned initializers and dispatchers. */
#ifndef ER_EFFECT_EFFECT_EMIT_B_H
#define ER_EFFECT_EFFECT_EMIT_B_H

#include "common.h"
#include "actor.h"

typedef void (*EffectEmitBStateFunc)(Spell *spell);

extern EffectEmitBStateFunc D_0034C1C0[];
extern EffectEmitBStateFunc D_0034C1D0[];
extern EffectEmitBStateFunc D_0034C1D8[];

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
void effect_emit_b_ring_init(Spell *spell);
void effect_emit_b_ring_update(Spell *spell);
void effect_emit_b_trail_init(Spell *spell);
void effect_emit_b_trail_update(Spell *spell);
void effect_emit_b_orb_init(Spell *spell);
void effect_emit_b_orb_update(Spell *spell);
void effect_emit_b_ground_init(Spell *spell);
#endif
