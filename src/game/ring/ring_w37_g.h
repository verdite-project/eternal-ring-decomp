/* Ring spell floor ripple particle emitter. */
#ifndef ER_RING_RING_W37_G_H
#define ER_RING_RING_W37_G_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;

extern void effect_w46_e_scale_vectors_by_life(Spell *spell, f32 *scale, f32 *color, f32 floor_y);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
void ring_w37_g_spawn_floor_ripple(Spell *spell);
#endif
