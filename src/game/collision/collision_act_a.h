/* Flying/hovering enemy collision-action behaviors (0x0013E678 - 0x0013F067). */
#ifndef ER_COLLISION_COLLISION_ACT_A_H
#define ER_COLLISION_COLLISION_ACT_A_H

#include "common.h"
#include "actor.h"

void collision_act_a_wing_flap_update(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_a_free_voice(ActorCtrl *ctrl);
void collision_act_a_alloc_voice(ActorCtrl *ctrl);
void collision_act_a_sync_spawn_pos(ActorCtrl *ctrl);
s32 collision_act_a_has_active_track(ActorCtrl *ctrl);
void collision_act_a_steer_approach(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_a_attack(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_a_push_recover(ActorCtrl *ctrl);

extern f32 D_0035BB0C;
extern f32 D_0035BB14;
extern f32 D_0035BB18;
extern f32 D_0035BB1C;
extern f32 D_0035BB20;

void func_0013EBA8(ActorCtrl *ctrl, ModelInstance *actor);
#endif
