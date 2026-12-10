/* Ring cast ground snapping, front-offset, spark, and charge orb helpers. */
#ifndef ER_RING_RING_CAST_C_H
#define ER_RING_RING_CAST_C_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

typedef struct {
    u32 pad_0 : 20;
    u32 flag_20 : 1;
} RingCastCParticleFlags;

extern f32 sin_cos_table[];
extern f32 player_eye_height_offset[];
extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355E60;
extern const Vec4 D_00355ED0;

extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
s32 ring_cast_c_snap_target_to_ground(Spell *spell);
void ring_cast_c_calc_front_pos(Spell *spell, f32 *out_pos);
void ring_cast_c_spawn_charge_orb(Spell *spell, f32 scale);
s32 ring_cast_c_snap_target_floor(Spell *spell, f32 dist);
#endif
