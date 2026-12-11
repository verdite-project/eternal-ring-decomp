/*
 * func_001608F0 (0x1608F0): near 16 of 125.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"

void func_001604C8(Particle *particle) {
    particle->sub_state = 0;
    particle->timer = particle->duration + 30;
    PARTICLE_WORK(particle, ParticleWorkBolt)->pitch = particle->rot[0];
    particle->rot[0] = -particle->rot[0];
    PARTICLE_WORK(particle, ParticleWorkBolt)->segments += 1;
    PARTICLE_WORK(particle, ParticleWorkBolt)->row %= 3;
}

INCLUDE_ASM(func_00160518);
void func_001608F0(Particle *particle) {
    f32 pos[4];
    Vec4 scale;
    f32 color[4];
    f32 spread;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    scale = D_00354DB0;
    memset(color, 0, sizeof(color));
    color[3] = 1.0f;
    spread = particle->scale[2] * 64.0f;
    if ((PARTICLE_WORK(particle, ParticleWorkBolt)->segments & 3) == 0) {
        effect_particle_params.life = 0xC;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 8;
        effect_particle_extra.unk_10 = DEG_TO_RAD(60.0f);
        menu_spell_get_palette_color(
                effect_particle_extra.color, PARTICLE_WORK(particle, ParticleWorkBolt)->mode >> 4, 1.5f);
        menu_spell_get_palette_color(color, PARTICLE_WORK(particle, ParticleWorkBolt)->mode >> 4, 1.0f);
        scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.75f) + 0.75f) * particle->scale[2];
        Vector_Copy(pos, particle->pos);
        pos[0] += spread * 0.5f - spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f));
        pos[1] += spread * 0.5f - spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f));
        pos[2] += spread * 0.5f - spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f));
        func_00158AD8(0x22, 0x10, pos, particle->rot, &scale, color);
    }
}

s32 func_00160AE8(Particle *particle, f32 *target_pos, f32 *rot) {
    ParticleWorkBolt *bolt;
    f32 step_vel[4];
    f32 dist;
    f32 jitter;
    f32 angle_x;
    f32 angle_y;

    bolt = PARTICLE_WORK(particle, ParticleWorkBolt);
    memset(step_vel, 0, sizeof(step_vel));
    step_vel[3] = 1.0f;
    step_vel[0] = bolt->target[0];
    step_vel[1] = bolt->target[1];
    step_vel[2] = bolt->target[2];
    func_00162A40(target_pos, rot, step_vel, PI);
    dist = Vec_Distance3D(step_vel, target_pos);
    if (bolt->speed <= 0.0f) {
        jitter = 0.0f;
    } else {
        jitter = (dist * HALF_PI) / bolt->speed;
    }

    if ((dist < (particle->scale[2] * 50.0f)) ||
            ((bolt->segments > bolt->max_segments) && (bolt->max_segments != 0))) {
        bolt->mode &= 0xF0;

        return 1;
    }

    angle_x = rot[0] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[0] = angle_x;
    angle_x -= (angle_x > PI) ? TWO_PI : ((angle_x < -PI) ? -TWO_PI : 0.0f);
    rot[0] = angle_x;
    angle_y = rot[1] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[1] = angle_y;
    rot[1] = angle_y - ((angle_y > PI) ? TWO_PI : ((angle_y < -PI) ? -TWO_PI : 0.0f));

    return 0;
}

INCLUDE_ASM(func_00160CE0);
