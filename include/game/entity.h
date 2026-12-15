#ifndef ER_GAME_ENTITY_H
#define ER_GAME_ENTITY_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/math.h"

/* Pitch and yaw limits of a bone aim, in radians (entity_calc_aim_euler,
   entity_w31_d_build_aim_basis). */
typedef struct AimLimits {
    f32 pitch_min;
    f32 pitch_max;
    f32 yaw_min;
    f32 yaw_max;
} AimLimits;

/* One line of the actor debug menu: its label and the step handler it starts. */
typedef struct ActorDebugMenuEntry {
    char *label;
    ActorStepFn step;
} ActorDebugMenuEntry;

typedef struct {
    u32 bit_index : 8;
    u32 flags : 24;
} ActorSpellControl;

typedef union {
    u32 word;
    ActorSpellControl control;
} ActorSpellFlags;

typedef enum OrbChildOffsetSlot {
    ORB_CHILD_OFFSET_UNSET = -1,
    ORB_CHILD_OFFSET_NEG_X_NEG_Y,
    ORB_CHILD_OFFSET_NEG_X,
    ORB_CHILD_OFFSET_POS_X_NEG_Y,
    ORB_CHILD_OFFSET_POS_X
} OrbChildOffsetSlot;

typedef struct {
    f32 x;
    f32 y;
} OrbChildOffset;

extern sceVu0FVECTOR D_0032F530;
extern ActorDebugMenuEntry actor_debug_menu[5];
extern f32 orb_child_speed;
extern f32 orb_child_max_speed;
extern f32 orb_child_turn_min_frames;
extern f32 orb_child_turn_max_frames;
extern f32 orb_child_offset_min_frames;
extern f32 orb_child_offset_max_frames;
extern f32 orb_child_pursuit_turn_rate;
extern f32 orb_child_aim_turn_rate;
extern f32 orb_child_pursuit_min_frames;
extern f32 orb_child_pursuit_max_frames;
extern f32 orb_child_cast_delay;
extern f32 orb_child_brake_factor;

/* How a controller runs its step each frame, by ActorCtrl.motion.fields.step_mode: run the step handler
   (entity_w43_j_run_step_and_check_changed) or count down the wait timer
   (entity_w43_j_tick_wait_timer). Called with the controller and its model instance. */
extern s32 (*actor_step_modes[])(ActorCtrl *ctrl, ModelInstance *actor);

/* Per entity id: the target range a controller starts with and the step handler it is queued
   with when it is set up. */
