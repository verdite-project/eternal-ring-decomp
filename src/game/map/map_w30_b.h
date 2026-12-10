/* Map object creature AI state callbacks and behavior helpers. */
#ifndef ER_MAP_MAP_W30_B_H
#define ER_MAP_MAP_W30_B_H

#include "common.h"
#include "actor.h"

typedef void (*MapW30BActionFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*MapW30BUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*MapW30BHitFn)(ActorCtrl *ctrl);
typedef void (*MapW30BDieFn)(ActorCtrl *ctrl);

void map_w30_b_special_action(ActorCtrl *ctrl, ModelInstance *actor);
void map_w30_b_attack_action(ActorCtrl *ctrl);
#endif
