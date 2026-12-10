#ifndef ER_GAME_ENTITY_H
#define ER_GAME_ENTITY_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

void entity_act_a_set_boss_flag(void);
void entity_act_a_scroll_tex_and_shift_vram(void);
void entity_act_a_shift_vram_large(void);
void entity_act_a_noop_a(void);
void entity_act_a_noop_b(void);
void entity_act_b_nop_a(void);
void entity_act_b_nop_b(void);
void entity_act_b_clear_owner_particles(s32 owner_id);
void entity_act_b_clear_particle_pool_b(void);
void entity_act_b_set_light_colors(f32 *color0, f32 *color1, f32 *color2);
s32 entity_act_c_get_anim_duration(ModelInstance *actor, s32 anim_id);
s32 entity_act_d_rand_percent(void);
f32 entity_act_d_sin_quarter_turn(s32 step, s32 total);
f32 entity_act_d_sin_half_turn(s32 step, s32 total);
f32 entity_act_d_abs_angle_diff(f32 angle_a, f32 angle_b);
f32 entity_act_d_abs_turn_step(f32 *value, f32 target, f32 rate);
f32 entity_act_d_wrap_angle_add(f32 angle, f32 delta);
f32 entity_act_h_rand_signed_range_f32(f32 min_val, f32 max_val);
u32 entity_act_h_project_fixed4_check_z(s32 *screen_out, f32 *world_pos);
f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
f32 entity_act_h_step_angle_toward(f32 *angle_ptr, f32 target_angle, f32 step);
void entity_act_h_ease_f32_clamped(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
s32 entity_act_h_add_clamped_s32(s32 *value_ptr, s32 delta, s32 limit);
s32 entity_act_h_add_clamped_f32(f32 *value_ptr, f32 delta, f32 limit);
void entity_clamp_arena_pos(ModelInstance *actor);
void entity_sentinel_nop(void);
void entity_spawn_effect_type_7e(f32 *pos, s32 param_a);
void entity_actor_calc_forward_delta(f32 *out_delta, ModelInstance *actor, f32 speed);
void entity_actor_calc_strafe_delta(
        f32 *out_delta, ModelInstance *actor, f32 strafe_speed, f32 forward_speed);
void entity_bone_offset_xz_to_world(
        f32 *out_pos, ModelInstance *actor, s32 bone_idx, f32 offset_x, f32 offset_z);
void entity_bone_offset_yz_to_world(
        f32 *out_pos, ModelInstance *actor, s32 bone_idx, f32 offset_y, f32 offset_z);
f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
f32 entity_actor_yaw_diff_to_pos(ModelInstance *actor, f32 *target_pos);
f32 entity_actor_yaw_turn_sign(ModelInstance *actor, f32 *target_pos);
void entity_calc_pitch_yaw_angles(f32 *out_angles, f32 *from_pos, f32 *to_pos);
void entity_dir_xz_from_player(f32 *out_dir, f32 *from_pos);
void entity_get_target_vec(f32 *out);
s32 debug_adjust_f32(u16 buttons, u16 inc_mask, u16 dec_mask, f32 *target, s32 wrap, f32 step,
        f32 min_val, f32 max_val);
s32 debug_adjust_s32(u16 buttons, u16 inc_mask, u16 dec_mask, s32 *target, s32 step, s32 min_val,
        s32 max_val, s32 wrap);
void entity_dir_from_player(f32 *out_dir, f32 *pos);
void entity_actor_move_local(ModelInstance *actor, f32 *local_delta);
void entity_actor_move_strafe(ModelInstance *actor, f32 strafe_speed, f32 forward_speed);
f32 entity_clamp_vector_length(f32 *vec, f32 max_len);
void entity_build_xz_basis(f32 (*out_mat)[4], f32 *from_pos, f32 *to_pos);
f32 entity_ping_pong_deg(s32 *angle_deg, s32 *dir_sign, s32 step_deg, s32 min_deg, s32 max_deg);
s32 entity_rand_range(s32 min_val, s32 max_val);
s32 entity_rand_signed_range(s32 min_val, s32 max_val);
f32 entity_rand_range_f32(f32 min_val, f32 max_val);
void entity_w31_a_build_actor_view_matrix(ModelInstance *actor);
void entity_w31_a_build_bone_matrix(Bone *bone, sceVu0FMATRIX parent_mat);
void entity_w31_a_update_bone_tree(Bone *bone, sceVu0FMATRIX parent_mat);
void entity_w31_a_bone_offset_to_local(
        f32 *out_vec, ModelInstance *actor, s32 bone_idx, f32 *in_vec);
void entity_w31_a_actor_forward_offset(f32 *out_vec, ModelInstance *actor, f32 offset_z);
void entity_w31_a_copy_bone_matrix(sceVu0FMATRIX out_mat, ModelInstance *actor, s32 bone_idx);
void entity_w31_a_copy_bone_pos(f32 *out_pos, ModelInstance *actor, s32 bone_idx);
void entity_w31_a_world_to_bone_local(
        f32 *out_vec, ModelInstance *actor, s32 bone_idx, f32 *world_pos);
f32 entity_w31_a_calc_bone_aim_yaw_wrapped(ModelInstance *actor, s32 bone_idx, f32 *target_pos);
f32 entity_w31_d_wrap_and_clamp_angle(f32 *angle_ptr, f32 min_angle, f32 max_angle);
void entity_w41_c_add_hp(s32 amount);
void entity_w41_c_add_mp(s32 amount);
void entity_w41_c_add_element_exp(s32 elem_idx, s32 amount);
void entity_w43_j_noop_a(void);
void entity_w43_j_noop_b(void);
void entity_w45_e_dir_to_angles(f32 *out_angles, f32 *dir);
void entity_w45_e_dir_to_wrapped_angles(f32 *out_angles, f32 *dir);
s32 entity_w46_h_step_s16_range(u16 flags, u16 inc_mask, u16 dec_mask, s16 *value, s16 step,
        s16 min_val, s16 max_val, s32 wrap);
s32 entity_w46_h_step_u8_range(u16 flags, u16 inc_mask, u16 dec_mask, u8 *value, u8 step,
        u8 min_val, u8 max_val, s32 wrap);
s32 entity_w47_d_project_check_bounds(f32 *world_pos, s32 half_w, s32 half_h);
s32 entity_w48_a_calc_jump_frames(f32 start_y, f32 target_y, f32 vel_y, f32 gravity);
void func_00130D68(ModelInstance *actor, s32 bone_a, s32 bone_b, f32 *offset, f32 y_offset);
void func_0012A320(s32 stage_id);
void func_0012DDA0(ModelInstance *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
void func_0012B240(ModelInstance *actor, s32 channel_mask, s32 step_delta, f32 blend_alpha);
s32 func_0012D600(
        f32 *out_vec, f32 *in_vec, f32 pitch_min, f32 pitch_max, f32 yaw_min, f32 yaw_max);
void func_0012B0D0(void *init_arg);
f32 func_0012CC68(f32 *out_angles, ModelInstance *actor, s32 bone_idx, f32 *target_pos);
void func_0012A8C8(s32 param0, s32 param1);
void entity_act_c_set_bone_channel_mask_range(
        ModelInstance *actor, s32 start_bone, s32 end_bone, s32 mask);
void entity_actor_calc_local_delta(f32 *out_delta, ModelInstance *actor, f32 *local_delta);
void entity_actor_move_forward(ModelInstance *actor, f32 speed);
void entity_w31_a_update_actor_matrices(ModelInstance *actor);
f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
#endif
