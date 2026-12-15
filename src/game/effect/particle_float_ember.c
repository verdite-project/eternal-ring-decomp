#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"
#include "sdk/stdlib.h"

void Particle_UpdateFloatEmber(Particle *particle) {
    s32 roll;
    s32 phase;
    f32 rise;

    roll = rand();
    phase = (PARTICLE_WORK(particle, ParticleWorkEmber)->phase +
                    ((particle->duration / 4) + (roll % particle->duration))) &
            0xFFF;
    PARTICLE_WORK(particle, ParticleWorkEmber)->phase = phase;
    rise = PARTICLE_WORK(particle, ParticleWorkEmber)->rise;
    particle->pos[0] -= PARTICLE_WORK(particle, ParticleWorkEmber)->sway_x * sin_cos_table[phase];
    particle->pos[1] += rise;
    particle->pos[2] -= PARTICLE_WORK(particle, ParticleWorkEmber)->sway_z * sin_cos_table[phase];
    PARTICLE_WORK(particle, ParticleWorkEmber)->rise = rise + 0.02;
    if (particle->timer >= 180) {
        particle->color[0] = particle->color[1] = particle->color[2] =
                ((f32)(240 - particle->timer) / 60.0f) * 128.0f;
    } else if (particle->timer < 60) {
        particle->color[0] = particle->color[1] = particle->color[2] =
                ((f32)particle->timer / 60.0f) * 128.0f;
    } else {
        particle->color[0] = particle->color[1] = particle->color[2] = 128.0f;
    }
}
