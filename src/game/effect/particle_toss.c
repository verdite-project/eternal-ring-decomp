#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

void Particle_InitToss(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;

    particle->timer = particle->duration;
    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    speed = PARTICLE_WORK(particle, ParticleWorkToss)->speed;
    particle->pitch_idx = pitch_idx;
    particle->yaw_idx = yaw_idx;
    PARTICLE_WORK(particle, ParticleWorkToss)->vel[0] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    PARTICLE_WORK(particle, ParticleWorkToss)->vel[1] = speed * sin_cos_table[pitch_idx];
    PARTICLE_WORK(particle, ParticleWorkToss)->vel[2] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    particle->sub_state = 1;
}

void Particle_UpdateToss(Particle *particle) {
    ParticleWorkToss *toss;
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

    toss = PARTICLE_WORK(particle, ParticleWorkToss);
    particle->pos[0] -= toss->vel[0];
    particle->pos[1] -= toss->vel[1];
    particle->pos[2] -= toss->vel[2];
    toss->vel[1] -= ((f32)toss->gravity / 1000.0f) * 0.294f;
    particle->scale[0] -= (particle->scale[0] - toss->shrink > 0.0) ? toss->shrink : 0.0f;
    particle->scale[1] -= (particle->scale[1] - toss->shrink > 0.0) ? toss->shrink : 0.0f;
    particle->scale[2] -= (particle->scale[2] - toss->shrink > 0.0) ? toss->shrink : 0.0f;
    if (particle->timer > (u32)particle->fade_start) {
        sum_r = particle->color[0] + toss->color_step[0];
        if (!(sum_r < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_r;
        }

        particle->color[0] = clamped;
        sum_g = particle->color[1] + toss->color_step[1];
        if (!(sum_g < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_g;
        }

        particle->color[1] = clamped;
        sum_b = particle->color[2] + toss->color_step[2];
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
            toss->color_step[0] = red * inv;
            toss->color_step[1] = green * inv;
            toss->color_step[2] = blue * inv;
        }

        dif_r = red - toss->color_step[0];
        if (!(dif_r > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_r;
        }

        particle->color[0] = floored;
        dif_g = green - toss->color_step[1];
        if (!(dif_g > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_g;
        }

        particle->color[1] = floored;
        dif_b = blue - toss->color_step[2];
        value = dif_b;
        if (!(dif_b > 0.0f)) {
            value = 0.0f;
        }

        particle->color[2] = value;
    }
}

void Particle_InitOrientedToss(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;

    particle->timer = particle->duration;
    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    speed = PARTICLE_WORK(particle, ParticleWorkToss)->speed;
    particle->pitch_idx = pitch_idx;
    particle->yaw_idx = yaw_idx;
    PARTICLE_WORK(particle, ParticleWorkToss)->vel[0] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    PARTICLE_WORK(particle, ParticleWorkToss)->vel[1] = speed * sin_cos_table[pitch_idx];
    PARTICLE_WORK(particle, ParticleWorkToss)->vel[2] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    particle->sub_state = 0;
    if ((PARTICLE_WORK(particle, ParticleWorkToss)->flags & 0x100) == 0) {
        particle->rot[0] += HALF_PI;
    }

    particle->rot[0] = -particle->rot[0];
}
