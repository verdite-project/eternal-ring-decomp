#include "common.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"

void ForgeOrb_SpawnLink(f32 *from, f32 *to) {
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 distance;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = particle_default_scale;
    color = particle_default_color;
    distance = Vec_Distance3D(from, to);
    effect_particle_extra.unk_00 = distance;
    if (!(distance < 30.0f)) {
        effect_particle_extra.unk_04 = to[0];
        effect_particle_extra.unk_08 = to[1];
        effect_particle_extra.unk_0C = to[2];
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 100;
        effect_particle_params.unk_18 = 0;
        Particle_SetSpawnControlInline(0);
        scale.vec[1] = 0.5f;
        scale.vec[0] = 0.5f;
        scale.vec[2] = 0.25f;
        color.vec[0] = 96.0f;
        color.vec[1] = 96.0f;
        color.vec[2] = 192.0f;
        Particle_Spawn(0xB, 0x2B, from, rot, scale.vec, color.vec);
    }
}

void Particle_FlyDropMove(Particle *particle) {
    particle->pos[0] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[0];
    particle->pos[1] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[1];
    particle->pos[2] -= PARTICLE_WORK(particle, ParticleWorkFlyDrop)->vel[2];
}

void Particle_FlyDropFall(Particle *particle) {
    f32 floor_y;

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

    particle->color[0] =
            (particle->color[0] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[0] >
                    0.0f)
                    ? particle->color[0] -
                              PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[0]
                    : 0.0f;
    particle->color[1] =
            (particle->color[1] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[1] >
                    0.0f)
                    ? particle->color[1] -
                              PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[1]
                    : 0.0f;
    particle->color[2] =
            (particle->color[2] - PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[2] >
                    0.0f)
                    ? particle->color[2] -
                              PARTICLE_WORK(particle, ParticleWorkFlyDrop)->color_step[2]
                    : 0.0f;
}
