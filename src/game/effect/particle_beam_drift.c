#include "common.h"
#include "particle.h"
#include "game/effect.h"

void Particle_UpdateBeamDrift(Particle *particle) {
    ParticleWorkDrift *drift;
    f32 scale;

    drift = PARTICLE_WORK(particle, ParticleWorkDrift);
    particle->color[0] -= particle->color[0] / (f32)particle->timer;
    particle->color[1] -= particle->color[1] / (f32)particle->timer;
    particle->color[2] -= particle->color[2] / (f32)particle->timer;
    particle->color[3] += (particle->color[3] < drift->alpha_max) ? 4.0f : 0.0f;
    drift->vel[0] = drift->vel[0] * 0.99f - D_0034C310[0];
    drift->vel[1] = drift->vel[1] + 0.016f;
    drift->vel[2] = drift->vel[2] * 0.99f - D_0034C310[2];
    particle->pos[0] -= drift->vel[0];
    particle->pos[1] -= drift->vel[1];
    particle->pos[2] -= drift->vel[2];
    scale = particle->scale[0] + drift->grow;
    particle->scale[0] = scale;
    particle->scale[1] = scale;
    particle->scale[2] = scale;
}
