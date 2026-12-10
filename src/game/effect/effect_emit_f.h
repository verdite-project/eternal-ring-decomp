/* Orb emitter state machines and particle spawners. */
#ifndef ER_EFFECT_EFFECT_EMIT_F_H
#define ER_EFFECT_EFFECT_EMIT_F_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

typedef void (*EffectEmitFStateFunc)(Spell *spell);

extern EffectEmitFStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern EffectEmitFStateFunc D_0034C100[];
extern EffectEmitFStateFunc D_0034C110[];
extern EffectEmitFStateFunc D_0034C120[];
extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355C30;

extern void item_w44_c_copy_block64(void *src, void *dst);
extern s32 func_0017C738(Spell *spell, s32 param, f32 scale);
extern void effect_w33_c_find_spell_target(void);
#endif
