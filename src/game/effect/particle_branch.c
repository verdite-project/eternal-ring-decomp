#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/effect.h"
#include "sdk/stdlib.h"

void Particle_InitChain(Particle *particle) {
    f32 pitch;

    pitch = particle->rot[0];
    particle->timer = effect_particle_params.fade;
    particle->sub_state = 0;
    PARTICLE_WORK(particle, ParticleWorkChain)->turn_max =
            TWO_PI - PARTICLE_WORK(particle, ParticleWorkChain)->turn_min;
    PARTICLE_WORK(particle, ParticleWorkChain)->pitch = pitch;
    particle->rot[0] = -pitch;
}

INCLUDE_ASM(func_0015BAE0);

void Particle_PickChainTurn(Particle *particle, f32 *angles) {
    f32 turn;

    angles[0] = PARTICLE_WORK(particle, ParticleWorkChain)->pitch +
                ((PARTICLE_WORK(particle, ParticleWorkChain)->spread * 0.5f) -
                        (PARTICLE_WORK(particle, ParticleWorkChain)->spread *
                                ((f32)(rand() & 0xFFFF) * 0.000015258789f)));
    angles[0] -= (angles[0] > PI) ? TWO_PI : ((angles[0] < -PI) ? -TWO_PI : 0.0f);
    turn = fabs((f64)(angles[0] - PARTICLE_WORK(particle, ParticleWorkChain)->prev_pitch));
    if (PARTICLE_WORK(particle, ParticleWorkChain)->turn_min < turn &&
            turn < PARTICLE_WORK(particle, ParticleWorkChain)->turn_max) {
        angles[0] = (angles[0] + PARTICLE_WORK(particle, ParticleWorkChain)->prev_pitch) * 0.5f;
    }

    angles[1] = particle->rot[1] + ((PARTICLE_WORK(particle, ParticleWorkChain)->spread * 0.5f) -
                                           (PARTICLE_WORK(particle, ParticleWorkChain)->spread *
                                                   ((f32)(rand() & 0xFFFF) * 0.000015258789f)));
    angles[1] -= (angles[1] > PI) ? TWO_PI : ((angles[1] < -PI) ? -TWO_PI : 0.0f);
    turn = fabs((f64)(angles[1] - PARTICLE_WORK(particle, ParticleWorkChain)->prev_yaw));
    if (PARTICLE_WORK(particle, ParticleWorkChain)->turn_min < turn &&
            turn < PARTICLE_WORK(particle, ParticleWorkChain)->turn_max) {
        angles[1] = (angles[1] + PARTICLE_WORK(particle, ParticleWorkChain)->prev_yaw) * 0.5f;
    }
}
