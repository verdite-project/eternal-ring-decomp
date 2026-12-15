#include "common.h"
#include "actor.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"

void Particle_StepColorFade(Particle *particle) {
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

    if (particle->timer > (u32)particle->fade_start) {
        sum_r = particle->color[0] + PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0];
        if (!(sum_r < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_r;
        }

        particle->color[0] = clamped;
        sum_g = particle->color[1] + PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1];
        if (!(sum_g < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_g;
        }

        particle->color[1] = clamped;
        sum_b = particle->color[2] + PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2];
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
            PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0] = red * inv;
            PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1] = green * inv;
            PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2] = blue * inv;
            if ((particle->flags & 0x10) && !(particle->model->render_flags & 1)) {
                particle->flags &= ~0x10;
            }
        }

        dif_r = red - PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0];
        if (!(dif_r > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_r;
        }

        particle->color[0] = floored;
        dif_g = green - PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1];
        if (!(dif_g > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_g;
        }

        particle->color[1] = floored;
        dif_b = blue - PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2];
        value = dif_b;
        if (!(dif_b > 0.0f)) {
            value = 0.0f;
        }

        particle->color[2] = value;
    }
}

void Particle_InitArc(Particle *particle) {
    particle->rot[2] = 0.0f;
    PARTICLE_WORK(particle, ParticleWorkVelocity)->vel[0] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->speed * sinf(particle->rot[1])) *
            cosf(particle->rot[0]);
    PARTICLE_WORK(particle, ParticleWorkVelocity)->vel[1] =
            PARTICLE_WORK(particle, ParticleWorkVelocity)->speed * sinf(particle->rot[0]);
    PARTICLE_WORK(particle, ParticleWorkVelocity)->vel[2] =
            (PARTICLE_WORK(particle, ParticleWorkVelocity)->speed * cosf(particle->rot[1])) *
            cosf(particle->rot[0]);
    particle->sub_state = 1;
    particle->timer = particle->duration;
}

void Particle_UpdateArc(Particle *particle) {
    ParticleWorkVelocity *arc;
    /* Spawn parameters retail sets up and never uses. */
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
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

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = particle_default_scale;
    color = D_00354D90;
    (void)scale;
    (void)color;
    arc = PARTICLE_WORK(particle, ParticleWorkVelocity);
    arc->vel[1] -= 0.294f;
    particle->pos[0] -= arc->vel[0];
    particle->pos[1] -= arc->vel[1];
    particle->pos[2] -= arc->vel[2];
    if (particle->timer > (u32)particle->fade_start) {
        sum_r = particle->color[0] + arc->color_step[0];
        if (!(sum_r < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_r;
        }

        particle->color[0] = clamped;
        sum_g = particle->color[1] + arc->color_step[1];
        if (!(sum_g < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_g;
        }

        particle->color[1] = clamped;
        sum_b = particle->color[2] + arc->color_step[2];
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
            arc->color_step[0] = red * inv;
            arc->color_step[1] = green * inv;
            arc->color_step[2] = blue * inv;
        }

        dif_r = red - arc->color_step[0];
        if (!(dif_r > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_r;
        }

        particle->color[0] = floored;
        dif_g = green - arc->color_step[1];
        if (!(dif_g > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_g;
        }

        particle->color[1] = floored;
        dif_b = blue - arc->color_step[2];
        value = dif_b;
        if (!(dif_b > 0.0f)) {
            value = 0.0f;
        }

        particle->color[2] = value;
    }
}
