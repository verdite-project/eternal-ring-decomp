#ifndef ER_GAME_MODEL_H
#define ER_GAME_MODEL_H

#include "common.h"
#include "actor.h"

/* A combat dodge jump: its start velocity and gravity, the jump and landing animations. */
typedef struct {
    f32 velocity[4];
    f32 gravity;
    u8 jump_anim;
    u8 land_anim;
    u8 pad_16[0xA];
} CombatDodge;

extern CombatDodge combat_dodge_back;
extern CombatDodge combat_dodge_right;
extern CombatDodge combat_dodge_left;
extern f32 D_0032FE00[4];
extern f32 D_0032FE10[4];
extern f32 D_0035BA68;
extern f32 D_0035BA70;
extern f32 D_0035BAA4;
extern f32 D_0035BAA8;
extern f32 D_0035BAAC;
/* The factor a stalker keeps of its speed when it moves the wrong way for its distance. */
extern f32 stalker_speed_damping;

void model_behav_calc_beam_origin(f32 *out_pos, ModelInstance *actor);
void model_act_a_init_handlers(ActorCtrl *ctrl);
void model_act_a_idle_anim(ActorCtrl *ctrl);
void model_act_a_patrol_turn(ActorCtrl *ctrl, ModelInstance *target);
void model_act_a_check_alert(ActorCtrl *ctrl);
void model_act_a_attack_step(ActorCtrl *ctrl, ModelInstance *target);
void model_act_a_on_update(ActorCtrl *ctrl, ModelInstance *target);
void model_act_a_on_damage(ActorCtrl *ctrl);
void model_act_a_on_alert(ActorCtrl *ctrl);
void model_act_a_on_death(ActorCtrl *ctrl, ModelInstance *target);
s32 model_act_a_step_turn_anim(ActorCtrl *ctrl);
void model_act_a_init_flyer(ActorCtrl *ctrl);
void model_act_a_flyer_move(ActorCtrl *ctrl);
void model_behav_arena_effect(ActorCtrl *ctrl, f32 *pos);
void Stalker_Init(ActorCtrl *ctrl);
ActorStepFn Stalker_Idle(ActorCtrl *ctrl);
void Stalker_MeleeAttack(ActorCtrl *ctrl, ModelInstance *target);
void Stalker_KeepDistance(ActorCtrl *ctrl, f32 target_dist);
void Sentinel_MeleeStrike(ActorCtrl *ctrl, ModelInstance *actor);
s32 model_behav_try_dodge(ActorCtrl *ctrl);
s32 model_behav_can_dodge_dir(ActorCtrl *ctrl, f32 dir_x, f32 dir_z);
void model_behav_stalk_approach(ActorCtrl *ctrl);
void model_behav_stalk_wait(ActorCtrl *ctrl);
void model_behav_stalk_retreat(ActorCtrl *ctrl);
void model_behav_stalk_attack(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_stalk_on_damage(ActorCtrl *ctrl);
void model_behav_stalk_update(ActorCtrl *ctrl, ModelInstance *target);
void Sentinel_Init(ActorCtrl *ctrl);
void func_00137CE0(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_sentinel_idle(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_sentinel_update(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_sentinel_clear_beam(ActorCtrl *ctrl);
void model_behav_sentinel_on_damage(ActorCtrl *ctrl);
void model_behav_sentinel_on_death(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_update_beam_pos(ActorCtrl *ctrl);
f32 model_behav_get_beam_alpha(ActorCtrl *ctrl);
s32 model_behav_step_wing_flap(ActorCtrl *ctrl);
s32 model_combat_can_attack(ActorCtrl *ctrl, ModelInstance *target);
f32 model_combat_apply_push(ActorCtrl *ctrl, ModelInstance *target, f32 scale);
f32 model_combat_step_push(ActorCtrl *ctrl, f32 scale);
s32 ModelCombat_DodgeJump(ActorCtrl *ctrl, ModelInstance *target, CombatDodge *dodge);
void ModelCombat_TriggerArenaEffects(ActorCtrl *ctrl);
void ModelCombat_Init(ActorCtrl *ctrl);
void model_combat_idle(ActorCtrl *ctrl);
void ModelCombat_CastAimedSpell(ActorCtrl *ctrl, ModelInstance *actor);
void model_combat_turn_to_attack(ActorCtrl *ctrl);
void model_combat_wait_attack(ActorCtrl *ctrl);
void model_combat_decide_near(ActorCtrl *ctrl);
void model_combat_decide_mid(ActorCtrl *ctrl);
void model_combat_decide_far(ActorCtrl *ctrl);
void model_combat_approach(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_dodge_back(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_dodge_right(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_dodge_left(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_lunge(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_slash(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_combo_slash(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_pause(ActorCtrl *ctrl);
void model_combat_update_a(ActorCtrl *ctrl);
void model_combat_update_b(ActorCtrl *ctrl);
void model_combat_on_hit(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_play_idle(ActorCtrl *ctrl, s16 blend);
void model_combat_arena_push(ActorCtrl *ctrl, s32 bone_idx, f32 *offset);
void model_w28_f_walk_approach(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_turn_to_target(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_melee_attack(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_leap_attack(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_on_damage(ActorCtrl *ctrl);
void model_w28_f_on_alert(ActorCtrl *ctrl);
void model_w28_f_on_death(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_sub_nop(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_sub_blend_idle(ActorCtrl *ctrl);
void model_w28_f_sub_watch_target(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_sub_roar_attack(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_sub_damage_idle(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_on_update(ActorCtrl *ctrl, ModelInstance *target);
f32 model_w28_f_face_target(ActorCtrl *ctrl, ModelInstance *target, f32 rate);
s32 model_w28_f_step_idle_anim(ActorCtrl *ctrl, s32 timer);
void model_w28_f_reset_walk(ActorCtrl *ctrl);
s32 model_w28_f_step_walk_cycle(ActorCtrl *ctrl, ModelInstance *target);
void model_w32_a_reset_turn(ActorCtrl *ctrl);
s32 model_w32_a_step_turn_cycle(ActorCtrl *ctrl, ModelInstance *target);
f32 model_w32_a_calc_clamped_turn_yaw(ActorCtrl *ctrl, ModelInstance *target, f32 step_rad);
void model_w32_a_aim_head(ActorCtrl *ctrl, ModelInstance *target);
void model_w32_a_aim_jaw(ActorCtrl *ctrl, ModelInstance *target);
s32 model_w32_a_get_target_band_and_aim(ActorCtrl *ctrl);
void model_w32_a_play_step_sfx_on_frames(ActorCtrl *ctrl, s32 frame_a, s32 frame_b);
void model_w32_a_set_sub_handler(ActorCtrl *ctrl, void *sub_handler);
void model_w41_d_sentinel_start_dash(ActorCtrl *ctrl, s32 band);
void model_w41_d_init_biped(ActorCtrl *ctrl);
void model_w41_d_idle_or_approach(ActorCtrl *ctrl);
void model_w41_d_patrol(ActorCtrl *ctrl, ModelInstance *target);
void model_w43_e_approach_step(ActorCtrl *ctrl, ModelInstance *target);
void ModelAct_FaceTarget(ActorCtrl *ctrl, ModelInstance *actor);
void model_w46_i_sentinel_beam(ActorCtrl *ctrl, ModelInstance *target);
void model_w46_i_sentinel_on_alert(ActorCtrl *ctrl);
s32 model_w46_i_sentinel_set_beam_alpha(ActorCtrl *ctrl, f32 alpha);
void model_w48_d_charge_attack(ActorCtrl *ctrl, ModelInstance *target);
s32 model_w48_d_can_dodge_or_turn(ActorCtrl *ctrl, ModelInstance *target, s32 should_turn);
void model_combat_evade_check(ActorCtrl *ctrl, Spell *hit);
#endif
