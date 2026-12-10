#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/effect.h"

INCLUDE_ASM(func_0015CE60);

void Particle_InitArc(Particle *particle) {
    particle->rot[2] = 0.0f;
    PARTICLE_WORK(particle, ParticleWorkVelocity)->vel[0] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->speed * sinf(particle->rot[1])) *
            cosf(particle->rot[0]);
    PARTICLE_WORK(particle, ParticleWorkVelocity)->vel[1] =
            PARTICLE_WORK(particle, ParticleWorkVelocity)->speed * sinf(particle->rot[0]);
    PARTICLE_WORK(particle, ParticleWorkVelocity)->vel[2] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->speed * cosf(particle->rot[1])) *
            cosf(particle->rot[0]);
    particle->sub_state = 1;
    particle->timer = particle->duration;
}
