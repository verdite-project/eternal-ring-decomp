#include "common.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/effect.h"

void Particle_UpdateSpiralRise(Particle *particle) {
    ParticleWorkSpiral *spiral;
    u32 timer;
    f32 scale;

    spiral = PARTICLE_WORK(particle, ParticleWorkSpiral);
    particle->rot[1] += spiral->yaw_vel;
    particle->rot[1] -=
            (particle->rot[1] > PI) ? TWO_PI : ((particle->rot[1] < -PI) ? -TWO_PI : 0.0f);
    spiral->rise += spiral->rise_accel;
    if (particle->timer > (u32)spiral->radius_delay) {
        spiral->radius_vel += spiral->radius_accel;
    }

    spiral->radius += spiral->radius_vel;
    particle->pos[1] += spiral->rise;
    if (spiral->mode & 0xF0) {
        particle->pos[0] = game_camera.pos[0] + (spiral->radius * sinf(particle->rot[1]));
        particle->pos[2] = game_camera.pos[2] + (spiral->radius * cosf(particle->rot[1]));
    } else {
        particle->pos[0] = spiral->center_x + (spiral->radius * sinf(particle->rot[1]));
        particle->pos[2] = spiral->center_z + (spiral->radius * cosf(particle->rot[1]));
    }

    timer = particle->timer;
    particle->color[0] -= particle->color[0] / (f32)timer;
    particle->color[1] -= particle->color[1] / (f32)timer;
    particle->color[2] -= particle->color[2] / (f32)timer;
    switch (spiral->mode & 0xF) {
    case 0:
        if (timer > (u32)spiral->scale_delay) {
            spiral->scale_milli += spiral->scale_step;
        }

        break;
    case 1:
        if (timer < (u32)spiral->scale_delay) {
            spiral->scale_milli += spiral->scale_step;
        }

        break;
    }

    scale = (f32)spiral->scale_milli / 1000.0f;
    particle->scale[2] = scale;
    particle->scale[1] = scale;
    particle->scale[0] = scale;
}
