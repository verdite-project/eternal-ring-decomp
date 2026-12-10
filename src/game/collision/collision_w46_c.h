/* Boss part initialization and flyer AI state helpers (0x00140868 - 0x00140F0F). */
#ifndef ER_COLLISION_COLLISION_W46_C_H
#define ER_COLLISION_COLLISION_W46_C_H

#include "common.h"
#include "actor.h"

void collision_w46_c_init_boss_part(ActorCtrl *ctrl);
void collision_w46_c_flyer_init(ActorCtrl *ctrl);
void collision_w46_c_flyer_turn_back(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w46_c_flyer_chase(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BB8C;
extern f32 D_0035BB90;
extern f32 D_0035BBB4;
#endif
