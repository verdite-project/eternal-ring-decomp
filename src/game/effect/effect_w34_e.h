/* Ring burst spell emitter and end helper. */
#ifndef ER_EFFECT_EFFECT_W34_E_H
#define ER_EFFECT_EFFECT_W34_E_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;

extern void effect_w29_b_set_spell_faction(Spell *spell, s32 param);
void effect_w34_e_ring_burst_emit(Spell *spell);
void effect_w34_e_spell_end(Spell *spell);
#endif
