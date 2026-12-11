/*
 * func_00159F58 (0x159F58): near 3 of 104.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

INCLUDE_ASM(func_00159C70);

void Particle_InitFlyFade(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    s32 duration;
    f32 span;

    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    duration = particle->duration;
    span = (f32)(duration - particle->fade_start);
    particle->rot[0] = -particle->rot[0];
    particle->timer = duration;
    particle->sub_state = 0;
    particle->pitch_idx = pitch_idx;
    PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[0] - particle->color[0]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[1] - particle->color[1]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->color_step[2] - particle->color[2]) /
            span;
    particle->yaw_idx = yaw_idx;
}

void func_00159F58(Particle *particle) {
    ParticleWorkVelocity *fly;
    f32 horiz;
    f32 cos_pitch;
    f32 cos_yaw;
    f32 sin_yaw;
    f32 sin_pitch;
    f32 red;
    f32 green;
    f32 blue;
    f32 inv;
    f32 sum_r;
    f32 sum_g;
    f32 sum_b;
    f32 dif_r;
    f32 dif_g;
    f32 dif_b;
    f32 clamped;
    f32 floored;
    f32 value;

    fly = PARTICLE_WORK(particle, ParticleWorkVelocity);
    cos_pitch = sin_cos_table[particle->pitch_idx + 0x400];
    cos_yaw = sin_cos_table[particle->yaw_idx + 0x400];
    sin_yaw = sin_cos_table[particle->yaw_idx];
    sin_pitch = sin_cos_table[particle->pitch_idx];
    horiz = fly->speed * cos_pitch;
    particle->pos[0] -= horiz * sin_yaw;
    particle->pos[1] -= fly->speed * sin_pitch;
    particle->pos[2] -= horiz * cos_yaw;
    if (particle->timer > (u32)particle->fade_start) {
        sum_r = particle->color[0] + fly->color_step[0];
        if (!(sum_r < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_r;
        }

        particle->color[0] = clamped;
        sum_g = particle->color[1] + fly->color_step[1];
        if (!(sum_g < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_g;
        }

        particle->color[1] = clamped;
        sum_b = particle->color[2] + fly->color_step[2];
        if (!(sum_b < 255.0f)) {
            value = 255.0f;
        } else {
            value = sum_b;
        }

        particle->color[2] = value;
    } else {
        red = particle->color[0];
        green = particle->color[1];
        blue = particle->color[2];
        if (particle->timer == (u32)particle->fade_start) {
            inv = 1.0f / (f32)particle->fade_start;
            fly->color_step[0] = red * inv;
            fly->color_step[1] = green * inv;
            fly->color_step[2] = blue * inv;
        }

        dif_r = red - fly->color_step[0];
        if (!(dif_r > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_r;
        }

        particle->color[0] = floored;
        dif_g = green - fly->color_step[1];
        if (!(dif_g > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_g;
        }

        particle->color[1] = floored;
        dif_b = blue - fly->color_step[2];
        value = dif_b;
        if (!(dif_b > 0.0f)) {
            value = 0.0f;
        }

        particle->color[2] = value;
    }
}
