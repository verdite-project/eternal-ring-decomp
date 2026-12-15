#ifndef ER_GAME_PLAYER_H
#define ER_GAME_PLAYER_H

#include "common.h"
#include "actor.h"

/* Set while the player is in combat (a byte inside player_render_work). */
extern u8 player_combat_flag[];
/* The four ailment timers that items of use kinds 0x3B to 0x3E clear. */
extern s16 D_001FFB02[];
extern s16 D_001FFB04[];
extern s16 D_001FFB06[];
extern s16 D_001FFB08[];
extern f32 D_0035BB8C;
extern f32 D_0035BB90;
extern f32 D_0035BB94;
extern f32 D_0035BB98;
extern f32 D_0035BB9C;
extern f32 D_0035BBA0;
extern f32 D_0035BBA4;
extern f32 D_0035BBAC;
extern f32 D_0035BBB0;
/* Height of the player's eye above its position (inside player_render_work). */
extern f32 player_eye_height_offset[];
extern f32 player_pressure_scales[16];

/* The item pickup view, once a frame from main: 1 once the item is taken. */
s32 Player_UpdateItemPickup(void);
void Player_DrawDamageFlash(void);
void player_spell_rotate_dir_a(f32 *vec, f32 angle);
void player_spell_rotate_dir_b(f32 *vec, f32 angle);
void player_flyer_noop_a(void);
void player_flyer_noop_b(void);
void player_w33_d_emit_ring_burst(f32 *pos);
void player_w50_d_emit_dual_burst(Spell *spell);
void player_w33_d_noop(f32 *pos);
s32 player_w33_d_snap_pos_to_floor(f32 *pos);
s32 player_behav_check_owner_hit(ActorCtrl *ctrl, Spell *hit, SpellHitInfo *hit_info);
void player_behav_copy_parent_bone(ActorCtrl *ctrl, ModelInstance *target);
void OrbStalker_Alert(ActorCtrl *ctrl);
void player_flyer_perch_wait(ActorCtrl *ctrl, ModelInstance *target);
void player_flyer_dispatch(ActorCtrl *ctrl);
void player_flyer_return_anchor(ActorCtrl *ctrl, ModelInstance *target);
void player_flyer_hover_attack(ActorCtrl *ctrl, ModelInstance *target);
void player_flyer_on_hit(ActorCtrl *ctrl);
void player_flyer_on_die(ActorCtrl *ctrl);
void player_stalker_idle(ActorCtrl *ctrl);
void player_stalker_hover_pause(ActorCtrl *ctrl);
void player_stalker_calc_leap_vel(ActorCtrl *ctrl);
void player_stalker_on_die_fx(ActorCtrl *ctrl);
void player_stalker_on_hit(ActorCtrl *ctrl, ModelInstance *target);
void player_stalker_on_event(ActorCtrl *ctrl, ModelInstance *target);
void player_stalker_on_die(ActorCtrl *ctrl, void *target);
void player_motion_idle_blend(ActorCtrl *ctrl);
void player_idle_enter(ActorCtrl *ctrl);
void player_idle_wait(ActorCtrl *ctrl);
void Player_AlertParentNearby(ActorCtrl *ctrl, ModelInstance *actor);
void Player_DebugMove(ActorCtrl *ctrl, ModelInstance *actor);
void player_combat_pause(ActorCtrl *ctrl);
void player_combat_check_reset(ActorCtrl *ctrl);
void player_combat_on_event(ActorCtrl *ctrl);
void func_00133FC0(ActorCtrl *ctrl);
void player_idle_reset(ActorCtrl *ctrl);
void player_check_reset(ActorCtrl *ctrl);
void player_check_idle_state(ActorCtrl *ctrl);
void player_init_alert(ActorCtrl *ctrl);
void player_alert_noop(ActorCtrl *ctrl, ModelInstance *target);
void player_alert_parent(ActorCtrl *ctrl, f32 *target_pos);
void player_enable_hit_handler(ActorCtrl *ctrl);
s32 player_record_hit(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info);
void player_enter_debug_move(ActorCtrl *ctrl);
void player_init_combat(ActorCtrl *ctrl);
ActorCtrl *player_find_alert_node(ActorCtrl *node);
void player_combat_alert_turn(ActorCtrl *ctrl);
void player_spell_track_update(Spell *spell);
void player_spell_orb_init(Spell *spell);
void player_spell_orb_update(Spell *spell);
void player_spell_burst_init(Spell *spell);
void player_spell_storm_init(Spell *spell);
void player_spell_storm_update(Spell *spell);
void player_spell_fade_color_a(Spell *spell);
void player_spell_barrage_update(Spell *spell);
void player_spell_fade_color_b(Spell *spell);
void player_spell_homing_update(Spell *spell);
void player_w31_e_homing_spell_init(Spell *spell);
f32 player_w33_d_calc_cam_dist_atten(Spell *spell, f32 max_dist);
f32 player_w33_d_get_target_hp_ratio(Spell *spell);
void player_w33_d_emit_target_aura(Spell *spell, f32 scale_factor);
f32 player_w33_d_get_target_scale(Spell *spell);
s32 player_w33_d_snap_to_target_center(Spell *spell);
void player_w34_b_spell_init(Spell *spell);
void player_w34_b_spell_update(Spell *spell);
void player_w35_b_emit_scatter_spark(Spell *spell);
s32 player_w35_b_snap_to_target(Spell *spell);
void player_w35_h_spell_init(Spell *spell);
void player_w37_f_burst_update(Spell *spell);
s32 player_w37_f_calc_target_dir(Spell *spell);
void player_w37_h_emit_floor_ring(Spell *spell);
void player_w38_b_heal_init(Spell *spell);
void player_w38_f_target_spell_init(Spell *spell);
void player_w39_c_spell_init(Spell *spell);
void player_w40_a_spell_init(Spell *spell);
void player_w48_g_reflect_target_spell(Spell *spell);
void player_w48_h_burst_trail_update(Spell *spell);
void player_w48_h_beam_charge_update(Spell *spell);
void player_w49_h_spell_a_init(Spell *spell);
void player_w49_h_spell_c_init(Spell *spell);
void player_w49_h_spell_e_init(Spell *spell);
void player_w49_h_spell_g_init(Spell *spell);
void player_w50_h_burst_spell_init(Spell *spell);
void Player_UpdateControls(void);
void Player_FindInteractionTarget(void);
void func_001BA038(void);
f32 Player_YawStepToward(f32 *from, f32 *to, f32 angle, f32 max_step);
f32 Player_PitchStepToward(f32 *from, f32 *to, f32 angle, f32 max_step);
void Player_StepWalkCycle(void);
void Player_StepDeathCamera(void);
void Player_PoisonWobble(s32 draw);
void Player_StepWeaponModel(void);
void func_0011CF80(void);
void func_0011D9E0(void);
void Player_ApplyPlatformDelta(void);
void Player_DecayCameraRecoil(void);
void Player_FallToFloor(void);
void Player_ClimbToFloor(void);
#endif
