#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

INCLUDE_ASM(func_0015C818);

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

INCLUDE_ASM(func_0015CBF8);
