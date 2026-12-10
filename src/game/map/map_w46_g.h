/* Sentinel beacon alert/shrink and guardian init step handlers. */
#ifndef ER_MAP_MAP_W46_G_H
#define ER_MAP_MAP_W46_G_H

#include "common.h"
#include "actor.h"

void map_w46_g_beacon_alert_step(ActorCtrl *ctrl);
void map_w46_g_beacon_shrink_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w46_g_guardian_init(ActorCtrl *ctrl);

extern f32 D_0035BCD8;
#endif
