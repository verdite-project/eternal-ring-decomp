#include "common.h"
#include "particle.h"
#include "game/effect.h"

/* Kind 31: grow on x and z while the growth on y slows down and turns into a shrink. */
void Particle_UpdateGrowRise(Particle *particle) {
    ParticleWorkGrowRise *grow_rise;

    grow_rise = PARTICLE_WORK(particle, ParticleWorkGrowRise);
    particle->scale[0] += grow_rise->grow;
    particle->scale[2] += grow_rise->grow;
    particle->scale[1] += grow_rise->rise;
    grow_rise->rise -= grow_rise->rise_decay;
}
