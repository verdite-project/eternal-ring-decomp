/* Spell emitter effect behaviors: ring, trail, orb, and ground-aligned initializers and dispatchers. */
#ifndef ER_EFFECT_EFFECT_EMIT_B_H
#define ER_EFFECT_EFFECT_EMIT_B_H

#include "common.h"
#include "actor.h"

typedef void (*EffectEmitBStateFunc)(Spell *spell);

extern EffectEmitBStateFunc D_0034C1C0[];
extern EffectEmitBStateFunc D_0034C1D0[];
extern EffectEmitBStateFunc D_0034C1D8[];

extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
#endif
