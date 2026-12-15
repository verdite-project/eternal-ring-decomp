#ifndef ER_GAME_ENEMY_H
#define ER_GAME_ENEMY_H

#include "common.h"
#include "actor.h"
#include "game/debug.h"

/* A page of the enemy debug menu: called each frame by enemy_w46_d_debug_menu_run with the menu,
   the controller, its actor data and its model instance; each page takes what it uses and returns
   nothing (the caller treats the call as returning s32). */
typedef void (*EnemyDebugMenuFn)();

/* The enemy debug menu: the page shown, whether the page has set itself up, the frames on the
   page, and the selected line (and a second selection some pages keep). */
typedef struct EnemyDebugMenu {
    EnemyDebugMenuFn page;
    s32 initialized;
    s32 counter;
    s32 selected;
    s32 sub_selected;
} EnemyDebugMenu;

/* One line of the enemy debug menu's main page: its label and the page it opens. */
typedef struct {
    char *label;
    EnemyDebugMenuFn page;
} EnemyDebugMenuEntry;

/* One shockwave (a pool of 32): kind, strength, radius, timer, position and direction. */
typedef struct ShockwaveEffect {
    s8 active_id;
    s8 type;
    u8 pad_02[2];
    f32 strength;
    f32 radius;
    s32 timer;
    f32 pos[4];
    f32 dir[4];
    s32 duration;
    u8 pad_34[0xC];
} ShockwaveEffect;

typedef void (*ShockwaveCallback)(ShockwaveEffect *wave);

extern ShockwaveEffect D_00205B70[32];
extern const Vec4 D_00354D90;
extern f32 D_0035BB08;
extern f32 D_0035BB54;
extern f32 D_0035BB58;
extern f32 D_0035BB5C;
extern f32 D_0035BB68;
extern f32 D_0035BB6C;
extern f32 D_0035BB10;
extern f32 D_0035BB14;
extern f32 D_0035BB18;
extern f32 D_0035BB1C;
extern f32 orb_stalker_step_speed;
extern f32 orb_stalker_speed_decay;
extern f32 orb_stalker_peer_distance;
extern f32 orb_stalker_goal_offset;
extern f32 orb_stalker_goal_radius;
extern f32 orb_stalker_move_min_frames;
extern f32 orb_stalker_move_max_frames;
extern f32 orb_stalker_turn_decay;
extern f32 orb_stalker_max_turn_deg;
extern f32 patrol_boss_charge_start_speed;
extern f32 patrol_boss_charge_accel;
extern f32 patrol_boss_charge_max_speed;
extern f32 patrol_boss_advance_start_speed;
extern f32 patrol_boss_advance_accel;
extern f32 patrol_boss_advance_max_speed;
extern f32 patrol_boss_max_turn_deg;
extern f32 patrol_boss_tracking_rate;
extern f32 D_0035BC98;
extern f32 D_0035BC9C;
extern f32 D_0035BCA0;
extern f32 D_0035BCA4;
extern f32 D_0035BCA8;
extern f32 D_0035BCAC;
extern f32 D_0035BCF0;
extern f32 D_0035BCFC;
extern f32 D_0035BD38;
extern f32 D_0035BD44;
extern f32 D_0035BD48;
extern f32 D_0035BD4C;
extern f32 D_0035BD00;
extern f32 D_0035BD04;
extern f32 D_0035BD08;
extern f32 D_0035BD0C;
extern f32 D_0035BF88;
extern f32 D_0035BF8C;
extern f32 D_0035BF90;
extern f32 D_003302A0[4];

extern void (*D_003306D8[])(void *wave);

extern f32 D_00330380[7][4];
extern f32 D_003303F0[7];
extern s32 D_0032FF40[];
extern f32 D_0035BC90;
extern f32 wind_zone_strength;
extern f32 wind_zone_half_width;
extern f32 D_0035C144;
extern f32 wind_zone_depth;
extern f32 D_0035C14C;
extern f32 wind_zone_drift_damping;
extern f32 orb_volley_shots_min;
extern f32 orb_volley_shots_max;
extern f32 orb_volley_delay_min;
extern f32 orb_volley_delay_max;
extern f32 orb_volley_dist_min;
extern f32 orb_volley_dist_max;
extern f32 orb_charge_delay_min;
extern f32 orb_charge_delay_max;
extern f32 orb_charge_speed;
extern f32 orb_charge_steer;
extern f32 orb_charge_max_speed;
extern f32 orb_charge_hit_speed;
extern f32 orb_height_ease;
extern f32 orb_height_step;
extern f32 strafe_hop_speed;
extern f32 strafe_hop_damping;
extern f32 strafe_rest_damping;
extern f32 strafe_turn_rate;
extern f32 home_return_watch_time;
extern EnemyDebugMenu enemy_debug_menu;
extern EnemyDebugMenuEntry enemy_debug_menu_pages[9];
extern s16 enemy_debug_body_hp;
extern s16 enemy_debug_body_damage_hp;
extern s16 enemy_debug_body_radius;
extern s16 enemy_debug_body_height;
extern DebugTuneS16 enemy_debug_body_lines[4];
extern char D_0035C1B8[];

