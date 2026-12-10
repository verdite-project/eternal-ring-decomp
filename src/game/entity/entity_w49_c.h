/* Entity root-tree nearest peer lookup and controller array initialization. */
#ifndef ER_ENTITY_ENTITY_W49_C_H
#define ER_ENTITY_ENTITY_W49_C_H

#include "common.h"
#include "actor.h"

typedef void (*EntityW49CStepFn)(ActorCtrl *ctrl, ModelInstance *actor);

typedef struct {
    u8 pad_00[0x0A]; /* 0x00 */
    u8 entity_id; /* 0x0A */
} EntityW49CActorData;

extern u8 stage_entity_spawn_flags[][32];
extern EntityW49CStepFn D_00330080[];
extern s32 current_stage_id;
extern s32 D_0035BF1C;

extern void func_001318D8(ActorCtrl *parent, ActorCtrl *child);
extern void func_00131930(ActorCtrl *ctrl, ModelInstance *actor, u16 entity_id);
extern ActorCtrl *entity_find_nearest_peer_node(ActorCtrl *ctrl, ActorCtrl *node, f32 *best_dist);
extern ActorCtrl *entity_act_d_find_first_child(ActorCtrl *parent, ActorCtrl *ctrls, s32 count);
extern s32 entity_w31_d_call_step_handler(ActorCtrl *ctrl, EntityW49CStepFn handler);
ActorCtrl *entity_w49_c_find_nearest_peer(ActorCtrl *ctrl, f32 max_dist);
void entity_w49_c_init_controllers(s32 count, ActorCtrl *ctrls, ModelInstance *actors);
#endif
