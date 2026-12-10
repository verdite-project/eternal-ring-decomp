#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/core.h"
#include "game/effect.h"

void Particle_InitScalePulse(Particle *particle) {
    f32 base;

    base = particle->scale[1];
    particle->timer = 2;
    particle->sub_state = 1;
    particle->flags &= effect_particle_params.life | ~1;
    PARTICLE_WORK(particle, ParticleWorkScalePulse)->base = base;
    PARTICLE_WORK(particle, ParticleWorkScalePulse)->amplitude = (particle->scale[0] - base) * 0.5f;
    particle->scale[0] = particle->scale[2] = base;
}

void Particle_UpdateScalePulse(Particle *particle) {
    u32 phase;
    f32 scale;

    particle->timer = 2;
    phase = game_frame_counter % PARTICLE_WORK(particle, ParticleWorkScalePulse)->period;
    scale = PARTICLE_WORK(particle, ParticleWorkScalePulse)->base +
            PARTICLE_WORK(particle, ParticleWorkScalePulse)->amplitude *
                    sinf(((f32)phase /
                                 (f32)PARTICLE_WORK(particle, ParticleWorkScalePulse)->period) *
                            TWO_PI);
    particle->scale[0] = scale;
    particle->scale[2] = scale;
    particle->scale[1] = scale;
}

void func_0015D388(Particle *particle) {
    f32 base;

    base = particle->scale[1];
    particle->timer = 2;
    particle->sub_state = 0;
    particle->flags &= effect_particle_params.life | ~1;
    PARTICLE_WORK(particle, ParticleWorkScalePulse)->base = base;
    PARTICLE_WORK(particle, ParticleWorkScalePulse)->amplitude = (particle->scale[0] - base) * 0.5f;
    particle->scale[0] = particle->scale[2] = base;
}
