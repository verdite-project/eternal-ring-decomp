#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/effect.h"

void Particle_InitMotionKeepColor(Particle *particle) {
    f32 target_scale;

    particle->timer = 0x3C;
    PARTICLE_WORK(particle, ParticleWorkMotion)->speed = particle->scale[0];
    PARTICLE_WORK(particle, ParticleWorkMotion)->accel = particle->scale[1];
    PARTICLE_WORK(particle, ParticleWorkMotion)->spin = particle->rot[2];
    PARTICLE_WORK(particle, ParticleWorkMotion)->cos_pitch = cosf(particle->rot[0]);
    PARTICLE_WORK(particle, ParticleWorkMotion)->sin_pitch = sinf(particle->rot[0]);
    PARTICLE_WORK(particle, ParticleWorkMotion)->cos_yaw = cosf(particle->rot[1]);
    PARTICLE_WORK(particle, ParticleWorkMotion)->sin_yaw = sinf(particle->rot[1]);
    target_scale = particle->scale[2];
    particle->scale[1] = target_scale;
    particle->scale[0] = target_scale;
    particle->sub_state = 1;
}

INCLUDE_ASM(func_00159600);
