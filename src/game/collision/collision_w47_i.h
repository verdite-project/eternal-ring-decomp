/* Boss entity initialization and part idle behavior (0x0013C510 - 0x0013C657, 0x0013D688 - 0x0013D7A3). */
#ifndef ER_COLLISION_COLLISION_W47_I_H
#define ER_COLLISION_COLLISION_W47_I_H

#include "common.h"
#include "actor.h"

void collision_w47_i_boss_init(ActorCtrl *ctrl);
void collision_w47_i_part_idle(ActorCtrl *ctrl);
void func_0013CE28(ActorCtrl *ctrl, ModelInstance *actor);
s32 func_0013D838(ActorCtrl *ctrl);
#endif
