/* Aerial flyer takeoff and hover/attack dispatch step handlers. */
#ifndef ER_MAP_MAP_W41_H_H
#define ER_MAP_MAP_W41_H_H

#include "common.h"
#include "actor.h"

void map_w41_h_flyer_takeoff(ActorCtrl *ctrl, ModelInstance *actor);
void map_w41_h_flyer_hover(ActorCtrl *ctrl);

extern s32 pad_buttons_pressed;
extern f32 D_0035BEC8;
#endif
