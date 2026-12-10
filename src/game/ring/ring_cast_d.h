/* Ring cast visual particle, ground snap, and burst helpers. */
#ifndef ER_RING_RING_CAST_D_H
#define ER_RING_RING_CAST_D_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"
#include "game/player.h"

extern f32 sin_cos_table[];
extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355D90;
extern const Vec4 D_00355DA0;
extern const Vec4 D_00355E20;
extern const Vec4 D_00355E30;

extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
#endif
