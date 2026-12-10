#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/effect.h"

void Particle_InitColorFade(Particle *particle) {
    f32 span;

    particle->sub_state = 0;
    particle->timer = particle->duration;
    span = (f32)(particle->duration - particle->fade_start);
    PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0] - particle->color[0]) / span;
    PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1] - particle->color[1]) / span;
    PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2] - particle->color[2]) / span;
}

/* Kind 11: widen, swell and sink as an arch, roll and fade. */
void Particle_UpdateArch(Particle *particle) {
    ParticleWorkArch *arch;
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

    arch = PARTICLE_WORK(particle, ParticleWorkArch);
    particle->rot[1] += arch->roll;
    particle->rot[1] -=
            (particle->rot[1] > PI) ? TWO_PI : ((particle->rot[1] < -PI) ? -TWO_PI : 0.0f);
    if (arch->keep_width == 0) {
        particle->scale[0] = arch->width * ((f32)(particle->duration - particle->timer) /
                                                   (f32)particle->duration);
        particle->scale[2] = arch->width * ((f32)(particle->duration - particle->timer) /
                                                   (f32)particle->duration);
    }

    particle->scale[1] = arch->height * sinf(((f32)particle->timer * PI) / (f32)particle->duration);
    if (particle->timer > (u32)particle->fade_start) {
        sum_r = particle->color[0] + arch->color_step[0];
        if (!(sum_r < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_r;
        }

        particle->color[0] = clamped;
        sum_g = particle->color[1] + arch->color_step[1];
        if (!(sum_g < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_g;
        }

        particle->color[1] = clamped;
        sum_b = particle->color[2] + arch->color_step[2];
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
            arch->color_step[0] = red * inv;
            arch->color_step[1] = green * inv;
            arch->color_step[2] = blue * inv;
        }

        dif_r = red - arch->color_step[0];
        if (!(dif_r > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_r;
        }

        particle->color[0] = floored;
        dif_g = green - arch->color_step[1];
        if (!(dif_g > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_g;
        }

        particle->color[1] = floored;
        dif_b = blue - arch->color_step[2];
        value = dif_b;
        if (!(dif_b > 0.0f)) {
            value = 0.0f;
        }

        particle->color[2] = value;
    }
}
