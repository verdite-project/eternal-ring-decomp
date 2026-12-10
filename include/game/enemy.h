#ifndef ER_GAME_ENEMY_H
#define ER_GAME_ENEMY_H

#include "common.h"
#include "actor.h"

void enemy_act_b_noop(void);
void enemy_debug_menu_noop(void);
void shockwave_update_all(void);
void shockwave_init_none(void);
void shockwave_clear_all(void);
void particle_update_all(void);
void particle_update_noop(void);
void enemy_debug_menu_init(void);
void enemy_w30_a_nop_a(void);
void enemy_w30_a_nop_b(void);
void enemy_w34_i_noop_a(void);
void enemy_w34_i_noop_b(void);
void enemy_w34_i_noop_c(void);
void enemy_w34_i_noop_d(void);
void enemy_w39_a_noop_a(void);
void enemy_w39_a_noop_b(void);
void enemy_w39_a_noop_c(void);
void enemy_w39_a_noop_d(void);
void enemy_w44_i_noop(void);
void func_00140250(ModelInstance *actor, f32 *pos);
void func_001411E8(void);
void func_001414A0(void);
u8 *func_001589C0(u8 *pool_ptr);
void *func_00158480(s32 kind, f32 *pos, f32 *rot, s32 param, f32 scale_a, f32 scale_b);
void *func_00158AD8(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
void func_00144718(void *ctrl, void *actor);
void func_00147100(void *ctrl, void *actor);
#endif
