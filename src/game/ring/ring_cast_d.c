/* Ring cast ripple and shockwave ring particle helpers. */
#include "common.h"
#include "ring/ring_cast_d.h"
#include "sdk/string.h"
#include "game/ring.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"

void ring_cast_d_spawn_ripple_rings(f32 *pos) {
    f32 spawn_pos[4];
    f32 vel[4];
    Vec4 scale;
    Vec4 color;

    memset(spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(spawn_pos, pos);
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0xF;
    spawn_pos[1] -= 5.0f;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.75f);
    effect_particle_extra.unk_00 = 2.0f;
    effect_particle_extra.unk_04 = 12.0f;
    effect_particle_extra.unk_08 = 0.0f;
    scale.vec[2] = 1.0f;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 0.0f;
    Particle_Spawn(0x89, 0xB, spawn_pos, vel, scale.vec, color.vec);
    effect_particle_extra.unk_00 = 3.0f;
    effect_particle_extra.unk_04 = 8.0f;
    effect_particle_extra.unk_08 = 0.0f;
    scale.vec[2] = 1.0f;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 0.0f;
    Particle_Spawn(0x89, 0xB, spawn_pos, vel, scale.vec, color.vec);
    effect_particle_extra.unk_00 = 4.0f;
    effect_particle_extra.unk_04 = 6.0f;
    effect_particle_extra.unk_08 = 0.0f;
    scale.vec[2] = 1.0f;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 0.0f;
    Particle_Spawn(0x89, 0xB, spawn_pos, vel, scale.vec, color.vec);
}

void ring_cast_d_spawn_shockwave_rings(f32 *pos) {
    f32 spawn_pos[4];
    f32 vel[4];
    Vec4 scale;
    Vec4 color;

    memset(spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(spawn_pos, pos);
    effect_particle_params.life = 0x1E;
    effect_particle_params.fade = 0xA;
    spawn_pos[1] -= 10.0f;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.75f);
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    scale.vec[1] = 4.0f;
    scale.vec[0] = 0.0f;
    Particle_Spawn(0x29, 0x12, spawn_pos, vel, scale.vec, color.vec);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 12.0f;
    Particle_Spawn(0x29, 0x12, spawn_pos, vel, scale.vec, color.vec);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 24.0f;
    Particle_Spawn(0x29, 0x12, spawn_pos, vel, scale.vec, color.vec);
}
