#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

void Particle_InitDrop(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;

    PARTICLE_WORK(particle, ParticleWorkDrop)->frames = 0;
    pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    speed = PARTICLE_WORK(particle, ParticleWorkDrop)->speed;
    particle->pitch_idx = pitch_idx;
    particle->yaw_idx = yaw_idx;
    PARTICLE_WORK(particle, ParticleWorkDrop)->vel[0] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    PARTICLE_WORK(particle, ParticleWorkDrop)->vel[1] = 0.0f;
    PARTICLE_WORK(particle, ParticleWorkDrop)->vel[2] =
            speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    particle->sub_state = 1;
}

INCLUDE_ASM(func_0015C0E0);
