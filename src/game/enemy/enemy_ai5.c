/* Particle pool dispatch, update loop, and initial particle behaviors. */
#include "common.h"
#include "core/memory.h"
#include "enemy/enemy_ai.h"
#include "math/vu0.h"
#include "sdk/libvu0.h"
#include "game/enemy.h"
#include "game/math.h"

const Vec4 D_00354D70 = { { 128.0f, 128.0f, 128.0f, 128.0f } };

void particle_dispatch_init(ParticleEffect *particle) {
    D_00330738[particle->type](particle);
}

void particle_update_all(void) {
    s32 remaining;
    ParticleEffect *particle;

    remaining = 0x1FF;
    particle = (ParticleEffect *)memory_work_buf_primary;
    do {
        remaining -= 1;
        if (particle->active_id != 0) {
            D_00330830[particle->type](particle);
            particle->timer -= 1;
        }

        particle++;
    } while (remaining >= 0);
}

void particle_init_flash(ParticleEffect *particle) {
    Vec4 default_color = D_00354D70;

    particle->timer = 2;
    particle->sub_state = 0;
    Vector_Copy(particle->color, default_color.vec);
}

void particle_update_noop(void) {}

void particle_init_orbit(ParticleEffect *particle) {
    s32 angle;

    particle->timer = 0x3C;
    angle = (s32)((particle->vel[1] * 4096.0f) / TWO_PI) & 0xFFF;
    particle->angle = angle;
    particle->origin[0] = sin_cos_table[angle] * 100.0f;
    particle->origin[2] = sin_cos_table[angle + 0x400] * 100.0f;
    particle->sub_state = 1;
}

void particle_update_reset_color(ParticleEffect *particle) {
    Vec4 default_color = D_00354D70;

    Vector_Copy(particle->color, default_color.vec);
}
