/* Ring cast orb effect spawner (part 5: 0x001A4710 - 0x001A47B0). */
#include "common.h"
#include "ring/ring_cast_h.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "actor.h"
#include "game/ring.h"

void ring_cast_h_spawn_orb_a(Spell *spell, f32 *color) {
    f32 vel[4];
    Vec4 scale;

    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = D_00355EB0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    vel[0] = 0.0f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    Particle_Spawn(0x8F, 0xA, spell->pos, vel, scale.vec, color);
}
