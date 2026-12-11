/*
 * func_0015B180 (0x15B180): near 2 of 51.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"

void func_0015B180(Particle *particle) {
    s32 duration;
    f32 base;
    f32 span;

    particle->rot[0] = -particle->rot[0];
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->pitch = particle->rot[0];
    duration = particle->duration;
    base = particle->scale[0];
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->grow = (particle->scale[1] - base) / (f32)duration;
    span = (f32)(duration - particle->fade_start);
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[0] = (PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[0] - particle->color[0]) / span;
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[1] = (PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[1] - particle->color[1]) / span;
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[2] = (PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[2] - particle->color[2]) / span;
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->radius = base;
    particle->color[2] = 64.0f;
    particle->color[1] = 64.0f;
    particle->color[0] = 64.0f;
    particle->color[3] = 128.0f;
    particle->timer = duration;
    particle->sub_state = 0;
}

INCLUDE_ASM(func_0015B250);
