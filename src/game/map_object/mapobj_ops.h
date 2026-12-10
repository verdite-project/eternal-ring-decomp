/* Map object / winged creature AI, wing kinematics, and animation state helpers. */
#ifndef ER_MAP_OBJECT_MAPOBJ_OPS_H
#define ER_MAP_OBJECT_MAPOBJ_OPS_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/math.h"
#include "game/entity.h"

typedef void (*MapObjActionFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*MapObjUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*MapObjHitFn)(ActorCtrl *ctrl);
typedef void (*MapObjDamageFn)(ActorCtrl *ctrl, s32 hit_info);

void mapobj_set_action(ActorCtrl *ctrl, MapObjActionFn action_fn);
void mapobj_set_action_if_changed(ActorCtrl *ctrl, MapObjActionFn action_fn);

extern f32 D_0035BE1C;
extern f32 D_0035BE20;
extern AimLimits D_0032FF90;
extern AimLimits D_0032FFA0;
extern f32 D_0035BE24;
extern f32 D_0035BE28;
extern f32 D_0035BE3C;
extern f32 D_0032FFB0[4];
extern f32 D_0032FFC0[4];
extern f32 D_0032FFD0[4];
extern f32 D_0035BE6C;
extern f32 D_0035BE70;
extern f32 D_0035BE74;
#endif
