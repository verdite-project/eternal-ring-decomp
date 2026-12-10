/* Enemy flyer takeoff and ranged attack behavior handlers. */
#ifndef ER_MAP_MAP_W38_H_H
#define ER_MAP_MAP_W38_H_H

#include "common.h"
#include "actor.h"

void map_w38_h_flyer_takeoff(ActorCtrl *ctrl, ModelInstance *target);
void map_w38_h_flyer_spit_attack(ActorCtrl *ctrl, ModelInstance *target);

extern f32 D_0035BD7C;
extern f32 D_0035BD80;
#endif
