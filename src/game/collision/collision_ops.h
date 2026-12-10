/* Sentry scout and colossus entity controllers, attacks, and bone kinematics. */
#ifndef ER_COLLISION_COLLISION_OPS_H
#define ER_COLLISION_COLLISION_OPS_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef void (*SentryMasterFn)(ActorCtrl *master, void *target);
typedef void (*SentryScoutFn)(ActorCtrl *ctrl, void *target);
typedef void (*ColossusActionFn)(ActorCtrl *ctrl, ModelInstance *actor);

void sentry_scout_idle(ActorCtrl *ctrl);
void sentry_scout_attack_a(ActorCtrl *ctrl, ModelInstance *actor);
void sentry_scout_attack_b(ActorCtrl *ctrl);
void sentry_scout_wait(ActorCtrl *ctrl);
void sentry_scout_update(ActorCtrl *ctrl, void *target);
void sentry_scout_on_death(ActorCtrl *ctrl, void *target);
void sentry_scout_set_cooldown(ActorCtrl *ctrl, s32 min_val, s32 max_val);
s32 sentry_scout_cooldown_ready(ActorCtrl *ctrl);
void colossus_idle_sleep(ActorCtrl *ctrl);
void colossus_walk_alert(ActorCtrl *ctrl);
void colossus_patrol_step(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_select_attack(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_hover_track(ActorCtrl *ctrl);
void colossus_update(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_on_push(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_on_wake(ActorCtrl *ctrl);
void colossus_on_death(ActorCtrl *ctrl, ModelInstance *actor);
void colossus_update_bone_fx(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BC2C;
extern f32 D_0035BC28;
extern sceVu0FMATRIX identity_matrix;
extern f32 D_0032FEE0[4];
extern f32 D_0032FEF0[4];
#endif