extern ActorTargetRange entity_target_ranges[];
extern ActorStepFn entity_start_steps[];
extern s32 D_0035BF1C;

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
void entity_get_target_vec(f32 *out, sceVu0FMATRIX mat);
void Matrix_ToEulerZYX(f32 *out, sceVu0FMATRIX mat);
void Matrix_ToEulerYZX(f32 *out, sceVu0FMATRIX mat);
void Bone_EaseRotTowardMatrix(f32 *angles, sceVu0FMATRIX mat, f32 rate);
s32 debug_adjust_f32(u16 buttons, u16 inc_mask, u16 dec_mask, f32 *target, f32 step, s32 wrap,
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
void Actor_AimBoneAtTarget(
        ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 height, f32 *rates);
void Bone_AimAtPoint(ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
        AimLimits *limits, f32 rate);
void Bone_AimAtPointDeg(ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
        f32 *limits_deg, f32 rate, f32 pitch_offset);
void Actor_AdvanceAnim(ModelInstance *actor, s32 channel_mask, f32 blend, s32 frame_step);
s32 Aim_ClampDirection(
        f32 *out_vec, f32 *in_vec, f32 pitch_min, f32 pitch_max, f32 yaw_min, f32 yaw_max);
void Actor_ResetAnimPose(ModelInstance *actor);
f32 Actor_CalcBoneTargetAngles(
        f32 *out_angles, ModelInstance *actor, s32 bone_idx, f32 *target_pos);
Spell *Actor_SpawnSpell(ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
void Actor_WorldToLocalPos(f32 *out, ModelInstance *actor, f32 *pos);
void entity_act_c_set_bone_channel_mask_range(
        ModelInstance *actor, s32 start_bone, s32 end_bone, s32 mask);
void entity_actor_calc_local_delta(f32 *out_delta, ModelInstance *actor, f32 *local_delta);
void entity_actor_move_forward(ModelInstance *actor, f32 speed);
void entity_w31_a_update_actor_matrices(ModelInstance *actor);
f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat);
void entity_act_h_rot_matrix_x(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat, f32 angle);
ActorCtrl *Actor_FindRoot(ActorCtrl *ctrl);
s32 entity_lerp_actor_yaw(ActorCtrl *ctrl, f32 base_yaw, f32 delta_yaw, s32 elapsed, s32 duration);
f32 Actor_CalcStrafeSign(ActorCtrl *ctrl, s32 param);
void entity_act_c_advance_ctrl_masked(ActorCtrl *ctrl, s32 channel_mask, s32 step_delta);
void entity_act_c_advance_ctrl(ActorCtrl *ctrl, s32 step_delta);
void entity_act_c_step_ctrl_masked(ActorCtrl *ctrl, s32 channel_mask);
void entity_act_c_step_ctrl(ActorCtrl *ctrl, void *actor);
s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
u16 entity_act_d_get_parent_id(ActorCtrl *ctrl);
s32 entity_act_d_has_parent_id(ActorCtrl *ctrl, s32 target_id);
void entity_act_d_set_mode(ActorCtrl *ctrl, u8 mode);
s32 entity_act_d_is_past_anim_end(ActorCtrl *ctrl, s16 frame);
ActorCtrl *entity_act_d_find_first_child(ActorCtrl *parent, ActorCtrl *ctrls, s32 count);
void entity_act_e_init_targets(ActorCtrl *ctrl);
void entity_act_e_dispatch_actor_action(ActorCtrl *ctrl);
void entity_act_e_deactivate(ActorCtrl *ctrl);
void Actor_InitCtrl(ActorCtrl *ctrl, ModelInstance *actor, s32 entity_id);
void Actor_Update(ActorCtrl *ctrl);
void ActorDebug_RunMenu(ActorCtrl *ctrl);
void ActorDebug_PlaceAtCamera(ActorCtrl *ctrl, ModelInstance *actor);
s32 Actor_ResyncPeers(ActorCtrl *ctrl);
void func_00132A08(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_e_init_health(ActorCtrl *ctrl);
void entity_act_e_debug_motion_stub(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_e_debug_sound_test(ActorCtrl *ctrl);
void entity_act_e_debug_transform_tuner(ActorCtrl *ctrl, ModelInstance *actor);
s32 entity_act_e_debug_enter_menu(ActorCtrl *ctrl, Spell *hit, SpellHitInfo *hit_info);
s32 ActorDebug_OnWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage);
void entity_act_e_sync_entity_id(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_setup_callbacks(ActorCtrl *ctrl);
void WingFlyer_FlyStep(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_idle_turn(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_select_next(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_strafe_circle(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_dash_attack(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_launch_jump(ActorCtrl *ctrl);
void entity_act_f_on_hit_a(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_on_hit_bc(ActorCtrl *ctrl);
void entity_act_f_retreat(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_init_wings(ActorCtrl *ctrl);
void OrbChild_Init(ActorCtrl *ctrl);
void entity_ai_aim_at_target(ActorCtrl *ctrl, ModelInstance *actor, f32 turn_rate);
void entity_caster_init(ActorCtrl *ctrl);
void entity_caster_idle(ActorCtrl *ctrl);
void entity_caster_attack_a(ActorCtrl *ctrl, ModelInstance *actor);
void entity_caster_on_hit(ActorCtrl *ctrl);
void entity_caster_on_die(ActorCtrl *ctrl, void *target);
void entity_caster_update(ActorCtrl *ctrl, ModelInstance *actor);
void entity_caster_aim_bones(ActorCtrl *ctrl, ModelInstance *actor);
void Caster_EnsureSummon(ActorCtrl *ctrl);
void Actor_ClearLinkedCounters(ActorCtrl *ctrl);
void entity_patrol_init(ActorCtrl *ctrl);
void *entity_ctrl_spawn_effect_at_actor(ActorCtrl *ctrl, u16 effect_id, s32 flag);
void *entity_ctrl_spawn_bone_back_fx(ActorCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx);
void entity_ctrl_spawn_bone_offset_fx(ActorCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx,
        f32 *dir, f32 offset_y, f32 offset_z);
void *entity_ctrl_spawn_bone_up_fx(ActorCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx);
void *entity_ctrl_spawn_local_effect(
        ActorCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx, f32 *rot);
s32 Actor_CalcTargetBand(ActorCtrl *ctrl, ActorTargetRange *range);
f32 entity_ctrl_abs_target_angle(ActorCtrl *ctrl, f32 *pos);
f32 entity_ctrl_yaw_diff_to_target(ActorCtrl *ctrl);
f32 entity_ctrl_abs_yaw_diff_to_target(ActorCtrl *ctrl);
void entity_ctrl_calc_aim_angles(ActorCtrl *ctrl, f32 *out_angles, f32 *from_pos);
f32 entity_ctrl_dist_3d_to_target(ActorCtrl *ctrl);
f32 entity_ctrl_abs_height_diff_ref(ActorCtrl *ctrl);
f32 entity_ctrl_dist_xz_to_target(ActorCtrl *ctrl);
s32 entity_motion_op_b540(ModelInstance *actor, s32 anim_id, s32 flags);
s32 entity_motion_op_b5f8(ModelInstance *actor, s32 anim_id, s32 blend, s32 loop);
s32 entity_motion_slot_b5f8(ModelInstance *actor, s32 idx, s32 blend);
s32 entity_motion_primary_b5f8(ModelInstance *actor, s32 blend);
s32 entity_motion_op_b890(
        ActorCtrl *slot, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 blend_speed);
s32 entity_motion_op_b930(
        ActorCtrl *slot, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 blend_speed);
s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
s32 entity_motion_op_bae0(ModelInstance *actor, s32 anim_id, f32 blend_speed);
void entity_set_part_flag(ModelInstance *actor, s32 index, s8 flag);
s32 entity_play_sfx(ActorCtrl *slot, s32 sfx_id, s32 param_lo, s32 param_hi, f32 volume);
s32 entity_play_sfx_1c4(ActorCtrl *slot);
s32 entity_play_sfx_1c6(ActorCtrl *slot);
u8 entity_alloc_voice(ActorCtrl *slot, s32 index, s32 packed_param, f32 *pos, f32 range);
void entity_free_voice(ActorCtrl *slot, s32 stop_flag);
s32 entity_try_apply(ActorCtrl *slot, s32 mode);
f32 entity_set_velocity_toward(ActorCtrl *ctrl, f32 *target_pos, f32 speed);
f32 entity_ctrl_add_local_velocity(ActorCtrl *ctrl, f32 *local_delta, f32 max_speed);
f32 entity_ctrl_add_forward_xz_vel(ActorCtrl *ctrl, f32 speed, f32 max_speed);
f32 entity_ctrl_add_strafe_xz_vel(
        ActorCtrl *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed);
s32 entity_ctrl_apply_vertical_step(ActorCtrl *ctrl, f32 delta_y);
ActorCtrl *entity_find_nearest_peer_node(ActorCtrl *ctrl, ActorCtrl *node, f32 *best_dist);
s32 Actor_IsPointBehindXZ(ModelInstance *actor, f32 *point);
s32 Actor_CanPursueTarget(ActorCtrl *ctrl);
s32 Actor_AttackPlayer(ActorCtrl *ctrl, s32 attack_index);
s32 Actor_HasTaggedBoneInFrameRange(
        ModelInstance *actor, u32 tag_kind, s32 min_frame, s32 max_frame);
f32 entity_w31_a_calc_target_yaw_diff(ActorCtrl *ctrl, f32 *from_pos);
f32 entity_w31_d_move_local_velocity(ActorCtrl *ctrl, f32 *local_delta, f32 max_speed);
f32 entity_w31_d_move_forward_xz_velocity(ActorCtrl *ctrl, f32 speed, f32 max_speed);
f32 entity_w31_d_move_strafe_xz_velocity(
        ActorCtrl *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed);
f32 entity_w31_d_scale_velocity_and_move(ActorCtrl *ctrl, f32 scale);
f32 entity_w31_d_scale_xz_velocity_and_move(ActorCtrl *ctrl, f32 scale);
f32 entity_w31_d_abs_turn_toward_pos(ActorCtrl *ctrl, f32 *target_pos, f32 turn_rate);
f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 turn_rate);
f32 entity_w31_d_abs_turn_toward_target(ActorCtrl *ctrl, f32 turn_rate);
s32 entity_w36_h_clamp_pos_xz_box(f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos);
s32 entity_w36_h_clamp_pos_cylinder(f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos);
f32 entity_w36_h_clamp_y(ActorCtrl *ctrl, f32 target_y);
f32 entity_w36_h_anchor_side_sign(ActorCtrl *ctrl);
void ActorCombat_SwingAttack(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w37_e_combat_advance(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w37_e_recover_push(ActorCtrl *ctrl, ModelInstance *actor);
s32 entity_w41_b_pick_band_value(ActorCtrl *ctrl, s32 val0, s32 val1, s32 val2, s32 val3, s32 val4);
s32 entity_w41_b_is_at_or_above_max_height(ActorCtrl *ctrl);
u16 entity_w41_b_get_entity_id(ActorCtrl *ctrl);
s32 entity_w41_b_has_entity_id(ActorCtrl *ctrl, s32 target_id);
s32 entity_w43_j_run_step_and_check_changed(ActorCtrl *ctrl);
s32 entity_w43_j_tick_wait_timer(ActorCtrl *ctrl);
void entity_w44_e_set_local_velocity(ActorCtrl *ctrl, f32 *local_vel);
void entity_w44_e_set_forward_velocity(ActorCtrl *ctrl, f32 speed);
void entity_w44_e_set_strafe_velocity(ActorCtrl *ctrl, f32 vel_x, f32 vel_z);
void entity_w44_e_death_fall(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w46_b_idle_effect_step(ActorCtrl *ctrl, ModelInstance *actor);
f32 entity_w46_b_turn_bone_aim(ActorCtrl *ctrl, f32 turn_rate);
s32 entity_w46_b_is_parent_alert_type(ActorCtrl *ctrl);
void entity_w46_b_on_hit_reset_hp(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w46_b_combat_wander(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w46_b_combat_attack_step(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w46_b_combat_face_target(ActorCtrl *ctrl, ModelInstance *actor);
s32 entity_w46_h_clamp_and_check_pos(f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos);
void entity_w48_i_init_debug_mode(ActorCtrl *ctrl);
ActorStepFn DebugMode_Update(ActorCtrl *ctrl);
void entity_w48_i_player_alert_blend(ActorCtrl *ctrl, ModelInstance *target);
void entity_w48_i_player_alert_push(ActorCtrl *ctrl, ModelInstance *target);
ActorCtrl *entity_w49_c_find_nearest_peer(ActorCtrl *ctrl, f32 max_dist);
void Actor_AttachChild(ActorCtrl *parent, ActorCtrl *child);
Spell *entity_w46_h_spawn_spell_params(f32 *pos, s32 max_timer, s32 sub_timer, f32 move_speed);
void *Actor_SpawnSpellAtTargetOffset(ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *spawn_pos,
        f32 offset_y, f32 offset_xz);
void *Actor_SpawnSpellInDirection(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *dir);
void entity_w31_a_spawn_bone_spell_simple(
        s8 effect_id, ModelInstance *actor, s32 bone_idx, f32 *local_offset);
void entity_w43_j_dispatch_event(ActorCtrl *ctrl, u16 event_flags);
void *entity_w44_e_spawn_aimed_bone_spell(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx);
void Actor_InitStageControllers(s32 count, ActorCtrl *ctrls, ModelInstance *actors);
s32 Actor_PlaySfx(ActorCtrl *ctrl, s32 index);
s32 Actor_PlaySfxRange(ActorCtrl *ctrl, s32 index, f32 range);
s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
s32 Actor_PlayAnim(ModelInstance *actor, s32 channel, s32 anim_id, s32 loop);
s32 Actor_PlayHitReaction(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
s32 entity_w31_d_call_step_handler(ActorCtrl *ctrl, ActorStepFn handler);
ActorStepFn entity_w31_d_get_step_handler(ActorCtrl *ctrl);
ActorStepFn entity_w41_b_set_band_step_handler(ActorCtrl *ctrl, ActorStepFn fn0, ActorStepFn fn1,
        ActorStepFn fn2, ActorStepFn fn3, ActorStepFn fn4);
s32 entity_act_c_seek_anim(
        ModelInstance *actor, s32 channel, s32 anim_id, u32 target_time, s32 loop);
s32 entity_act_c_try_play_anim(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, f32 blend_speed, s32 loop);
s32 entity_act_c_blend_channels(ActorCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer,
        s16 blend, s32 loop, f32 blend_speed);
s32 entity_act_c_step_blend_and_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
s32 entity_act_c_blend_pose(ModelInstance *actor, s32 channel, s32 anim_id, f32 blend_speed);
void ActorCombat_LeapAttack(ActorCtrl *ctrl, ModelInstance *actor);
Spell *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot);
Spell *entity_actor_spawn_local_effect(ModelInstance *actor, s8 effect_id, s32 bone_idx);
void entity_actor_world_to_local_delta(f32 *out_delta, ModelInstance *actor, f32 *local_delta);
f32 entity_actor_yaw_turn_step(ModelInstance *actor, f32 *target_pos, f32 step);
s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
s32 entity_motion_op_b6b0(ActorCtrl *slot, s32 anim_id, s32 blend, f32 blend_speed);
s32 entity_get_bone_target_band(ModelInstance *actor, s32 bone_idx, ActorTargetRange *range);
f32 entity_turn_toward_pos(ActorCtrl *ctrl, f32 *target_pos, f32 turn_rate);
void entity_aim_bone_euler(
        ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, f32 *rates);
void entity_aim_bone_clamped_deg(ModelInstance *actor, s32 bone_idx, s32 parent_idx,
        f32 *target_pos, f32 *limits_deg, f32 rate);
void entity_calc_aim_euler(
        f32 *out_euler, Bone *parent_bone, f32 *local_offset, f32 *target_pos, AimLimits *limits);
void entity_set_step_state(ActorCtrl *ctrl, ActorStepFn handler, s32 wait_limit);
s32 entity_set_step_handler(
        ActorCtrl *ctrl, void (*handler)(ActorCtrl *ctrl, ModelInstance *actor), s32 call_now);
void entity_w31_d_build_aim_basis(sceVu0FMATRIX out_basis, void *parent_bone, f32 *local_offset,
        f32 *target_pos, AimLimits *limits);
s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, ActorStepFn handler);
ActorStepFn entity_w31_d_pick_step_handler(
        ActorCtrl *ctrl, s32 chance, ActorStepFn handler_a, ActorStepFn handler_b);
ActorStepFn entity_w41_b_call_band_handler(ActorCtrl *ctrl, ActorStepFn fn0, ActorStepFn fn1,
        ActorStepFn fn2, ActorStepFn fn3, ActorStepFn fn4);
ActorStepFn entity_w41_b_change_band_step_handler(ActorCtrl *ctrl, ActorStepFn fn0, ActorStepFn fn1,
        ActorStepFn fn2, ActorStepFn fn3, ActorStepFn fn4);
void entity_w42_h_select_band_action(ActorCtrl *ctrl);
s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos);

/* The body of entity_w31_d_build_aim_basis, which retail inlines into Bone_AimAtPoint and
   Bone_AimAtPointDeg (a call compiles differently). */
static inline void entity_w31_d_build_aim_basisInline(sceVu0FMATRIX out_basis, Bone *parent_bone,
        f32 *local_offset, f32 *target_pos, AimLimits *limits) {
    sceVu0FMATRIX parent_inv;
    f32 world_pos[4];
    f32 pad_vec[4]; /* never used; retail reserves its frame space */
    f32 up_dir[4];
    f32 proj[4];

    (void)pad_vec;
    Vector_ApplyMatrix(world_pos, parent_bone, local_offset);
    entity_act_h_transpose_matrix(parent_inv, parent_bone->mat);
    Vector_Subtract(up_dir, world_pos, target_pos);
    Vector_ApplyMatrix(out_basis[2], parent_inv, up_dir);
    if (limits != NULL) {
        Aim_ClampDirection(out_basis[2], out_basis[2], limits->pitch_min, limits->pitch_max,
                limits->yaw_min, limits->yaw_max);
    }

    Vector_Normalize(out_basis[2], out_basis[2]);
    up_dir[0] = 0.0f;
    up_dir[1] = 1.0f;
    up_dir[2] = 0.0f;
    up_dir[3] = 0.0f;
    Vector_ApplyMatrix(up_dir, parent_inv, D_0032F530);
    Vector_Scale(proj, out_basis[2],
            out_basis[2][0] * up_dir[0] + out_basis[2][1] * up_dir[1] +
                    out_basis[2][2] * up_dir[2]);
    Vector_Subtract(out_basis[1], up_dir, proj);
    Vector_Normalize(out_basis[1], out_basis[1]);
    Vector_Cross(out_basis[0], out_basis[1], out_basis[2]);
}
#endif
