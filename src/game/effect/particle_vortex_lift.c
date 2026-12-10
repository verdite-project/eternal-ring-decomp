#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

/* Vortex state 2 (duration indexes the states in D_00330928): spin faster round the centre while
   the radius shrinks and the vortex rises, then hand over to state 3. */
void Particle_LiftVortex(Particle *particle) {
    ParticleWorkVortex *vortex;
    Vec4 center;
    s32 angle_idx;

    vortex = PARTICLE_WORK(particle, ParticleWorkVortex);
    center = D_00354DD0;
    if (vortex->spin < 0.39269909f) {
        vortex->spin += vortex->spin_accel;
    }

    particle->rot[1] += vortex->spin;
    angle_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    vortex->angle_idx = angle_idx;
    particle->pos[0] = center.vec[0] + vortex->radius * sin_cos_table[angle_idx];
    particle->pos[2] = center.vec[2] + vortex->radius * sin_cos_table[angle_idx + 0x400];
    if (particle->timer < 0x80) {
        vortex->radius = vortex->radius * 0.92;
        vortex->rise += vortex->rise_accel;
        particle->pos[1] += vortex->rise;
        if (particle->pos[1] < -140.45f) {
            particle->timer = 2;
        }
    }

    if (particle->timer == 1) {
        particle->duration = 3;
        particle->timer = 2;
    }
}
