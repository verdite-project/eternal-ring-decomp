/* Map W30 F guardian patrol, turn-direction, alert dispatch, and attack handlers. */
#ifndef ER_MAP_MAP_W30_F_H
#define ER_MAP_MAP_W30_F_H

#include "common.h"
#include "actor.h"

void map_w30_f_patrol_step(ActorCtrl *ctrl, ModelInstance *actor);
f32 map_w30_f_choose_turn_dir(ActorCtrl *ctrl, ModelInstance *actor);
void map_w30_f_alert_dispatch(ActorCtrl *ctrl);
void map_w30_f_attack_step(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BCDC;
extern f32 D_0035BCE0;
extern f32 D_0035BCE4;
extern f32 D_0035BCE8;
extern f32 D_0035BCEC;

s32 func_00145FE8(ActorCtrl *ctrl, ModelInstance *actor);
#endif
