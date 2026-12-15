#ifndef ER_GAME_MAP_OBJECT_H
#define ER_GAME_MAP_OBJECT_H

#include "common.h"
#include "actor.h"
#include "particle.h"

extern f32 D_0032FFE0[];
extern f32 D_0035BECC;
extern f32 D_0035BED8;
extern f32 D_0035BED0;
extern f32 D_0035BEE8;
extern f32 D_0035BEEC;
extern f32 D_0035BEF0;
extern f32 D_0035BEF4;
extern f32 D_0035BF04;
extern f32 D_0035BF08;
extern f32 D_0035BF10;

void mapobj_act_a_spawn_burst(Particle *particle);
s32 mapobj_act_a_steer_toward(Particle *particle, f32 *target_pos, f32 *rot);
void mapobj_act_a_offset_orbit_pos(Particle *particle, ParticleExtra *extra);
void mapobj_act_a_init_fade_on(Particle *particle);
void mapobj_act_a_update_height(Particle *particle);
void mapobj_act_a_init_fade_off(Particle *particle);
void mapobj_act_a_noop(void);
void mapobj_act_b_noop_a(void);
void mapobj_act_b_noop_b(void);
void mapobj_flyer_tilt_wings(ModelInstance *actor, f32 pitch_angle);
s32 MapObject_BlockWeaponDamage(ActorCtrl *ctrl, ModelDamageInfo *damage);
void mapobj_nop_action(void);
s32 mapobj_toggle_attack_anim(s32 anim_id);
s32 mapobj_winged_toggle_shot_anim(s32 anim_id);
void mapobj_winged_update_wings(ModelInstance *actor, f32 tilt);
void mapobj_winged_nop(void);
void Drake_BreathAttack(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_flyer_land_or_recover(ActorCtrl *ctrl);
void mapobj_flyer_swoop_attack(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_flyer_roost_attack(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_flyer_spawn_proj(ActorCtrl *ctrl);
s32 mapobj_flyer_steer_to_goal(ActorCtrl *ctrl, s32 check_anim);
f32 Flyer_GetAnimPhase(ActorCtrl *ctrl, s32 check_anim);
s32 Flyer_ReactToWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage);
s32 mapobj_flyer_check_slot_aggro(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info);
void mapobj_flyer_on_hit(ActorCtrl *ctrl);
void mapobj_flyer_on_die(ActorCtrl *ctrl);
s32 mapobj_flyer_is_idle_state(ActorCtrl *ctrl);
s32 mapobj_flyer_get_alert_level(ActorCtrl *ctrl);
s32 mapobj_flyer_play_anim_a(ActorCtrl *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed);
void mapobj_flyer_set_goal_pos(ActorCtrl *ctrl, f32 pos_x, f32 pos_y, f32 pos_z);
void mapobj_flyer_set_orbit_goal(ActorCtrl *ctrl, f32 angle, f32 height, f32 radius);
void mapobj_flyer_start_death(ActorCtrl *ctrl);
s32 mapobj_flyer_get_variant_idx(ActorCtrl *ctrl);
void mapobj_drake_enter_init(ActorCtrl *ctrl);
void mapobj_drake_init(ActorCtrl *ctrl, void *init_arg);
void mapobj_drake_idle(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_drake_set_aim_target(ActorCtrl *ctrl, f32 y_offset);
void mapobj_drake_emit_breath(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_step_idle_motion(ActorCtrl *ctrl);
void mapobj_step_chase_motion(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_update_primary(ActorCtrl *ctrl, ModelInstance *actor);
ActorStepFn mapobj_register_callbacks(ActorCtrl *ctrl);
void mapobj_trigger_death_fx(ActorCtrl *ctrl);
void mapobj_spawn_bone17_fx(ActorCtrl *ctrl);
s32 mapobj_blend_idle_anim(ActorCtrl *ctrl, s32 timer);
void mapobj_aim_upper_bones(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_winged_hover_rise(ActorCtrl *ctrl);
void mapobj_winged_retreat(ActorCtrl *ctrl);
void mapobj_winged_finish_step(ActorCtrl *ctrl);
void mapobj_winged_turn_and_fly(ActorCtrl *ctrl);
void mapobj_winged_spawn_bone14_fx(ActorCtrl *ctrl);
s32 mapobj_winged_blend_idle(ActorCtrl *ctrl, s32 timer);
void mapobj_winged_update(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_winged_aim_bones(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_winged_on_hit(ActorCtrl *ctrl);
void mapobj_winged_on_damage(ActorCtrl *ctrl, s32 hit_info);
void func_0014C110(ActorCtrl *ctrl, ModelInstance *actor);
void Flyer_Init(ActorCtrl *ctrl);
void WingedFlyer_Init(ActorCtrl *ctrl);
void WingedFlyer_UpdateFx(ActorCtrl *ctrl, ModelInstance *actor);
void Flyer_Update(ActorCtrl *ctrl, ModelInstance *actor);
#endif
