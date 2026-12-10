/* Winged map object vertical flight states and bone visibility helpers. */
#ifndef ER_MAP_MAP_W31_B_H
#define ER_MAP_MAP_W31_B_H

#include "common.h"
#include "actor.h"

typedef void (*MapW31BActionFn)(ActorCtrl *ctrl, ModelInstance *actor);

void map_w31_b_idle_step(ActorCtrl *ctrl);
void map_w31_b_move_forward_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w31_b_rise_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w31_b_descend_step(ActorCtrl *ctrl, ModelInstance *actor);
s32 map_w31_b_select_action(ActorCtrl *ctrl);
void map_w31_b_set_action(ActorCtrl *ctrl, MapW31BActionFn action_fn);
void map_w31_b_set_action_if_changed(ActorCtrl *ctrl, MapW31BActionFn action_fn);
f32 map_w31_b_get_target_height_diff(ActorCtrl *ctrl);
void map_w31_b_approach_step(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BE4C;
extern f32 D_0035BE50;
extern f32 D_0035BE60;
extern f32 D_0035BE68;
extern f32 D_0035BE78;
extern f32 D_0035BE7C;
#endif
