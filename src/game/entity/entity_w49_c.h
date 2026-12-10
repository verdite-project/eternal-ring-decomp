/* Entity root-tree nearest peer lookup and controller array initialization. */
#ifndef ER_ENTITY_ENTITY_W49_C_H
#define ER_ENTITY_ENTITY_W49_C_H

#include "common.h"
#include "actor.h"

typedef void (*EntityW49CStepFn)(ActorCtrl *ctrl, ModelInstance *actor);

extern u8 stage_entity_spawn_flags[][32];
extern EntityW49CStepFn D_00330080[];
extern s32 current_stage_id;
extern s32 D_0035BF1C;

extern s32 entity_w31_d_call_step_handler(ActorCtrl *ctrl, EntityW49CStepFn handler);
void entity_w49_c_init_controllers(s32 count, ActorCtrl *ctrls, ModelInstance *actors);
#endif
