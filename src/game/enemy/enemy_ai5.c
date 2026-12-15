/* Particle pool dispatch, update loop, and initial particle behaviors. */
#include "common.h"
#include "core/memory.h"
#include "enemy/enemy_ai.h"
#include "sdk/libvu0.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"

const Vec4 particle_default_color = { { 128.0f, 128.0f, 128.0f, 128.0f } };
const Vec4 particle_default_scale = { { 1.0f, 1.0f, 1.0f, 1.0f } };

void particle_dispatch_init(Particle *particle) {
    D_00330738[particle->type](particle);
}

void particle_update_all(void) {
    s32 remaining;
    Particle *particle;

    remaining = 0x1FF;
    particle = memory_work_buf_primary;
    do {
        remaining -= 1;
        if (particle->active != 0) {
            D_00330830[particle->type](particle);
            particle->timer -= 1;
        }

        particle++;
    } while (remaining >= 0);
}

void particle_init_flash(Particle *particle) {
    Vec4 default_color = particle_default_color;

    particle->timer = 2;
    particle->sub_state = 0;
    Vector_Copy(particle->color, default_color.vec);
}

void particle_update_noop(void) {}

void particle_init_orbit(Particle *particle) {
    ParticleWorkCircleSpot *orbit = PARTICLE_WORK(particle, ParticleWorkCircleSpot);
    s32 angle;

    particle->timer = 0x3C;
    angle = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    orbit->angle = angle;
    orbit->offset[0] = sin_cos_table[angle] * 100.0f;
    orbit->offset[2] = sin_cos_table[angle + 0x400] * 100.0f;
    particle->sub_state = 1;
}

void particle_update_reset_color(Particle *particle) {
    Vec4 default_color = particle_default_color;

    Vector_Copy(particle->color, default_color.vec);
}
