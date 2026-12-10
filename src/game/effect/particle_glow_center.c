#include "common.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "game/effect.h"
#include "game/math.h"

/* Glows drawn as a quad centred on scale[2], scale[3]: pos and rot are its corners. */
void Particle_InitCenteredGlow(Particle *particle) {
    ParticleWorkGlowRise *glow;
    f32 span;

    glow = PARTICLE_WORK(particle, ParticleWorkGlowRise);
    particle->timer = glow->life;
    particle->sub_state = 1;
    particle->flags |= 0x20;
    particle->scale[2] = particle->pos[0];
    particle->scale[3] = particle->pos[1];
    particle->pos[0] -= (f32)((s32)(particle->scale[0] * 128.0f) * 8);
    particle->pos[1] -= (f32)((s32)(particle->scale[0] * 128.0f) * 4);
    Vector_Copy(particle->rot, particle->pos);
    span = (f32)(glow->life - glow->fade_start);
    particle->rot[0] += (f32)((s32)(particle->scale[0] * 128.0f) * 16);
    particle->rot[1] += (f32)((s32)(particle->scale[0] * 128.0f) * 8);
    particle->scale[1] = (particle->scale[1] - particle->scale[0]) / span;
    glow->color_step[0] = (glow->color_step[0] - particle->color[0]) / span;
    glow->color_step[1] = (glow->color_step[1] - particle->color[1]) / span;
    glow->color_step[2] = (glow->color_step[2] - particle->color[2]) / span;
    if (glow->center_x != 0) {
        glow->center_x = (s32)particle->pos[0];
    }
}

void Particle_UpdateCenteredGlow(Particle *particle) {
    ParticleWorkGlowRise *glow;
    s32 size;
    s32 risen;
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

    glow = PARTICLE_WORK(particle, ParticleWorkGlowRise);
    if (glow->center_x != 0) {
        particle->scale[2] =
                (f32)glow->center_x + (32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f) *
                                              16.0f * particle->scale[0];
    }

    size = (s32)(particle->scale[0] * 128.0f);
    risen = glow->risen + glow->rise;
    glow->risen = risen;
    particle->scale[3] -= (f32)(risen * 16);
    particle->pos[0] = particle->scale[2] - (f32)(size * 8);
    particle->pos[1] = particle->scale[3] - (f32)(size * 4);
    particle->rot[0] = particle->pos[0] + (f32)(size * 16);
    particle->rot[1] = particle->pos[1] + (f32)(size * 8);
    particle->scale[0] += particle->scale[1];
    if (!(glow->flags & 1)) {
        if (particle->timer > (u32)glow->fade_start) {
            sum_r = particle->color[0] + glow->color_step[0];
            if (!(sum_r < 255.0f)) {
                clamped = 255.0f;
            } else {
                clamped = sum_r;
            }

            particle->color[0] = clamped;
            sum_g = particle->color[1] + glow->color_step[1];
            if (!(sum_g < 255.0f)) {
                clamped = 255.0f;
            } else {
                clamped = sum_g;
            }

            particle->color[1] = clamped;
            sum_b = particle->color[2] + glow->color_step[2];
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
            if (particle->timer == (u32)glow->fade_start) {
                inv = 1.0f / (f32)glow->fade_start;
                glow->color_step[0] = red * inv;
                glow->color_step[1] = green * inv;
                glow->color_step[2] = blue * inv;
            }

            dif_r = red - glow->color_step[0];
            if (!(dif_r > 0.0f)) {
                floored = 0.0f;
            } else {
                floored = dif_r;
            }

            particle->color[0] = floored;
            dif_g = green - glow->color_step[1];
            if (!(dif_g > 0.0f)) {
                floored = 0.0f;
            } else {
                floored = dif_g;
            }

            particle->color[1] = floored;
            dif_b = blue - glow->color_step[2];
            value = dif_b;
            if (!(dif_b > 0.0f)) {
                value = 0.0f;
            }

            particle->color[2] = value;
        }
    }
}
