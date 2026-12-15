#ifndef ER_GAME_COLLISION_H
#define ER_GAME_COLLISION_H

#include "common.h"
#include "actor.h"

/* The triangle and cylinder tests share this scratchpad result. */
typedef struct CollisionResult {
    f32 point[4];
    s32 hit;
    f32 distance;
    u8 pad_18[0x18];
    f32 normal[4];
} CollisionResult;

/* The weapon callback reuses the collision result area after the distance is saved. */
#define SWING_GUARD_HIT ((ModelDamageInfo *)0x70000000)
#define COLLISION_RESULT ((CollisionResult *)0x70000000)
/* where the collision tests put a model hit mesh vertices, moved into the world */
#define COLLISION_VERTS ((sceVu0FVECTOR *)0x70000100)

/* The same fields, each reached at its own constant address. Through COLLISION_RESULT-> a run of
   stores in one block shares a base register; retail addresses every field on its own there. */
#define COLLISION_HIT (*&COLLISION_RESULT->hit)
#define COLLISION_DISTANCE (*&COLLISION_RESULT->distance)
#define COLLISION_POINT(i) (*&COLLISION_RESULT->point[i])

extern const Vec4 collision_up;
extern const Vec4 collision_down;
extern ActorCtrl *collision_actor_list[];
extern f32 D_0035BAF0;
extern f32 D_0035BAF4;
extern f32 D_0035BAF8;
extern f32 D_0035BAFC;
extern f32 D_0035BB00;
extern f32 D_0035BB04;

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
void func_0011E488(void);
void Collision_MoveActors(void);
void Collision_CheckWeaponHits(ModelInstance *weapon, s32 mode);
void func_00121720(void);
void Collision_SetActorFloorHeights(void);
void Collision_FindPropFloors(void);
s32 Model_IsBeyondRangeXZ(ModelInstance *model, f32 *point, f32 range);
s32 Collision_FindStageFloor(f32 *pos, f32 *out_y);
void collision_act_a_wing_flap_update(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_a_free_voice(ActorCtrl *ctrl);
void collision_act_a_alloc_voice(ActorCtrl *ctrl);
void collision_act_a_sync_spawn_pos(ActorCtrl *ctrl);
s32 collision_act_a_has_active_track(ActorCtrl *ctrl);
void collision_act_a_steer_approach(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_a_attack(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_a_push_recover(ActorCtrl *ctrl);
void collision_act_b_idle_nop(ActorCtrl *ctrl);
void collision_act_b_on_die(ActorCtrl *ctrl);
void collision_act_b_on_hit(ActorCtrl *ctrl);
void collision_act_b_sync_parent_flag(ActorCtrl *ctrl);
void collision_act_b_boss_idle(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_b_boss_attack(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_b_boss_release(ActorCtrl *ctrl);
void collision_act_b_boss_sync_parts(ActorCtrl *ctrl, u16 flags);
void collision_act_b_sync_part_hp(ActorCtrl *dst, ActorCtrl *src, s32 idx);
void collision_act_b_boss_on_die(ActorCtrl *ctrl, ModelInstance *actor);
s32 collision_act_c_ease_tail_pitch_zero(ActorCtrl *ctrl, ModelInstance *actor, f32 rate);
void collision_act_c_calc_head_target(f32 *out_pos, ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_c_debug_move_head(f32 *out_pos, ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_c_part_update(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_c_part_on_hit(ActorCtrl *ctrl);
void hover_entity_update(ActorCtrl *ctrl, ModelInstance *actor);
void hover_entity_free_voice(ActorCtrl *ctrl);
void hover_entity_on_hit(ActorCtrl *ctrl, ModelInstance *actor);
void hover_entity_on_alert_rise(ActorCtrl *ctrl, ModelInstance *actor);
void hover_entity_on_death(ActorCtrl *ctrl, ModelInstance *actor);
s32 hover_entity_beacon_alerted(ActorCtrl *ctrl);
f32 hover_entity_apply_velocity(ActorCtrl *ctrl, ModelInstance *actor);
void hover_entity_release_trail_fx(ActorCtrl *ctrl);
void sentinel_beacon_update(ActorCtrl *ctrl, ModelInstance *actor);
s32 sentinel_beacon_linked_active(ActorCtrl *ctrl);
void sentry_scout_idle(ActorCtrl *ctrl);
void sentry_scout_attack_a(ActorCtrl *ctrl, ModelInstance *actor);
void sentry_scout_attack_b(ActorCtrl *ctrl);
void sentry_scout_wait(ActorCtrl *ctrl);
void sentry_scout_update(ActorCtrl *ctrl, void *target);
void sentry_scout_on_death(ActorCtrl *ctrl, void *target);
void sentry_scout_set_cooldown(ActorCtrl *ctrl, s32 min_val, s32 max_val);
s32 sentry_scout_cooldown_ready(ActorCtrl *ctrl);
void colossus_idle_sleep(ActorCtrl *ctrl);
void colossus_walk_alert(ActorCtrl *ctrl);
void colossus_patrol_step(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_select_attack(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_hover_track(ActorCtrl *ctrl);
void colossus_update(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_on_push(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_on_wake(ActorCtrl *ctrl);
void colossus_on_death(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_update_bone_fx(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w29_d_boss_patrol(ActorCtrl *ctrl);
void collision_w29_d_boss_attack(ActorCtrl *ctrl);
void collision_w29_d_boss_attack_recover(ActorCtrl *ctrl);
void collision_w29_d_update(ActorCtrl *ctrl, ModelInstance *actor);
s32 Boss_PatrolOnWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage);
void collision_w29_d_on_alert(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info);
s32 collision_w29_d_check_guard(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info);
void collision_w29_d_on_hit(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w29_d_on_damage(ActorCtrl *ctrl);
void collision_w31_f_init_parts(ActorCtrl *ctrl);
void collision_w31_f_set_track_flag(ActorCtrl *ctrl, s32 track_flag);
s32 collision_w31_f_is_channel_anim_finished(ActorCtrl *ctrl);
s32 collision_w42_d_play_channel_anim_a(ActorCtrl *ctrl);
s32 collision_w42_d_play_channel_anim_b(ActorCtrl *ctrl);
void collision_w31_f_init_ctrl(ActorCtrl *ctrl);
void collision_w31_f_step_update(ActorCtrl *ctrl);
void collision_w31_f_on_hit(ActorCtrl *ctrl);
void collision_w31_f_on_damage(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w31_f_reset_motion_timers(ActorCtrl *ctrl);
s32 collision_w36_b_should_engage_target(ActorCtrl *ctrl);
void collision_w37_a_fall_step(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w37_a_wing_flap_update(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w37_a_free_voice(ActorCtrl *ctrl);
void collision_w37_a_alloc_voice(ActorCtrl *ctrl);
void collision_w37_a_stop_voice(ActorCtrl *ctrl, s32 stop_flag);
void collision_w37_a_set_wings_active(ActorCtrl *ctrl, s32 active);
void collision_w37_a_init_serpent(ActorCtrl *ctrl);
void collision_w39_h_wing_attack(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w39_h_flyer_update(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w41_g_ease_bone_aim(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w42_i_boss_strike(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w46_c_init_boss_part(ActorCtrl *ctrl);
void collision_w46_c_flyer_init(ActorCtrl *ctrl);
void collision_w46_c_flyer_turn_back(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w41_f_flyer_hover_step(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w46_c_flyer_chase(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w47_b_serpent_fall_step(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w47_g_flyer_fall_step(ActorCtrl *ctrl, ModelInstance *actor);
s32 collision_w47_g_steer_from_front_peer(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w47_h_flyer_attack(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w47_h_fall_and_deactivate(ActorCtrl *ctrl, ModelInstance *actor);
s32 collision_w47_h_all_parts_clear(ActorCtrl *ctrl);
void collision_w47_i_boss_init(ActorCtrl *ctrl);
s32 PartSpin_Step(ActorCtrl *ctrl, ModelInstance *actor);
void PartSpin_PlaceOnCircle(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w47_i_part_idle(ActorCtrl *ctrl, ModelInstance *actor);
s32 Actor_TestTaggedBonesHitPlayer(ActorCtrl *slot, s32 mode);
void Actor_FallToFloor(ActorCtrl *ctrl);
void Actor_ClimbToFloor(ActorCtrl *ctrl);
void Collision_TestSegmentCylinder(
        f32 *base, f32 *origin, f32 *dir, f32 radius, f32 height, f32 length);
void Collision_TestRayTriangle(
        f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *origin, f32 *dir, f32 max_distance);
void Collision_TestSphereTriangle(
        f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *centre, f32 radius);
void collision_w31_f_set_sub_mode(ActorCtrl *ctrl, s32 sub_mode);
void Collision_TestCylinderTriangle(
        f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *base, f32 radius, f32 height);
#endif
