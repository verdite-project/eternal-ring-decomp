#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"

INCLUDE_ASM(func_00163368);

void Particle_FlyDropMove(Particle *particle) {
    particle->pos[0] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[0];
    particle->pos[1] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1];
    particle->pos[2] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[2];
}

void Particle_FlyDropFall(Particle *particle) {
    f32 floor_y;

    floor_y = (f32)PARTICLE_WORK(particle, ParticleWorkFlyDrop)->floor_y;
    particle->pos[0] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[0];
    particle->pos[1] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1];
    particle->pos[2] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[2];
    PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1] -= 0.294f;
    particle->flags &= ~0x10;
    particle->rot[0] *= 0.95f;
    if (floor_y < particle->pos[1]) {
        particle->pos[1] = floor_y;
        PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[0] *= 0.5f;
        PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1] *= -0.25f;
        PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[2] *= 0.5f;
    }

    particle->color[0] =
            (particle->color[0] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[0] >
                    0.0f)
                    ? particle->color[0] -
                              PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[0]
                    : 0.0f;
    particle->color[1] =
            (particle->color[1] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[1] >
                    0.0f)
                    ? particle->color[1] -
                              PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[1]
                    : 0.0f;
    particle->color[2] =
            (particle->color[2] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[2] >
                    0.0f)
                    ? particle->color[2] -
                              PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[2]
                    : 0.0f;
}
