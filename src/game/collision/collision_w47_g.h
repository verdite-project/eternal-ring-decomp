/* Winged flyer fall and peer steering collision-action helpers (0x0013B2B0 - 0x0013B5AF). */
#ifndef ER_COLLISION_COLLISION_W47_G_H
#define ER_COLLISION_COLLISION_W47_G_H

#include "common.h"
#include "actor.h"

void collision_w47_g_flyer_fall_step(ActorCtrl *ctrl, ModelInstance *actor);
s32 collision_w47_g_steer_from_front_peer(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BA7C;
extern f32 D_0035BA84;

ActorCtrl *func_001313A8(ActorCtrl *ctrl);
#endif
