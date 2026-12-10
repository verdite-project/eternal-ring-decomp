/* Player spell floor ring particle emitter. */
#ifndef ER_PLAYER_PLAYER_W37_H_H
#define ER_PLAYER_PLAYER_W37_H_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;

extern void effect_w46_e_scale_vectors_by_life(Spell *spell, f32 *scale, f32 *color, f32 floor_y);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
void player_w37_h_emit_floor_ring(Spell *spell);
#endif
