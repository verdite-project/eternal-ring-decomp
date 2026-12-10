/* Wyvern boss target-band dispatch and chase state machine (0x00155BA0 - 0x00156177). */
#ifndef ER_ENEMY_ENEMY_W30_A_H
#define ER_ENEMY_ENEMY_W30_A_H

#include "common.h"
#include "actor.h"

extern void enemy_w37_j_wyvern_sweep_step(ActorCtrl *ctrl);

extern f32 D_0035C0F8;
extern f32 D_0035C114;

s32 enemy_w30_a_dispatch_by_band(ActorCtrl *ctrl, void *mid_handler, void *far_handler);
#endif
