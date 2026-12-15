#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

/* Kind 12: fly along the direction set at init, or stay behind the player at the distance flown
   so far, and fade. */
void Particle_UpdateFlyDir(Particle *particle) {
    ParticleWorkFlyDir *fly;
    f32 dist;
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

    fly = PARTICLE_WORK(particle, ParticleWorkFlyDir);
    if (fly->flags & 0x10) {
        dist = fly->speed * (f32)(u32)(particle->duration - particle->timer);
        effect_fx_snap_behind_player(particle);
        particle->pos[0] -= fly->dir[0] * dist;
        particle->pos[1] -= fly->dir[1] * dist;
        particle->pos[2] -= fly->dir[2] * dist;
    } else {
        particle->pos[0] -= fly->speed * fly->dir[0];
        particle->pos[1] -= fly->speed * fly->dir[1];
        particle->pos[2] -= fly->speed * fly->dir[2];
    }

    fly->speed += fly->accel;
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

void Particle_UpdateFlyFade(Particle *particle) {
    ParticleWorkVelocity *fly;
    f32 cos_pitch;
    f32 cos_yaw;
    f32 sin_yaw;
    f32 sin_pitch;
    f32 step_x;
    f32 step_z;
    f32 step_y;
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
    /* Carry the horizontal speed in step_x until the z step is ready. */
    step_x = fly->speed * cos_pitch;
    step_z = step_x * cos_yaw;
    step_x *= sin_yaw;
    step_y = fly->speed * sin_pitch;
    particle->pos[0] -= step_x;
    particle->pos[1] -= step_y;
    particle->pos[2] -= step_z;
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
