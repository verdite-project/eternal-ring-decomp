#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"

INCLUDE_ASM(func_0015A2A8);

void Particle_InitSpinGrow(Particle *particle) {
    s32 duration;
    f32 base;
    f32 span;

    duration = particle->duration;
    base = particle->scale[0];
    span = (f32)(duration - particle->fade_start);
    particle->sub_state = 1;
    PARTICLE_WORK(particle, ParticleWorkGrowSpin)->grow =
            (particle->scale[1] - base) / (f32)duration;
    particle->scale[1] = base;
    particle->scale[2] = base;
    particle->color[3] = 128.0f;
    particle->timer = duration;
    PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[0] - particle->color[0]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[1] - particle->color[1]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[2] - particle->color[2]) /
            span;
}

INCLUDE_ASM(func_0015A4F0);
INCLUDE_ASM(func_0015A6E0);
