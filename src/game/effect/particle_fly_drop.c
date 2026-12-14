#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

void Particle_FadeColorInOut(Particle *particle) {
    f32 red;
    f32 green;
    f32 blue;
    f32 inv;

    if (particle->timer > (u32)particle->fade_start) {
        particle->color[0] =
                (particle->color[0] + PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0] <
                        255.0f)
                        ? particle->color[0] +
                                  PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0]
                        : 255.0f;
        particle->color[1] =
                (particle->color[1] + PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1] <
                        255.0f)
                        ? particle->color[1] +
                                  PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1]
                        : 255.0f;
        particle->color[2] =
                (particle->color[2] + PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2] <
                        255.0f)
                        ? particle->color[2] +
                                  PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2]
                        : 255.0f;
    } else {
        red = particle->color[0];
        green = particle->color[1];
        blue = particle->color[2];
        if (particle->timer == (u32)particle->fade_start) {
            inv = 1.0f / (f32)particle->fade_start;
            PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0] = red * inv;
            PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1] = green * inv;
            PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2] = blue * inv;
        }

        particle->color[0] =
                (red - PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0] > 0.0f)
                        ? red - PARTICLE_WORK(particle, ParticleWorkFade)->color_step[0]
                        : 0.0f;
        particle->color[1] =
                (green - PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1] > 0.0f)
                        ? green - PARTICLE_WORK(particle, ParticleWorkFade)->color_step[1]
                        : 0.0f;
        particle->color[2] =
                (blue - PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2] > 0.0f)
                        ? blue - PARTICLE_WORK(particle, ParticleWorkFade)->color_step[2]
                        : 0.0f;
    }
}

void Particle_InitFlyDrop(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;
    f32 span;

    particle->timer = particle->duration + particle->fade_start +
                      PARTICLE_WORK(particle, ParticleWorkFlyDrop)->hold;
    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    speed = PARTICLE_WORK(particle, ParticleWorkFlyDrop)->speed;
    particle->pitch_idx = pitch_idx;
    particle->yaw_idx = yaw_idx;
    PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[0] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1] = speed * sin_cos_table[pitch_idx];
    PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[2] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    particle->rot[0] = -particle->rot[0];
    span = (f32)particle->duration;
    PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[0] =
            (particle->color[0] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[0]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[1] =
            (particle->color[1] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[1]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[2] =
            (particle->color[2] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[2]) /
            span;
    particle->sub_state = 0;
}

void Particle_UpdateFlyDrop(Particle *particle) {
    /* retail calls both steps with jal: the parameter's address, taken here and resolved back
       into a register, keeps gcc from turning them into sibling calls */
    Particle **self = &particle;

    if (particle->timer > (u32)(particle->fade_start + particle->duration)) {
        Particle_FlyDropMove(*self);
    } else if (particle->timer <= (u32)particle->duration) {
        if (particle->timer == (u32)particle->duration) {
            PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[0] /= 3.0f;
            PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1] /= 3.0f;
            PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[2] /= 3.0f;
        }

        Particle_FlyDropFall(particle);
    }
}

void Particle_InitArcBolt(Particle *particle) {
    PARTICLE_WORK(particle, ParticleWorkArcBolt)->base_pitch = particle->rot[0];
    particle->sub_state = 1;
    particle->fade_start++;
    particle->rot[0] = -particle->rot[0];
    particle->timer = particle->duration + 4;
}
