#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"

void Particle_InitColorFade(Particle *particle) {
    f32 span;

    particle->sub_state = 0;
    particle->timer = particle->duration;
    span = (f32)(particle->duration - particle->fade_start);
    PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0] - particle->color[0]) / span;
    PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1] - particle->color[1]) / span;
    PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2] - particle->color[2]) / span;
}

INCLUDE_ASM(func_001598A8);
