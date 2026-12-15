#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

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

void Particle_UpdateDrop(Particle *particle) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 floor;

    particle->pos[1] -= PARTICLE_WORK(particle, ParticleWorkDrop)->vel[1];
    PARTICLE_WORK(particle, ParticleWorkDrop)->vel[1] -= 0.294f;
    PARTICLE_WORK(particle, ParticleWorkDrop)->frames++;
    particle->pos[0] -= PARTICLE_WORK(particle, ParticleWorkDrop)->vel[0];
    particle->pos[2] -= PARTICLE_WORK(particle, ParticleWorkDrop)->vel[2];
    if ((f32)PARTICLE_WORK(particle, ParticleWorkDrop)->floor_y < particle->pos[1]) {
        memset(pos, 0, sizeof(pos));
        pos[3] = 1.0f;
        memset(rot, 0, sizeof(rot));
        rot[3] = 1.0f;
        scale = particle_default_scale;
        color = particle_default_color;
        particle->timer = 1;
        floor = (f32)PARTICLE_WORK(particle, ParticleWorkDrop)->floor_y;
        effect_particle_params.unk_08 = floor;
        pos[0] = particle->pos[0];
        pos[2] = particle->pos[2];
        pos[1] = floor;
        particle->pos[1] = floor;
        effect_w29_b_spawn_spell(0x26, pos, particle->rot, 0, 0);
        effect_particle_params.life = rand() % 45 + 45;
        effect_particle_params.fade = 10;
        effect_particle_extra.unk_00 = 6.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 127.0f;
        effect_particle_params.unk_0C = PARTICLE_WORK(particle, ParticleWorkDrop)->floor_y;
        effect_particle_params.ctrl = 0;
        Vector_Copy(scale.vec, particle->scale);
        scale.vec[1] *= 0.5f;
        Vector_Copy(pos, particle->pos);
        pos[1] = pos[1] + scale.vec[1] * 32.0 * 0.5;
        rot[1] = rot[2] = 0.0f;
        rot[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * -0.7853982f + -0.7853982f;
        color.vec[0] = color.vec[1] = color.vec[2] = 96.0f;
        Particle_Spawn(9, 0x1E, pos, rot, scale.vec, color.vec);
    } else {
        particle->timer = 2;
    }

    if (particle->pos[1] < (f32)(PARTICLE_WORK(particle, ParticleWorkDrop)->floor_y - 450)) {
        particle->color[0] +=
                (particle->color[0] < PARTICLE_WORK(particle, ParticleWorkDrop)->glow_color[0] &&
                        particle->color[0] + 0.5f < 255.0f)
                        ? 0.5f
                        : 0.0f;
        particle->color[1] +=
                (particle->color[1] < PARTICLE_WORK(particle, ParticleWorkDrop)->glow_color[1] &&
                        particle->color[1] + 0.5f < 255.0f)
                        ? 0.5f
                        : 0.0f;
        particle->color[2] +=
                (particle->color[2] < PARTICLE_WORK(particle, ParticleWorkDrop)->glow_color[2] &&
                        particle->color[2] + 0.5f < 255.0f)
                        ? 0.5f
                        : 0.0f;
    } else {
        particle->color[0] -= (particle->color[0] > 16.0f) ? 2.0f : 0.0f;
        particle->color[1] -= (particle->color[1] > 16.0f) ? 2.0f : 0.0f;
        particle->color[2] -= (particle->color[2] > 16.0f) ? 2.0f : 0.0f;
    }

    particle->scale[1] += 0.2f;
    particle->scale[0] += 0.05f;
}
