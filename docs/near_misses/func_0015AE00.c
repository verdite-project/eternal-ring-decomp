/*
 * func_0015AE00 (0x15AE00): near 13 of 156.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"
#include "sdk/stdlib.h"

void Particle_UpdateJitterFall(Particle *particle) {
    ParticleWorkFall *fall;
    f32 angle;
    f32 dist;
    f32 speed;
    s32 angle_idx;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;

    fall = PARTICLE_WORK(particle, ParticleWorkFall);
    angle = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
    dist = fall->radius * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f));
    angle_idx = (s32)((angle * 4096.0f) / TWO_PI) & 0xFFF;
    speed = fall->speed + fall->accel;
    particle->pos[0] = fall->center_x - dist * sin_cos_table[angle_idx];
    particle->pos[2] = fall->center_z - dist * sin_cos_table[angle_idx + 0x400];
    particle->pos[1] -= speed;
    fall->speed = speed;
    if (fall->spin != 0) {
        particle->rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    }

    if (particle->pos[1] < (f32)fall->floor_y) {
        particle->timer = 1;

        return;
    }

    scale_x = particle->scale[0] - fall->shrink;
    if (scale_x < 0.0f) {
        particle->timer = 1;

        return;
    }

    scale_y = particle->scale[1] - fall->shrink;
    if (scale_y < 0.0f) {
        particle->timer = 1;

        return;
    }

    scale_z = particle->scale[2] - fall->shrink;
    if (scale_z < 0.0f) {
        particle->timer = 1;

        return;
    }

    particle->scale[0] = scale_x;
    particle->scale[1] = scale_y;
    particle->scale[2] = scale_z;
    particle->timer = 2;
}

void Particle_InitFlyGrow(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    s32 duration;
    f32 base;
    f32 span;

    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    duration = particle->duration;
    base = particle->scale[0];
    span = (f32)(duration - particle->fade_start);
    particle->sub_state = 1;
    particle->pitch_idx = pitch_idx;
    particle->scale[3] = 1.0f;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->grow =
            (particle->scale[1] - base) / (f32)duration;
    particle->scale[1] = base;
    particle->scale[2] = base;
    particle->timer = duration;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[0] - particle->color[0]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[1] - particle->color[1]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[2] - particle->color[2]) /
            span;
    particle->yaw_idx = yaw_idx;
}

void func_0015AE00(Particle *particle) {
    ParticleWorkFlyGrow *fly;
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

    fly = PARTICLE_WORK(particle, ParticleWorkFlyGrow);
    cos_pitch = sin_cos_table[particle->pitch_idx + 0x400];
    cos_yaw = sin_cos_table[particle->yaw_idx + 0x400];
    sin_yaw = sin_cos_table[particle->yaw_idx];
    sin_pitch = sin_cos_table[particle->pitch_idx];
    particle->pos[0] -= fly->speed * cos_pitch * sin_yaw;
    particle->pos[1] -= fly->speed * sin_pitch;
    particle->pos[2] -= fly->speed * cos_pitch * cos_yaw;
    fly->speed += fly->accel;
    particle->rot[2] += fly->roll;
    particle->rot[2] -=
            (particle->rot[2] > PI) ? TWO_PI : ((particle->rot[2] < -PI) ? -TWO_PI : 0.0f);
    particle->scale[0] += (fly->axis_flags & 2) ? 0.0f : fly->grow;
    particle->scale[1] += (fly->axis_flags & 4) ? 0.0f : fly->grow;
    particle->scale[2] += (fly->axis_flags & 8) ? 0.0f : fly->grow;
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
            if ((particle->flags & 0x10) && !(particle->model->render_flags & 1)) {
                particle->flags &= ~0x10;
            }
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

/* Kind 21: as kind 20, with the drawn pitch mirrored. */
void Particle_InitFlyGrowFlipPitch(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    s32 duration;
    f32 base;
    f32 span;

    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    particle->rot[0] = -particle->rot[0];
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    duration = particle->duration;
    base = particle->scale[0];
    span = (f32)(duration - particle->fade_start);
    particle->pitch_idx = pitch_idx;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->grow =
            (particle->scale[1] - base) / (f32)duration;
    particle->scale[1] = base;
    particle->scale[2] = base;
    particle->scale[3] = 1.0f;
    particle->timer = duration;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[0] - particle->color[0]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[1] - particle->color[1]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkFlyGrow)->color_step[2] - particle->color[2]) /
            span;
    particle->sub_state = 0;
    particle->yaw_idx = yaw_idx;
}
