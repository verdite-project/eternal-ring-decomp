#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"

INCLUDE_ASM(func_00159C70);

void Particle_InitFlyFade(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    s32 duration;
    f32 span;

    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    duration = particle->duration;
    span = (f32)(duration - particle->fade_start);
    particle->rot[0] = -particle->rot[0];
    particle->timer = duration;
    particle->sub_state = 0;
    particle->pitch_idx = pitch_idx;
    PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[0] - particle->color[0]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[1] - particle->color[1]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[2] - particle->color[2]) /
            span;
    particle->yaw_idx = yaw_idx;
}

INCLUDE_ASM(func_00159F58);
