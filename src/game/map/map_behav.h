/* Map creature behavior state machines (beholder, sentry, lurker). */
#ifndef ER_MAP_MAP_BEHAV_H
#define ER_MAP_MAP_BEHAV_H

#include "common.h"
#include "actor.h"

void map_beholder_update_eye(ActorCtrl *ctrl, ModelInstance *actor);
void map_beholder_on_hit(ActorCtrl *ctrl);
void map_beholder_on_extra(ActorCtrl *ctrl);
void map_beholder_set_hover_params(
        ActorCtrl *ctrl, f32 accel_x, f32 lift, f32 accel_y, f32 turn_limit);
void map_beholder_spawn_beam(ActorCtrl *ctrl, ModelInstance *actor, s32 play_sfx);
void map_beholder_set_voice(ActorCtrl *ctrl, s32 slot, f32 volume);
void map_sentry_action_idle(ActorCtrl *ctrl);
void map_sentry_action_turn(ActorCtrl *ctrl, ModelInstance *actor);
void map_sentry_cleanup(ActorCtrl *ctrl, ModelInstance *actor);
void map_sentry_on_hit(ActorCtrl *ctrl);
void map_sentry_on_die(ActorCtrl *ctrl, void *target);
void map_lurker_init(ActorCtrl *ctrl);
void map_lurker_action_idle(ActorCtrl *ctrl);
void map_lurker_action_alert(ActorCtrl *ctrl, ModelInstance *actor);
void map_lurker_action_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_lurker_action_attack(ActorCtrl *ctrl, ModelInstance *actor);
void map_lurker_cleanup(ActorCtrl *ctrl);
void map_lurker_on_hit(ActorCtrl *ctrl);
void map_lurker_on_extra(ActorCtrl *ctrl);
void map_lurker_on_die(ActorCtrl *ctrl, void *target);

extern f32 D_0035BDB8;
extern f32 D_0035BDBC;
extern f32 D_0035BDC0;
extern u8 D_0032FF80[];

void func_0014A500(ActorCtrl *ctrl, ModelInstance *actor);
#endif
