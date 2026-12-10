#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

INCLUDE_ASM(func_00161EA8);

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

INCLUDE_ASM(func_00162108);

void Particle_InitArcBolt(Particle *particle) {
    PARTICLE_WORK(particle, ParticleWorkArcBolt)->base_pitch = particle->rot[0];
    particle->sub_state = 1;
    particle->fade_start++;
    particle->rot[0] = -particle->rot[0];
    particle->timer = particle->duration + 4;
}
