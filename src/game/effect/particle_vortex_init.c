#include "common.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"

/* Kind 47 (vortex) init: random spawn angles, the rise speed, and a fly-in distance and colour
   from the spell's magic_info_table row. */
void Particle_InitVortex(Particle *particle) {
    ParticleWorkVortex *vortex;

    vortex = PARTICLE_WORK(particle, ParticleWorkVortex);
    particle->timer = 180;
    particle->sub_state = 1;
    particle->rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI + -(PI / 2);
    particle->rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
    particle->rot[3] = 1.0f;
    particle->rot[2] = 0.0f;
    particle->duration = 0;
    vortex->started = 0;
    vortex->rise = 0.0f;
    particle->yaw_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    vortex->angle_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    vortex->rise_accel = (f32)((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.001f) + 0.005);
    vortex->spin = vortex->spin_accel = vortex->radius = 0.0f;
    vortex->dist = (f32)(((f32)(s8)magic_info_table[vortex->magic_id * 0x80 + 1] * 0.2 +
                                 (f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))) *
                         0.5);
    vortex->dist_step = (f32)((f64)-vortex->dist / 60.0);
    menu_spell_get_palette_color(
            particle->color, (s8)magic_info_table[vortex->magic_id * 0x80], 1.0f);
}
