/* Map zone B creature jump, bone-aim, and patrol/attack state handlers. */
#ifndef ER_MAP_MAP_ZONE_B_H
#define ER_MAP_MAP_ZONE_B_H

#include "common.h"
#include "actor.h"

s32 map_zone_b_play_idle_motion(ActorCtrl *ctrl);
ActorStepFn map_zone_b_dispatch_enter_a(ActorCtrl *ctrl);

extern f32 D_0032FF20[4];
extern f32 D_0032FF30[4];
extern f32 D_0035BC94;
extern f32 D_0035BCD4;
extern f32 D_0035BD10;
#endif
