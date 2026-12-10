#ifndef ER_PARTICLE_H
#define ER_PARTICLE_H

#include "common.h"

/* Spawn parameters of the next particle effect, copied into the effect when it spawns. */
typedef struct {
    s32 life;
    s32 fade;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    u32 ctrl;
} ParticleParams;

/* The float spawn parameters that go with ParticleParams. */
typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 color[3];
} ParticleExtra;

/* The parameters the next particle effect spawns with. */
extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;
#endif
