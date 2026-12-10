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
#endif
