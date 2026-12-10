/* Sentry scout and colossus entity controllers, attacks, and bone kinematics. */
#ifndef ER_COLLISION_COLLISION_OPS_H
#define ER_COLLISION_COLLISION_OPS_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef void (*SentryMasterFn)(ActorCtrl *master, void *target);
typedef void (*SentryScoutFn)(ActorCtrl *ctrl, void *target);
typedef void (*ColossusActionFn)(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BC2C;
extern f32 D_0035BC28;
extern sceVu0FMATRIX identity_matrix;
extern f32 D_0032FEE0[4];
extern f32 D_0032FEF0[4];
#endif
