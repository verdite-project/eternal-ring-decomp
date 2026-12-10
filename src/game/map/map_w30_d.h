/* Map creature swoop and idle behavior state machine (0x00151800 - 0x00151CFC). */
#ifndef ER_MAP_MAP_W30_D_H
#define ER_MAP_MAP_W30_D_H

#include "common.h"
#include "actor.h"

void map_w30_d_enter(ActorCtrl *ctrl);
void map_w30_d_init(ActorCtrl *ctrl, ModelInstance *init_arg);
void map_w30_d_dive_reset(ActorCtrl *ctrl, ModelInstance *actor);
void map_w30_d_idle_choose(ActorCtrl *ctrl, ModelInstance *actor);
void map_w30_d_swoop_step(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BF94;
extern f32 D_0035BFD4;
extern f32 D_0035BFD8;
#endif
