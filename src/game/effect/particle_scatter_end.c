#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"

void Model_NumberParts(ModelInstance *model) {
    Model_NumberPartsInline(model);
}

void Particle_ScatterBurst(Particle *particle) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;
    f32 step;
    f32 dist;
    f32 horiz;
    f32 size;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = particle_default_scale;
    color = particle_default_color;
    particle->rot[0] = -particle->rot[0];
    for (i = 1; i < 5; i++) {
        step = (f32)i;
        dist = step * particle->scale[2] * 24.0f;
        horiz = dist * sin_cos_table[particle->pitch_idx + 0x400];
        pos[0] = particle->pos[0] - (horiz * sin_cos_table[particle->yaw_idx]);
        pos[1] = (particle->pos[1] - (dist * sin_cos_table[particle->pitch_idx])) - 16.0f;
        pos[2] = particle->pos[2] - (horiz * sin_cos_table[particle->yaw_idx + 0x400]);
        effect_particle_params.life = particle->duration;
        effect_particle_params.fade = particle->fade_start;
        effect_particle_params.unk_08 = 0;
        effect_particle_params.unk_0C = PARTICLE_WORK(particle, ParticleWorkScatter)->start_y;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 =
                (step * 1.8f) + ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f);
        size = particle->scale[2] * 0.25 * (f32)(5 - i);
        scale.vec[2] = size;
        scale.vec[1] = size;
        scale.vec[0] = size;
        effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
        effect_particle_extra.color[0] =
                PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[0];
        effect_particle_extra.color[1] =
                PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[1];
        effect_particle_extra.color[2] =
                PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[2];
        Vector_Copy(color.vec, particle->color);
        Vector_Copy(rot, particle->rot);
        rot[0] += (PI / 16.0f) - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f));
        rot[1] += (PI / 6.0f) - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 3.0f));
        Particle_Spawn(0x12, 0x21, pos, rot, &scale, color.vec);
    }

    particle->timer = 1;
}

void Particle_ScatterFall(Particle *particle) {
    f32 floor_y;
    f32 red;
    f32 green;
    f32 blue;
    f32 inv;
    f32 sum;

    floor_y = (f32)PARTICLE_WORK(particle, ParticleWorkScatter)->start_y;
    particle->pos[0] -= PARTICLE_WORK(particle, ParticleWorkScatter)->vel[0];
    particle->pos[1] -= PARTICLE_WORK(particle, ParticleWorkScatter)->vel[1];
    particle->pos[2] -= PARTICLE_WORK(particle, ParticleWorkScatter)->vel[2];
    PARTICLE_WORK(particle, ParticleWorkScatter)->vel[1] -= 0.294f;
    particle->rot[0] *= 0.98f;
    if (floor_y < particle->pos[1]) {
        particle->pos[1] = floor_y;
        PARTICLE_WORK(particle, ParticleWorkScatter)->vel[0] *= 0.5f;
        PARTICLE_WORK(particle, ParticleWorkScatter)->vel[1] *= -0.25f;
        PARTICLE_WORK(particle, ParticleWorkScatter)->vel[2] *= 0.5f;
    }

    if (particle->timer > (u32)particle->fade_start) {
        sum = particle->color[0] + PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[0];
        if (sum < 255.0f) {
            particle->color[0] = sum;
        }

        sum = particle->color[1] + PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[1];
        if (sum < 255.0f) {
            particle->color[1] = sum;
        }

        sum = particle->color[2] + PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[2];
        if (sum < 255.0f) {
            particle->color[2] = sum;
        }
    } else {
        red = particle->color[0];
        green = particle->color[1];
        blue = particle->color[2];
        if (particle->timer == (u32)particle->fade_start) {
            inv = 1.0f / (f32)particle->fade_start;
            PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[0] = red * inv;
            PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[1] = green * inv;
            PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[2] = blue * inv;
        }

        particle->color[0] =
                (red - PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[0] > 0.0f)
                        ? red - PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[0]
                        : 0.0f;
        particle->color[1] =
                (green - PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[1] > 0.0f)
                        ? green - PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[1]
                        : 0.0f;
        particle->color[2] =
                (blue - PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[2] > 0.0f)
                        ? blue - PARTICLE_WORK(particle, ParticleWorkScatter)->color_step[2]
                        : 0.0f;
    }
}
