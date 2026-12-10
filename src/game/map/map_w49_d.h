/* Map lurker spit, stalker init/swim, and guardian init helpers. */
#ifndef ER_MAP_MAP_W49_D_H
#define ER_MAP_MAP_W49_D_H

#include "common.h"
#include "actor.h"

void map_w49_d_lurker_spit(ActorCtrl *ctrl, ModelInstance *actor);
void map_w49_d_stalker_init(ActorCtrl *ctrl);
s32 map_w49_d_stalker_swim_step(ActorCtrl *ctrl, ModelInstance *actor, s32 sync_sub);
void map_w49_d_guardian_init(ActorCtrl *ctrl);

extern f32 D_0035BDD8;
extern f32 D_0035BDDC;
extern f32 D_0035BDE0;
#endif
