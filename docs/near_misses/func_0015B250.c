/*
 * func_0015B250 (0x15B250): near 4 of 250.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"

/* Kinds that spawn a ring of particles of kind spawn_kind facing the camera each frame: the
   growth of the ring radius per frame, the pitch it faces, the radius and the colour change per
   frame. */
typedef struct {
    u8 pad_00[0x58];
    s32 spawn_kind;
    u8 pad_5C[0x14];
    f32 grow;
    f32 pitch;
    u8 pad_78[8];
    f32 radius;
    f32 color_step[3];
} ParticleWorkRingBurst;

extern f32 game_camera_rot[];

INCLUDE_ASM(func_0015B180);

void func_0015B250(Particle *particle) {
    ParticleWorkRingBurst *ring;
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
    scale = D_00354D80;
    color = D_00354D70;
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
    Vector_Copy(particle->rot, game_camera_rot);
    particle->pitch_idx = (s32)((ring->pitch * 4096.0f) / TWO_PI) & 0xFFF;
    particle->yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    particle->rot[0] = -particle->rot[0];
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
        func_00158AD8(ring->spawn_kind, 10, pos, rot, scale.vec, color.vec);
    }
}
