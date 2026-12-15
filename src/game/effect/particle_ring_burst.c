#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "actor.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/math.h"

void Particle_InitRingBurst(Particle *particle) {
    s32 duration;
    f32 base;
    f32 span;

    particle->rot[0] = -particle->rot[0];
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->pitch = particle->rot[0];
    duration = particle->duration;
    particle->timer = duration;
    base = particle->scale[0];
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->grow =
            (particle->scale[1] - base) / (f32)duration;
    span = (f32)(duration - particle->fade_start);
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[0] - particle->color[0]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[1] - particle->color[1]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkRingBurst)->color_step[2] - particle->color[2]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkRingBurst)->radius = base;
    particle->color[2] = 64.0f;
    particle->color[1] = 64.0f;
    particle->color[0] = 64.0f;
    particle->color[3] = 128.0f;
    particle->sub_state = 0;
}

void Particle_UpdateRingBurst(Particle *particle) {
    ParticleWorkRingBurst *ring;
    f32 *size_vec;
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;
    f32 t;
    f32 dist;
    f32 horiz;
    f32 size;
    f32 radius;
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
    color = particle_default_color;
    ring = PARTICLE_WORK(particle, ParticleWorkRingBurst);
    radius = ring->radius + ring->grow;
    ring->radius = radius;
    particle->scale[2] = radius;
    particle->scale[1] = radius;
    particle->scale[0] = radius;
    if (particle->timer > (u32)particle->fade_start) {
        sum_r = particle->color[0] + ring->color_step[0];
        if (!(sum_r < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_r;
        }

        particle->color[0] = clamped;
        sum_g = particle->color[1] + ring->color_step[1];
        if (!(sum_g < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_g;
        }

        particle->color[1] = clamped;
        sum_b = particle->color[2] + ring->color_step[2];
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
            ring->color_step[0] = red * inv;
            ring->color_step[1] = green * inv;
            ring->color_step[2] = blue * inv;
        }

        dif_r = red - ring->color_step[0];
        if (!(dif_r > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_r;
        }

        particle->color[0] = floored;
        dif_g = green - ring->color_step[1];
        if (!(dif_g > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_g;
        }

        particle->color[1] = floored;
        dif_b = blue - ring->color_step[2];
        value = dif_b;
        if (!(dif_b > 0.0f)) {
            value = 0.0f;
        }

        particle->color[2] = value;
    }

    Vector_Copy(particle->rot, game_camera.rot);
    particle->pitch_idx = (s32)((ring->pitch * 4096.0f) / TWO_PI) & 0xFFF;
    particle->yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    particle->rot[0] = -particle->rot[0];
    size_vec = scale.vec;
    for (i = 0; i < 8; i++) {
        effect_particle_params.fade = 0;
        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        Vector_Copy(pos, particle->pos);
        Vector_Copy(rot, particle->rot);
        Vector_Copy(color.vec, particle->color);
        t = (f32)i * 0.125f;
        dist = ring->radius * 16.0f * t;
        horiz = dist * sin_cos_table[particle->pitch_idx + 0x400];
        pos[0] += horiz * sin_cos_table[particle->yaw_idx];
        pos[1] += dist * sin_cos_table[particle->pitch_idx];
        pos[2] += horiz * sin_cos_table[particle->yaw_idx + 0x400];
        size = ring->radius * sqrtf(1.0f - t * t);
        scale.vec[2] = size;
        scale.vec[1] = size;
        scale.vec[0] = size;
        Particle_Spawn(ring->spawn_kind, 10, pos, rot, size_vec, color.vec);
    }
}
