#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

/* Kind 32: fall, shrink, bounce on the floor and fade, the fade restarting on each bounce. */
void Particle_UpdateBounceFade(Particle *particle) {
    ParticleWorkBounce *bounce;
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

    bounce = PARTICLE_WORK(particle, ParticleWorkBounce);
    particle->pos[0] -= bounce->vel[0];
    particle->pos[1] -= bounce->vel[1];
    particle->pos[2] -= bounce->vel[2];
    bounce->vel[1] -= 0.294f;
    particle->scale[0] -= (particle->scale[0] - bounce->shrink > 0.0) ? bounce->shrink : 0.0f;
    particle->scale[1] -= (particle->scale[1] - bounce->shrink > 0.0) ? bounce->shrink : 0.0f;
    particle->scale[2] -= (particle->scale[2] - bounce->shrink > 0.0) ? bounce->shrink : 0.0f;
    if ((f32)bounce->floor_y < particle->pos[1]) {
        bounce->vel[0] *= 0.5f;
        bounce->vel[1] *= -0.25f;
        bounce->vel[2] *= 0.5f;
        particle->pos[1] = (f32)bounce->floor_y;
        if (bounce->bounces < bounce->max_bounces) {
            particle->timer = particle->fade_start;
            bounce->bounces++;
        }
    } else if (bounce->bounces < bounce->max_bounces) {
        particle->timer = particle->fade_start + 1;
    }

    if (particle->timer > (u32)particle->fade_start) {
        sum_r = particle->color[0] + bounce->color_step[0];
        if (!(sum_r < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_r;
        }

        particle->color[0] = clamped;
        sum_g = particle->color[1] + bounce->color_step[1];
        if (!(sum_g < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_g;
        }

        particle->color[1] = clamped;
        sum_b = particle->color[2] + bounce->color_step[2];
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
            bounce->color_step[0] = red * inv;
            bounce->color_step[1] = green * inv;
            bounce->color_step[2] = blue * inv;
            if ((particle->flags & 0x10) && !(particle->model->render_flags & 1)) {
                particle->flags &= ~0x10;
            }
        }

        dif_r = red - bounce->color_step[0];
        if (!(dif_r > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_r;
        }

        particle->color[0] = floored;
        dif_g = green - bounce->color_step[1];
        if (!(dif_g > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_g;
        }

        particle->color[1] = floored;
        dif_b = blue - bounce->color_step[2];
        value = dif_b;
        if (!(dif_b > 0.0f)) {
            value = 0.0f;
        }

        particle->color[2] = value;
    }
}

void Particle_InitBounce(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;

    particle->timer = particle->duration;
    PARTICLE_WORK(particle, ParticleWorkBounce)->bounces = 0;
    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    speed = PARTICLE_WORK(particle, ParticleWorkBounce)->speed;
    particle->pitch_idx = pitch_idx;
    particle->yaw_idx = yaw_idx;
    PARTICLE_WORK(particle, ParticleWorkBounce)->vel[0] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    PARTICLE_WORK(particle, ParticleWorkBounce)->vel[1] = speed * sin_cos_table[pitch_idx];
    PARTICLE_WORK(particle, ParticleWorkBounce)->vel[2] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    particle->sub_state = 0;
    if ((PARTICLE_WORK(particle, ParticleWorkBounce)->flags & 0x100) == 0) {
        particle->rot[0] += HALF_PI;
    }

    particle->rot[0] = -particle->rot[0];
}

/* Kind 33: fall, shrink, bounce on the floor, face the way it moves and fade. */
void Particle_UpdateBounce(Particle *particle) {
    ParticleWorkBounce *bounce;

    bounce = PARTICLE_WORK(particle, ParticleWorkBounce);
    particle->pos[0] -= bounce->vel[0];
    particle->pos[1] -= bounce->vel[1];
    particle->pos[2] -= bounce->vel[2];
    bounce->vel[1] -= 0.294f;
    particle->scale[0] -= (particle->scale[0] - bounce->shrink > 0.0) ? bounce->shrink : 0.0f;
    particle->scale[1] -= (particle->scale[1] - bounce->shrink > 0.0) ? bounce->shrink : 0.0f;
    particle->scale[2] -= (particle->scale[2] - bounce->shrink > 0.0) ? bounce->shrink : 0.0f;
    if ((f32)bounce->floor_y < particle->pos[1]) {
        bounce->vel[0] *= 0.5f;
        bounce->vel[1] *= -0.25f;
        bounce->vel[2] *= 0.5f;
        particle->pos[1] = (f32)bounce->floor_y;
        if (bounce->bounces < bounce->max_bounces) {
            particle->timer = particle->fade_start;
            bounce->bounces++;
        }
    } else if (bounce->bounces < bounce->max_bounces) {
        particle->timer = particle->fade_start + 1;
    }

    enemy_act_a_orient_from_vel(particle);
    Particle_StepColorFade(particle);
}
