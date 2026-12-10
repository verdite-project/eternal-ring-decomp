/* Map creature AI state machines and locomotion helpers. */
#ifndef ER_MAP_MAP_OPS_H
#define ER_MAP_MAP_OPS_H

#include "common.h"
#include "actor.h"

void map_stalker_alloc_voice(ActorCtrl *ctrl);
void map_stalker_action_init(ActorCtrl *ctrl, ModelInstance *actor);
void map_stalker_action_emerge(ActorCtrl *ctrl, ModelInstance *actor);
void map_stalker_action_chase(ActorCtrl *ctrl, ModelInstance *actor);
void map_stalker_action_wait(ActorCtrl *ctrl, ModelInstance *actor);
void map_stalker_cleanup(ActorCtrl *ctrl);
void map_stalker_on_hit(ActorCtrl *ctrl);
void map_stalker_on_die(ActorCtrl *ctrl, s32 param);
void map_stalker_action_submerge(ActorCtrl *ctrl, ModelInstance *actor);
void map_stalker_set_phase(ActorCtrl *ctrl, s8 phase);
s8 map_stalker_get_phase(ActorCtrl *ctrl);
void map_stalker_reset_swim(ActorCtrl *ctrl);
void map_guardian_action_idle(ActorCtrl *ctrl);
void map_guardian_branch_lunge(ActorCtrl *ctrl);
void map_guardian_branch_approach(ActorCtrl *ctrl);
void map_guardian_branch_patrol(ActorCtrl *ctrl);
void map_guardian_branch_guard(ActorCtrl *ctrl);
void map_guardian_action_approach(ActorCtrl *ctrl, ModelInstance *actor);
void map_guardian_action_lunge(ActorCtrl *ctrl, ModelInstance *actor);
void map_guardian_cleanup(ActorCtrl *ctrl);
void map_guardian_on_hit(ActorCtrl *ctrl);
s32 map_guardian_check_transitions(ActorCtrl *ctrl);
void map_guardian_play_idle(ActorCtrl *ctrl);
s32 map_guardian_check_wait(ActorCtrl *ctrl);

extern f32 D_0035BDE4;
extern f32 D_0035BDE8;
extern s16 D_001FFB06[];
extern f32 D_0035BE00;
extern f32 D_0035BE04;
extern f32 D_0035BE08;
extern f32 D_0035BE0C;
extern f32 D_0035BE10;

void func_0014B528(ActorCtrl *ctrl, ModelInstance *actor);
#endif
