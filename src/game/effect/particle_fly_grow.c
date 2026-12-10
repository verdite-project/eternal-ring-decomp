#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"

INCLUDE_ASM(func_0015AB40);

void Particle_InitFlyGrow(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    s32 duration;
    f32 base;
    f32 span;

    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    duration = particle->duration;
    base = particle->scale[0];
    span = (f32)(duration - particle->fade_start);
    particle->sub_state = 1;
    particle->pitch_idx = pitch_idx;
    particle->scale[3] = 1.0f;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->grow =
            (particle->scale[1] - base) / (f32)duration;
    particle->scale[1] = base;
    particle->scale[2] = base;
    particle->timer = duration;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[0] - particle->color[0]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[1] - particle->color[1]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[2] - particle->color[2]) /
            span;
    particle->yaw_idx = yaw_idx;
}

INCLUDE_ASM(func_0015AE00);
INCLUDE_ASM(func_0015B070);
