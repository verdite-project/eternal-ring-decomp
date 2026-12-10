#ifndef ER_GAME_COLLISION_H
#define ER_GAME_COLLISION_H

#include "common.h"
#include "actor.h"

void collision_act_c_clamp_bone_euler(
        f32 *out_euler, f32 *dir, f32 max_pitch, f32 max_yaw, f32 unused_roll);
void collision_act_c_part_idle(void);
void bone_fx_release(BoneFxHandle **handle_ptr);
void sentinel_beacon_idle(void);
void guardian_entity_enter_a(void *ctrl);
void guardian_entity_enter_b(void *ctrl);
void colossus_on_die_fx(void);
void colossus_set_core_visible(ModelInstance *actor, s32 hidden);
void colossus_aim_core_bone(ModelInstance *actor, f32 yaw);
void collision_w37_a_ease_wing_rot(ModelInstance *actor, s32 bone_idx, f32 rate);
void func_00140A20(void *ctrl);
void func_0013DF90(void *ctrl, void *actor);
void func_00121720(void);
s32 func_001220A0(void);
s32 func_00121438(f32 *pos, f32 *out_y);
#endif