void enemy_act_b_noop(void);
void HoverFlyer_Init(ActorCtrl *ctrl);
void PatrolFlyer_Init(ActorCtrl *ctrl);
void PatrolFlyer_Hover(ActorCtrl *ctrl, ModelInstance *actor);
void PatrolFlyer_Engage(ActorCtrl *ctrl, ModelInstance *actor);
f32 PatrolFlyer_PickStrafeSpeed(ActorCtrl *ctrl, ModelInstance *actor, f32 speed);
void HoverFlyer_TrackTarget(ActorCtrl *ctrl, ModelInstance *actor);
void PartBoss_Init(ActorCtrl *ctrl);
void PartBoss_Die(ActorCtrl *ctrl, ModelInstance *actor);
void OrbStalker_Init(ActorCtrl *ctrl);
void OrbStalker_StepTowardGoal(ActorCtrl *ctrl, ModelInstance *actor);
void OrbStalker_TurnToTarget(ActorCtrl *ctrl);
void BossPart_SyncSpellMarks(ActorCtrl *ctrl_a, ActorCtrl *ctrl_b);
void PerchFlyer_TakeOff(ActorCtrl *ctrl, ModelInstance *target);
void BossPart_KillParent(ActorCtrl *ctrl);
void enemy_debug_menu_noop(void);
void shockwave_update_all(void);
void shockwave_init_none(void);
void shockwave_clear_all(void);
void particle_update_all(void);
void particle_update_noop(void);
void enemy_debug_menu_init(void);
void enemy_debug_menu_set_state(EnemyDebugMenu *menu, EnemyDebugMenuFn page);
void EnemyDebugMenu_RunMainPage(EnemyDebugMenu *menu);
void EnemyDebugMenu_EditBody(EnemyDebugMenu *menu, ActorCtrl *ctrl, ActorData *data);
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
void PartBoss_SolveNeckChain(ModelInstance *actor, f32 *pos);
void PerchFlyer_EvadeSpell(ActorCtrl *ctrl, Spell *collider, SpellHitInfo *hit_info);
void PerchFlyer_Update(ActorCtrl *ctrl, ModelInstance *actor);
u8 *func_001589C0(u8 *pool_ptr);
void *Shockwave_Spawn(s32 type, f32 *pos, f32 *dir, s32 duration, f32 strength, f32 radius);
void *Particle_Spawn(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
void func_00144520(ActorCtrl *ctrl, ModelInstance *actor);
void func_00144718(ActorCtrl *ctrl, ModelInstance *actor);
void Ambusher_OrbitTarget(ActorCtrl *ctrl, ModelInstance *actor);
void PatrolBoss_Init(ActorCtrl *ctrl);
void PatrolBoss_SelectIdleAction(ActorCtrl *ctrl);
void PatrolBoss_SelectAlertAction(ActorCtrl *ctrl);
void PatrolBoss_Strike(ActorCtrl *ctrl, ModelInstance *actor);
void PatrolBoss_Patrol(ActorCtrl *ctrl);
void PatrolBoss_StartAttack(ActorCtrl *ctrl);
void PatrolBoss_RecoverFromAttack(ActorCtrl *ctrl);
void PatrolBoss_UpdateMovement(ActorCtrl *ctrl, ModelInstance *actor);
s32 Boss_PatrolOnWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage);
void PatrolBoss_HandleAlert(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info);
s32 PatrolBoss_CheckGuard(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info);
void PatrolBoss_ReactToHit(ActorCtrl *ctrl, ModelInstance *actor);
void PatrolBoss_InterruptIdle(ActorCtrl *ctrl);
void PatrolBoss_Die(ActorCtrl *ctrl, ModelInstance *actor);
void PatrolBoss_Advance(ActorCtrl *ctrl, ModelInstance *actor);
void PatrolBoss_WaitForModeChange(ActorCtrl *ctrl, ModelInstance *actor);
void func_0013D088(ActorCtrl *ctrl, ModelInstance *actor);
void PatrolBoss_UpdateHeadAim(ActorCtrl *ctrl, ModelInstance *actor);
void PatrolBoss_SetPartChannels(ActorCtrl *ctrl);
void PatrolBoss_RequestMode(ActorCtrl *ctrl, s32 mode);
void PatrolBoss_SetMode(ActorCtrl *ctrl, s32 mode);
u8 PatrolBoss_GetMovementAnimation(ActorCtrl *ctrl);
s32 PatrolBoss_IsMovementAnimationFinished(ActorCtrl *ctrl);
s32 PatrolBoss_PlayChargeAnimation(ActorCtrl *ctrl);
s32 PatrolBoss_PlayAdvanceAnimation(ActorCtrl *ctrl);
void Flyer_DiveDrop(ActorCtrl *ctrl, ModelInstance *actor);
void Flyer_Descend(ActorCtrl *ctrl, ModelInstance *actor);
void func_001527B0(ActorCtrl *ctrl, ModelInstance *actor);
void Orb_Init(ActorCtrl *ctrl, ModelInstance *actor);
void Orb_FireVolley(ActorCtrl *ctrl, ModelInstance *actor);
void Orb_ChargeTarget(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_act_c_init(ActorCtrl *ctrl);
void enemy_act_c_wait_step(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_act_c_idle_turn(ActorCtrl *ctrl, ModelInstance *actor);
void Strafe_HopAroundTarget(ActorCtrl *ctrl, ModelInstance *actor);
void HomeReturn_WatchTarget(ActorCtrl *ctrl, ModelInstance *actor);
void HomeReturn_WalkHome(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_act_c_hover_wait(ActorCtrl *ctrl);
void enemy_act_c_lunge(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_act_c_on_hit(ActorCtrl *ctrl);
void enemy_act_c_on_state_change(ActorCtrl *ctrl);
void enemy_act_c_update_linked(ActorCtrl *ctrl, void *actor);
void enemy_act_c_aim_head(ActorCtrl *ctrl, ModelInstance *actor);
s32 enemy_act_c_check_linked_los(ActorCtrl *ctrl);
s32 enemy_act_c_has_linked_track(ActorCtrl *ctrl);
void *enemy_act_c_get_linked_handler(ActorCtrl *ctrl);
void enemy_leap_slam(ActorCtrl *ctrl);
void enemy_leap_pursue(ActorCtrl *ctrl, ModelInstance *target);
void enemy_behav_step_sub(ActorCtrl *ctrl, ModelInstance *target);
void enemy_behav_recover_push(ActorCtrl *ctrl);
void enemy_behav_hit_react(ActorCtrl *ctrl, ModelInstance *target);
void enemy_behav_burst_die(ActorCtrl *ctrl, ModelInstance *target);
s32 enemy_check_strafe_input(ActorCtrl *ctrl);
void enemy_set_orbit_dir(ActorCtrl *ctrl, f32 dir);
s32 enemy_update_strafe_approach(ActorCtrl *ctrl);
void enemy_flip_orbit_dir(ActorCtrl *ctrl);
void enemy_flyer_idle(ActorCtrl *ctrl);
void enemy_flyer_swoop(ActorCtrl *ctrl, ModelInstance *target);
void enemy_flyer_pause(ActorCtrl *ctrl);
void enemy_flyer_on_hit(ActorCtrl *ctrl);
void enemy_flyer_on_wake(ActorCtrl *ctrl);
void enemy_stalker_init(ActorCtrl *ctrl);
void enemy_stalker_patrol(ActorCtrl *ctrl, ModelInstance *target);
void enemy_stalker_wait(ActorCtrl *ctrl);
void enemy_stalker_die_fade(ActorCtrl *ctrl, ModelInstance *target);
void enemy_hover_orbit(ActorCtrl *ctrl, ModelInstance *target);

/* A wyvern action: the sub-handler the wyvern's step handlers run each frame. */
typedef void (*EnemyActionFn)(ActorCtrl *ctrl);

typedef struct {
    u8 pad_00[0xB];
    s8 swim_anim;
    s8 hit_flag;
    s8 swim_step;
    u8 pad_0E[1];
    s8 track_target;
    u8 pad_10[0x10];
    s32 move_timer;
    s32 swim_timer;
    s32 action_timer;
    u8 pad_2C[0x14];
    s32 turn_count;
    f32 breath_pitch;
    f32 sweep_angle;
    EnemyActionFn action;
    u8 pad_50[8];
} ActorWorkWyvern;

typedef union {
    uptr addr;
    Bone *ptr;
} BoneAddress;

/* Rest length of each bone of the wyvern's neck chain (bones 12 to 18). */
extern f32 wyvern_bone_lengths[7];
/* Where the wyvern's neck chain (bones 12 to 18) is aimed this frame. */
extern f32 wyvern_chain_points[7][4];
/* Tunables of the hover dive and strike step (func_00144718): two turn rates in degrees, the
   speed decay per frame, the take-off speed and the frames of the strike. */
extern f32 D_0035BC5C;
extern f32 D_0035BC68;
extern f32 D_0035BC6C;
extern f32 D_0035BC70;
extern f32 D_0035BC74;
/* Wyvern tunables: the wing-fold blend rate and length, and the yaw window (degrees) in which
   it turns in place instead of flying to its goal. */
extern f32 D_0035C108;
extern f32 D_0035C10C;
extern f32 D_0035C110;

void enemy_wyvern_on_collide(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit);
void enemy_wyvern_set_action(ActorCtrl *ctrl, EnemyActionFn action_fn);
void enemy_wyvern_nop(void);
void enemy_w37_j_wyvern_sweep_step(ActorCtrl *ctrl, ModelInstance *actor);
void Wyvern_Update(ActorCtrl *ctrl, ModelInstance *actor);
s32 Wyvern_CheckWeaponRecoil(ActorCtrl *ctrl, ModelDamageInfo *damage);
s32 enemy_wyvern_on_hit(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit);
void enemy_wyvern_update_death(ActorCtrl *ctrl);
void WindZone_Init(ActorCtrl *wind);
void WindZone_PushCamera(ActorCtrl *wind);
s32 WindZone_CalcPush(f32 *push, ActorCtrl *wind);
void enemy_wyvern_action_idle(ActorCtrl *ctrl);
void enemy_wyvern_action_hover(ActorCtrl *ctrl);
void enemy_wyvern_action_descend(ActorCtrl *ctrl);
void enemy_wyvern_action_recoil(ActorCtrl *ctrl);
void enemy_wyvern_aim_wing(ActorCtrl *ctrl, s32 bone_idx, f32 offset_y, f32 scale);
void enemy_wyvern_reset_swim(ActorCtrl *ctrl);
s32 enemy_wyvern_step_swim(ActorCtrl *ctrl, f32 *target_pos, s32 sync_sub);
s32 enemy_wyvern_check_dead(ActorCtrl *ctrl);
void wind_zone_setup(ActorCtrl *wind, ModelInstance *actor);
void wind_zone_think(ActorCtrl *wind, ModelInstance *actor);
f32 enemy_w30_a_linked_dist_xz(ActorCtrl *ctrl);
void enemy_w30_a_enter_wyvern_init(ActorCtrl *ctrl);
void Wyvern_Init(ActorCtrl *ctrl, ModelInstance *actor);
void Wyvern_FlyToGoalAndLand(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w41_e_wyvern_combo_step(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w30_a_wyvern_alert(ActorCtrl *ctrl);
void enemy_w30_a_wyvern_chase(ActorCtrl *ctrl);
void enemy_w40_g_update_wing_aim(ActorCtrl *ctrl);
void enemy_w40_g_update_tail_aim(ActorCtrl *ctrl, ModelInstance *actor);
void Wyvern_AimBodyChain(ModelInstance *actor, f32 (*targets)[4]);
s32 enemy_w44_i_count_active_spawns(ActorCtrl *ctrl);
void enemy_w44_i_deactivate_spawns(ActorCtrl *ctrl);
void enemy_w44_i_hop_step(ActorCtrl *ctrl);
void enemy_w46_d_wyvern_takeoff_step(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w46_d_wyvern_action_takeoff(ActorCtrl *ctrl);
void enemy_w46_d_wyvern_spawn_breath(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w46_d_debug_menu_run(ActorCtrl *ctrl);
s32 enemy_w48_f_set_linked_progress(ActorCtrl *ctrl, f32 value);
void enemy_w48_f_caster_decide(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w48_f_caster_attack_b(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w48_f_caster_spell(ActorCtrl *ctrl, ModelInstance *actor);
s32 enemy_w48_f_caster_move(ActorCtrl *ctrl, ModelInstance *actor, s32 play_intro);
void SentryScout_StrafeFire(ActorCtrl *ctrl, ModelInstance *actor);
s32 Leaper_HopAside(ActorCtrl *ctrl, ModelInstance *actor);
s32 Guardian_StepAndAimHead(ActorCtrl *ctrl, s32 aim_flag);
void Flyer_Circle(ActorCtrl *ctrl, ModelInstance *actor);
void Swooper_Update(ActorCtrl *ctrl, ModelInstance *actor);
void Swooper_Lunge(ActorCtrl *ctrl, ModelInstance *actor);
void Colossus_Init(ActorCtrl *ctrl);
void Colossus_TurnToTarget(ActorCtrl *ctrl, ModelInstance *actor);
void SentinelBeacon_Init(ActorCtrl *ctrl);
void func_00146350(ActorCtrl *ctrl, ModelInstance *actor, s32 event);
void Beholder_StepWrappedAngle(f32 *angle, f32 *rate, f32 limit);
void Beholder_DriftTowardTarget(ActorCtrl *ctrl, ModelInstance *actor);
void HoverGuard_Init(ActorCtrl *ctrl);
void HoverEntity_TurnToward(ActorCtrl *ctrl, f32 *target_pos, f32 turn_step, f32 max_rate);
void HoverEntity_UpdateTrailFx(ActorCtrl *ctrl, ModelInstance *actor);
#endif
