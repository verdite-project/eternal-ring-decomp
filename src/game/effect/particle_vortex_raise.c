#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"

/* Vortex state 0: fly in along the spawn angles for the first frames while rising, then slow the
   rise above -250 and, once it is slow enough, aim at the centre and hand over to state 1. */
void Particle_RaiseVortex(Particle *particle) {
    ParticleWorkVortex *vortex;
    Vec4 center;

    vortex = PARTICLE_WORK(particle, ParticleWorkVortex);
    center = D_00354DD0;
    if (particle->timer > 0x78) {
        particle->pos[0] -= vortex->dist * sin_cos_table[particle->yaw_idx + 0x400] *
                            sin_cos_table[vortex->angle_idx];
        particle->pos[1] -= vortex->dist * sin_cos_table[particle->yaw_idx];
        particle->pos[2] -= vortex->dist * sin_cos_table[particle->yaw_idx + 0x400] *
                            sin_cos_table[vortex->angle_idx + 0x400];
        vortex->dist += vortex->dist_step;
    }

    if (vortex->started == 0) {
        if (particle->timer > 1) {
            vortex->rise += vortex->rise_accel;
        } else {
            vortex->started = 1;
            particle->timer = 2;
        }
    } else if (particle->pos[1] <= -250.0f) {
        particle->timer = 2;
        vortex->rise -= vortex->rise_accel * 3.0f;
        if (vortex->rise <= vortex->rise_accel * 10.0f) {
            particle->duration = 1;
            particle->timer = 0x80;
            item_w44_c_aim_effect_xz(particle, center.vec);
        }
    } else {
        particle->timer = 2;
    }

    particle->pos[1] -= vortex->rise;
}
