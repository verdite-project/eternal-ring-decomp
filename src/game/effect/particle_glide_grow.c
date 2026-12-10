#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

void Particle_InitGlide(Particle *particle) {
    ParticleWorkGlide *glide;
    s32 yaw_idx;
    s32 duration;
    f32 base;
    f32 span;

    glide = PARTICLE_WORK(particle, ParticleWorkGlide);
    yaw_idx = (s32)((glide->heading * 4096.0f) / TWO_PI) & 0xFFF;
    duration = particle->duration;
    base = particle->scale[0];
    span = (f32)(duration - particle->fade_start);
    particle->timer = duration;
    particle->scale[3] = 1.0f;
    particle->sub_state = 0;
    glide->grow = (particle->scale[1] - base) / (f32)duration;
    particle->scale[1] = base;
    particle->scale[2] = base;
    glide->color_step[0] = (glide->color_step[0] - particle->color[0]) / span;
    glide->color_step[1] = (glide->color_step[1] - particle->color[1]) / span;
    glide->color_step[2] = (glide->color_step[2] - particle->color[2]) / span;
    particle->yaw_idx = yaw_idx;
}

void Particle_UpdateGlide(Particle *particle) {
    ParticleWorkGlide *glide;
    f32 sin_yaw;
    f32 cos_yaw;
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

    glide = PARTICLE_WORK(particle, ParticleWorkGlide);
    sin_yaw = sin_cos_table[particle->yaw_idx];
    cos_yaw = sin_cos_table[particle->yaw_idx + 0x400];
    particle->pos[0] -= glide->speed * sin_yaw;
    particle->pos[2] -= glide->speed * cos_yaw;
    glide->speed += glide->accel;
    particle->scale[0] += (glide->axis_flags & 2) ? 0.0f : glide->grow;
    particle->scale[1] += (glide->axis_flags & 4) ? 0.0f : glide->grow;
    particle->scale[2] += (glide->axis_flags & 8) ? 0.0f : glide->grow;
    if (!(glide->axis_flags & 1)) {
        if (particle->timer > (u32)particle->fade_start) {
            sum_r = particle->color[0] + glide->color_step[0];
            if (!(sum_r < 255.0f)) {
                clamped = 255.0f;
            } else {
                clamped = sum_r;
            }

            particle->color[0] = clamped;
            sum_g = particle->color[1] + glide->color_step[1];
            if (!(sum_g < 255.0f)) {
                clamped = 255.0f;
            } else {
                clamped = sum_g;
            }

            particle->color[1] = clamped;
            sum_b = particle->color[2] + glide->color_step[2];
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
                glide->color_step[0] = red * inv;
                glide->color_step[1] = green * inv;
                glide->color_step[2] = blue * inv;
            }

            dif_r = red - glide->color_step[0];
            if (!(dif_r > 0.0f)) {
                floored = 0.0f;
            } else {
                floored = dif_r;
            }

            particle->color[0] = floored;
            dif_g = green - glide->color_step[1];
            if (!(dif_g > 0.0f)) {
                floored = 0.0f;
            } else {
                floored = dif_g;
            }

            particle->color[1] = floored;
            dif_b = blue - glide->color_step[2];
            value = dif_b;
            if (!(dif_b > 0.0f)) {
                value = 0.0f;
            }

            particle->color[2] = value;
        }
    }
}
