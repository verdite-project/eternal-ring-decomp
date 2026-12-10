/* Stalker orb helpers and sentry scout initialization (0x00142718 - 0x00142788, 0x00142860 - 0x00142A68). */
#ifndef ER_MAP_MAP_W31_J_H
#define ER_MAP_MAP_W31_J_H

#include "common.h"
#include "particle.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4]; /* 0x10 */
} MapW31JOrbSub;

typedef struct MapW31JOrbEffect {
    u8 pad_00[0x10]; /* 0x00 */
    s32 stop_flag; /* 0x10 */
    u8 pad_14[0x04]; /* 0x14 */
    MapW31JOrbSub *sub; /* 0x18 */
} MapW31JOrbEffect;

typedef void (*MapW31JSentryFn)(ActorCtrl *ctrl);
typedef void (*MapW31JSentryActorFn)(ActorCtrl *ctrl, void *target);

void map_w31_j_stalker_update(ActorCtrl *ctrl, ModelInstance *actor);
void *map_w31_j_stalker_get_chase_fn(void);
void map_w31_j_stalker_update_orb(ActorCtrl *ctrl, ModelInstance *actor);
void map_w31_j_stalker_clear_orb(ActorCtrl *ctrl);
void map_w31_j_sentry_init(ActorCtrl *ctrl);
void map_w31_j_sentry_action(ActorCtrl *ctrl);

extern ParticleParams effect_particle_params;
extern f32 D_0032FEC0[4];
#endif
