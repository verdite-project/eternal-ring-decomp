/* Ring cast A random bolt, height probe, target timeout, and center snap helpers. */
#ifndef ER_RING_RING_CAST_A_H
#define ER_RING_RING_CAST_A_H

#include "common.h"
#include "core/game.h"
#include "game/math.h"
#include "actor.h"

extern f32 sin_cos_table[];
extern s16 D_001FF8B8[];

extern s32 effect_w29_b_get_target_bounds(void *probe_pos, f32 *out_a, f32 *out_b, f32 radius);
extern void func_001A8C70(Spell *spell, f32 *src_pos, f32 *dst_pos, f32 radius);
void ring_cast_a_spawn_random_bolt(Spell *spell, f32 radius);
s32 ring_cast_a_probe_max_height(Spell *spell, f32 *out_max);
s32 ring_cast_a_check_target_timeout(Spell *spell);
s32 ring_cast_a_snap_to_target_center(Spell *spell);
#endif
