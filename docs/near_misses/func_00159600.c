/*
 * func_00159600 (0x159600): near 11 of 82.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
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

void func_00159600(Particle *particle) {
    f32 speed;
    f32 horiz;
    f32 step_x;
    f32 step_z;
    f32 lift;
    f32 pos_x;
    f32 angle;
    f32 size;
    f32 fade;
    f32 shade;

    speed = PARTICLE_WORK(particle, ParticleWorkMotion)->speed;
    horiz = speed * PARTICLE_WORK(particle, ParticleWorkMotion)->cos_pitch;
    step_z = horiz * PARTICLE_WORK(particle, ParticleWorkMotion)->cos_yaw;
    step_x = horiz * PARTICLE_WORK(particle, ParticleWorkMotion)->sin_yaw;
    lift = speed * PARTICLE_WORK(particle, ParticleWorkMotion)->sin_pitch;
    pos_x = particle->pos[0];
    particle->pos[0] = (speed > 0.0f) ? pos_x - step_x : pos_x + step_x;
    particle->pos[1] = (speed > 0.0f) ? particle->pos[1] - lift : particle->pos[1] + lift;
    angle = particle->rot[2] + PARTICLE_WORK(particle, ParticleWorkMotion)->spin;
    particle->rot[2] = angle;
    particle->pos[2] -= step_z;
    PARTICLE_WORK(particle, ParticleWorkMotion)->speed = speed + PARTICLE_WORK(particle, ParticleWorkMotion)->accel;
    angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);
    particle->rot[2] = angle;
    size = particle->scale[2] + (f32)(0x3C - particle->timer) * 0.01f;
    particle->scale[2] = size;
    particle->scale[1] = size;
    particle->scale[0] = size;
    fade = -5.0f;
    if (particle->timer >= 0x1F) {
        fade = 1.0f;
    }
    shade = particle->color[2] + fade;
    particle->color[2] = shade;
    particle->color[1] = shade;
    particle->color[0] = shade;
}
