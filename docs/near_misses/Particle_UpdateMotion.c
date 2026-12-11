/*
 * Particle_UpdateMotion (0x159070): near 6 of 70.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"

void Particle_StepTowardGoal(Particle *particle) {
    f32 angle;

    particle->pos[0] +=
            (PARTICLE_WORK(particle, ParticleWorkGoal)->goal[0] - particle->pos[0]) / 30.0f;
    particle->pos[1] +=
            (PARTICLE_WORK(particle, ParticleWorkGoal)->goal[1] - particle->pos[1]) / 30.0f;
    particle->pos[2] +=
            (PARTICLE_WORK(particle, ParticleWorkGoal)->goal[2] - particle->pos[2]) / 30.0f;
    angle = particle->rot[2] + 0.1f;
    particle->rot[2] = angle;
    angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);
    particle->rot[2] = angle;
}

void Particle_InitMotion(Particle *particle) {
    Vec4 default_color = D_00354D70;
    f32 target_scale;

    particle->timer = 0x3C;
    Vector_Copy(particle->color, default_color.vec);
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

void Particle_UpdateMotion(Particle *particle) {
    f32 speed;
    f32 horiz;
    f32 step_x;
    f32 step_z;
    f32 lift;
    f32 angle;
    f32 size;
    f32 fade;
    f32 shade;

    speed = PARTICLE_WORK(particle, ParticleWorkMotion)->speed;
    horiz = speed * PARTICLE_WORK(particle, ParticleWorkMotion)->cos_pitch;
    step_x = horiz * PARTICLE_WORK(particle, ParticleWorkMotion)->sin_yaw;
    step_z = horiz * PARTICLE_WORK(particle, ParticleWorkMotion)->cos_yaw;
    lift = speed * PARTICLE_WORK(particle, ParticleWorkMotion)->sin_pitch;
    angle = particle->rot[2] + PARTICLE_WORK(particle, ParticleWorkMotion)->spin;
    particle->rot[2] = angle;
    particle->pos[0] -= step_x;
    particle->pos[1] -= lift;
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
