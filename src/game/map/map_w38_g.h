/* Hover guardian alert drop and idle step handlers. */
#ifndef ER_MAP_MAP_W38_G_H
#define ER_MAP_MAP_W38_G_H

#include "common.h"
#include "actor.h"

void map_w38_g_hover_guard_drop_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w38_g_hover_guard_idle_step(ActorCtrl *ctrl);

extern s32 pad_buttons_pressed;
extern f32 D_0035BC88;
extern f32 D_0035BC8C;
#endif
