/* Entity bone transforms, aim angles, and spell spawn helpers. */
#ifndef ER_ENTITY_ENTITY_W31_A_H
#define ER_ENTITY_ENTITY_W31_A_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    ModelInstance *actor; /* 0x000 */
    u8 pad_04[0x7C]; /* 0x004 */
    sceVu0FVECTOR anchor_pos; /* 0x080 */
    u8 pad_90[0xA0]; /* 0x090 */
    f32 *target_pos; /* 0x130 */
    f32 *target_rot; /* 0x134 */
} EntityW31ACtrl;

extern sceVu0FMATRIX identity_matrix;

extern void Matrix_Multiply(void *dst, void *lhs, void *rhs);
extern void ModelXform_BuildInstanceMatrix(ModelInstance *actor);
extern void ModelXform_BuildXyzViewMatrix(
        ModelInstance *actor, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern void Vector_ApplyMatrix(f32 *dst, void *matrix, f32 *src);
extern void Vector_Copy(f32 *dst, f32 *src);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void *effect_w29_b_spawn_spell(s16 effect_id, f32 *pos, f32 *rot, s32 param_a, u32 param_b);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *in_mat);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern void entity_ctrl_calc_aim_angles(EntityW31ACtrl *ctrl, f32 *out_angles, f32 *from_pos);
extern void tex_ops_c_calc_part_angles(ModelInstance *actor, s32 part_id, f32 *out_angles);
extern void *func_0012C360(EntityW31ACtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
void *entity_w31_a_spawn_aimed_bone_spell(
        EntityW31ACtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx, f32 *local_offset);
void entity_w31_a_spawn_bone_spell_simple(
        s8 effect_id, ModelInstance *actor, s32 bone_idx, f32 *local_offset);
void entity_w31_a_build_actor_view_matrix(ModelInstance *actor);
void entity_w31_a_update_actor_matrices(ModelInstance *actor);
void entity_w31_a_build_bone_matrix(Bone *bone, sceVu0FMATRIX parent_mat);
void entity_w31_a_update_bone_tree(Bone *bone, sceVu0FMATRIX parent_mat);
void entity_w31_a_bone_offset_to_local(
        f32 *out_vec, ModelInstance *actor, s32 bone_idx, f32 *in_vec);
void entity_w31_a_bone_offset_to_world_neg(
        f32 *out_vec, ModelInstance *actor, s32 bone_idx, f32 *in_vec);
void entity_w31_a_actor_forward_offset(f32 *out_vec, ModelInstance *actor, f32 offset_z);
void entity_w31_a_copy_bone_matrix(sceVu0FMATRIX out_mat, ModelInstance *actor, s32 bone_idx);
void entity_w31_a_copy_bone_pos(f32 *out_pos, ModelInstance *actor, s32 bone_idx);
void entity_w31_a_get_bone_pos_and_angles(
        f32 *out_pos, f32 *out_angles, ModelInstance *actor, s32 bone_idx);
void entity_w31_a_world_to_bone_local(
        f32 *out_vec, ModelInstance *actor, s32 bone_idx, f32 *world_pos);
f32 entity_w31_a_calc_bone_aim_yaw_wrapped(ModelInstance *actor, s32 bone_idx, f32 *target_pos);
f32 entity_w31_a_calc_target_yaw_diff(EntityW31ACtrl *ctrl, f32 *from_pos);
#endif
