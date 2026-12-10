#ifndef ER_GAME_MAP_H
#define ER_GAME_MAP_H

#include "common.h"
#include "actor.h"

void map_w30_b_nop(void);
void map_w30_c_nop_init(void);
void map_w30_c_nop_hit(void);
void map_w30_c_nop_die(void);
void map_w30_f_idle_nop(void);
void map_w31_b_set_wing_bones_visible(ModelInstance *actor, s32 visible);
void map_w31_b_nop_init(void);
void map_w31_b_nop_a(void);
void map_w31_b_nop_b(void);
void map_w31_c_noop(void);
void map_w31_i_update_wings(ModelInstance *actor);
void map_w31_j_stalker_nop(void);
void map_w44_a_wing_nop(void);
void map_zone_c_guardian_aim_head(ModelInstance *actor, f32 pitch_rad);
void func_001459A8(void);
void func_00149330(f32 *angle_out, f32 *rate_in, f32 limit);
void func_00145D08(void *ctrl, void *actor);
void func_00191640(void);
void func_001925D8(void);
void func_0014C110(void);
#endif
