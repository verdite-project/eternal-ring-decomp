/* Ring cast target placement, ground snap, probe, and rear offset helpers. */
#ifndef ER_RING_RING_CAST_F_H
#define ER_RING_RING_CAST_F_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "actor.h"
#include "game/math.h"

extern f32 sin_cos_table[];
extern sceVu0FMATRIX identity_matrix;
extern f32 player_eye_height_offset[];

extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
extern s32 effect_w29_b_get_target_bounds(void *probe_pos, f32 *out_a, f32 *out_b, f32 radius);
extern void ring_cast_e_snap_ground_pos(Spell *spell, f32 *out_pos);
void ring_cast_f_place_target_a(Spell *spell, f32 *out_pos, f32 dist);
void ring_cast_f_snap_to_ground_a(Spell *spell, f32 *out_pos);
void ring_cast_f_calc_rear_offset(Spell *spell, f32 *out_pos);
void ring_cast_f_place_target_b(Spell *spell, f32 *out_pos, f32 dist);
#endif
