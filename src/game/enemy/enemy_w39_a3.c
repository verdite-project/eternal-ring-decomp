/* Particle effect scatter step handler (0x0015BA28 - 0x0015BAA3). */
#include "common.h"
#include "particle.h"
#include "game/effect.h"

void enemy_w39_a_step_scatter(Particle *particle) {
    if (PARTICLE_WORK(particle, ParticleWorkScatter)->delay-- > 0) {
        f32 next_scale =
                particle->scale[2] +
                ((PARTICLE_WORK(particle, ParticleWorkScatter)->drag - particle->scale[0]) * 0.5f);

        particle->scale[2] = next_scale;
        particle->scale[1] = next_scale;
        particle->scale[0] = next_scale;

        return;
    }

    if (PARTICLE_WORK(particle, ParticleWorkScatter)->mode != 0) {
        Particle_ScatterBurst(particle);
    } else {
        Particle_ScatterFall(particle);
    }
}
