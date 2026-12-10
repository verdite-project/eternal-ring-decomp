/* Winged flyer collision-action wing attack and banking update (0x0013AEA0 - 0x0013B214). */
#ifndef ER_COLLISION_COLLISION_W39_H_H
#define ER_COLLISION_COLLISION_W39_H_H

#include "common.h"
#include "actor.h"

void collision_w39_h_wing_attack(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w39_h_flyer_update(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BA7C;
extern f32 D_0035BA8C;
#endif
