#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

void Particle_InitMoveInOut(Particle *particle) {
    ParticleWorkInOut *move;
    s32 angle_idx;
    f32 frames;
    f32 speed;

    move = PARTICLE_WORK(particle, ParticleWorkInOut);
    frames = (f32)particle->duration;
    speed = move->speed / frames;
    particle->timer = particle->duration * 2 + move->hold;
    move->speed = speed;
    angle_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    move->vel[0] = speed * sin_cos_table[angle_idx + 0x400] * sin_cos_table[angle_idx];
    move->vel[1] = speed * sin_cos_table[angle_idx];
    move->vel[2] = speed * sin_cos_table[angle_idx + 0x400] * sin_cos_table[angle_idx + 0x400];
    particle->pos[0] += move->vel[0] * frames;
    particle->pos[1] += move->vel[1] * frames;
    particle->pos[2] += move->vel[2] * frames;
    particle->rot[0] = -particle->rot[0];
    particle->sub_state = 0;
}

void Particle_UpdateMoveInOut(Particle *particle) {
    ParticleWorkInOut *move;

    move = PARTICLE_WORK(particle, ParticleWorkInOut);
    if (particle->timer > (u32)(particle->duration + move->hold)) {
        particle->pos[0] -= move->vel[0];
        particle->pos[1] -= move->vel[1];
        particle->pos[2] -= move->vel[2];
    }

    if (particle->timer < (u32)particle->duration) {
        particle->pos[0] += move->vel[0];
        particle->pos[1] += move->vel[1];
        particle->pos[2] += move->vel[2];
    }
}
