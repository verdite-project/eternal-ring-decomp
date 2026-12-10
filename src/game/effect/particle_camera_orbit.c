#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"

void Particle_CircleCamera(Particle *particle) {
    ParticleWorkOrbit *orbit;
    s32 angle_idx;

    orbit = PARTICLE_WORK(particle, ParticleWorkOrbit);
    orbit->spin += orbit->spin_accel;
    orbit->angle += orbit->spin;
    orbit->angle -= (orbit->angle > PI) ? TWO_PI : ((orbit->angle < -PI) ? -TWO_PI : 0.0f);
    angle_idx = (s32)((orbit->angle * 4096.0f) / TWO_PI) & 0xFFF;
    particle->pos[0] = game_camera.pos[0] - orbit->radius * sin_cos_table[angle_idx];
    particle->pos[2] = game_camera.pos[2] - orbit->radius * sin_cos_table[angle_idx + 0x400];
}
