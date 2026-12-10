/* Entity bone transforms, aim angles, and spell spawn helpers. */
#ifndef ER_ENTITY_ENTITY_W31_A_H
#define ER_ENTITY_ENTITY_W31_A_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

extern sceVu0FMATRIX identity_matrix;

extern void *effect_w29_b_spawn_spell(s16 effect_id, f32 *pos, f32 *rot, s32 param_a, u32 param_b);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *in_mat);
extern void entity_ctrl_calc_aim_angles(ActorCtrl *ctrl, f32 *out_angles, f32 *from_pos);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
void *entity_w31_a_spawn_aimed_bone_spell(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx, f32 *local_offset);
void entity_w31_a_spawn_bone_spell_simple(
        s8 effect_id, ModelInstance *actor, s32 bone_idx, f32 *local_offset);
void entity_w31_a_bone_offset_to_world_neg(
        f32 *out_vec, ModelInstance *actor, s32 bone_idx, f32 *in_vec);
void entity_w31_a_get_bone_pos_and_angles(
        f32 *out_pos, f32 *out_angles, ModelInstance *actor, s32 bone_idx);
f32 entity_w31_a_calc_target_yaw_diff(ActorCtrl *ctrl, f32 *from_pos);
#endif
