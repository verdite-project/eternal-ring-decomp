/* Stalker orb helpers and sentry scout initialization (0x00142718 - 0x00142788, 0x00142860 - 0x00142A68). */
#ifndef ER_MAP_MAP_W31_J_H
#define ER_MAP_MAP_W31_J_H

#include "common.h"
#include "particle.h"
#include "actor.h"

typedef void (*MapW31JSentryFn)(ActorCtrl *ctrl);
typedef void (*MapW31JSentryActorFn)(ActorCtrl *ctrl, void *target);

void *map_w31_j_stalker_get_chase_fn(void);

extern f32 D_0032FEC0[4];
#endif
