/*
 * func_00163368 (0x163368): near 16 of 78.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"

void func_00163368(f32 *from, f32 *to) {
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 distance;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00354D80;
    color = D_00354D70;
    distance = Vec_Distance3D(from, to);
    effect_particle_extra.unk_00 = distance;
    if (!(distance < 30.0f)) {
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.fade = 0;
        scale.vec[2] = 0.25f;
        effect_particle_params.unk_18 = 0;
        effect_particle_extra.unk_04 = to[0];
        effect_particle_params.unk_14 = 100;
        scale.vec[1] = 0.5f;
        scale.vec[0] = 0.5f;
        color.vec[2] = 192.0f;
        effect_particle_extra.unk_08 = to[1];
        color.vec[0] = 96.0f;
        effect_particle_extra.unk_0C = to[2];
        color.vec[1] = 96.0f;
        func_00158AD8(0xB, 0x2B, from, rot, scale.vec, color.vec);
    }
}
void func_001634A0(Particle *particle) {
    particle->pos[0] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[0];
    particle->pos[1] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1];
    particle->pos[2] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[2];
}
void func_001634D8(Particle *particle) {
    f32 floor_y;
    f32 sum;
    f32 value;

    floor_y = (f32)PARTICLE_WORK(particle, ParticleWorkFlyDrop)->floor_y;
    particle->pos[0] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[0];
    particle->pos[1] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1];
    particle->pos[2] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[2];
    PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1] -= 0.294f;
    particle->flags &= ~0x10;
    particle->rot[0] *= 0.95f;
    if (floor_y < particle->pos[1]) {
        particle->pos[1] = floor_y;
        PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[0] *= 0.5f;
        PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1] *= -0.25f;
        PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[2] *= 0.5f;
    }

    particle->color[0] = (particle->color[0] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[0] > 0.0f) ? particle->color[0] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[0] : 0.0f;
    particle->color[1] = (particle->color[1] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[1] > 0.0f) ? particle->color[1] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[1] : 0.0f;
    particle->color[2] = (particle->color[2] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[2] > 0.0f) ? particle->color[2] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[2] : 0.0f;
}
