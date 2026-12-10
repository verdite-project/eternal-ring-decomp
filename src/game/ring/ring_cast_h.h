/* Ring cast target ground snapping, glow, ring, and orb effect helpers. */
#ifndef ER_RING_RING_CAST_H_H
#define ER_RING_RING_CAST_H_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

extern f32 player_eye_height_offset[];
extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355E20;
extern const Vec4 D_00355E30;
extern const Vec4 D_00355E60;
extern const Vec4 D_00355E70;
extern const Vec4 D_00355EB0;

extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
s32 ring_cast_h_init_target_pos_a(Spell *spell);
void ring_cast_h_spawn_glow_a(Spell *spell, f32 color_scale);
s32 ring_cast_h_init_target_pos_b(Spell *spell);
void ring_cast_h_spawn_rings_a(Spell *spell);
void ring_cast_h_spawn_orb_a(Spell *spell, f32 *color);
#endif
