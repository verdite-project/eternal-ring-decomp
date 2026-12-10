/* Map guardian, map object, and winged creature AI step handlers. */
#ifndef ER_MAP_MAP_W49_E_H
#define ER_MAP_MAP_W49_E_H

#include "common.h"
#include "actor.h"

void map_w49_e_guardian_cast(ActorCtrl *ctrl, ModelInstance *actor);
void map_w49_e_guardian_combo(ActorCtrl *ctrl, ModelInstance *actor);
s32 map_w49_e_mapobj_attack_step(ActorCtrl *ctrl, s32 anim_id, s32 timer);
void map_w49_e_winged_init(ActorCtrl *ctrl);
void map_w49_e_winged_hover(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BDFC;
extern f32 D_0035BE38;
#endif
