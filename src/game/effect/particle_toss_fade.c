#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"

void Particle_UpdateFadingToss(Particle *particle) {
    ParticleWorkToss *toss = PARTICLE_WORK(particle, ParticleWorkToss);

    particle->pos[0] -= toss->vel[0];
    particle->pos[1] -= toss->vel[1];
    particle->pos[2] -= toss->vel[2];
    toss->vel[1] -= ((f32)toss->gravity / 1000.0f) * 0.294f;
    particle->scale[0] -= (particle->scale[0] - toss->shrink > 0.0) ? toss->shrink : 0.0f;
    particle->scale[1] -= (particle->scale[1] - toss->shrink > 0.0) ? toss->shrink : 0.0f;
    particle->scale[2] -= (particle->scale[2] - toss->shrink > 0.0) ? toss->shrink : 0.0f;
    Particle_OrientToVelocity(particle);
    Particle_FadeColorInOut(particle);
}
