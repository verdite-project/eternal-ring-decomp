#ifndef ER_GAME_PLAYER_H
#define ER_GAME_PLAYER_H

#include "common.h"

void player_spell_rotate_dir_a(f32 *vec, f32 angle);
void player_spell_rotate_dir_b(f32 *vec, f32 angle);
void player_flyer_noop_a(void);
void player_flyer_noop_b(void);
void player_w33_d_emit_ring_burst(f32 *pos);
void player_w33_d_noop(void);
s32 player_w33_d_snap_pos_to_floor(f32 *pos);
void func_00193828(void);
void func_00197590(void);
#endif
