/* Map zone B creature jump, bone-aim, and patrol/attack state handlers. */
#ifndef ER_MAP_MAP_ZONE_B_H
#define ER_MAP_MAP_ZONE_B_H

#include "common.h"
#include "actor.h"

void map_zone_b_on_hit(ActorCtrl *ctrl);
void map_zone_b_on_die(ActorCtrl *ctrl, void *target);
s32 map_zone_b_play_idle_motion(ActorCtrl *ctrl);
void map_zone_b_set_jump_params(ActorCtrl *ctrl, f32 speed, f32 min_dist, s32 use_alt);
void map_zone_b_spawn_jump_fx_a(ActorCtrl *ctrl, ModelInstance *actor, s32 bone_state);
void map_zone_b_aim_head_bones(ActorCtrl *ctrl, ModelInstance *actor);
s32 map_zone_b_dispatch_enter_a(ActorCtrl *ctrl);
void map_zone_b_init_b(ActorCtrl *ctrl);
void map_zone_b_action_idle_b(ActorCtrl *ctrl);
void map_zone_b_action_attack_b(ActorCtrl *ctrl, ModelInstance *actor);
void map_zone_b_action_swoop_b(ActorCtrl *ctrl, ModelInstance *actor);

extern u8 D_0032FF20[];
extern u8 D_0032FF30[];
extern f32 D_0035BC94;
extern f32 D_0035BCD4;
extern f32 D_0035BD10;

void func_00146EF0(ActorCtrl *ctrl);
#endif
