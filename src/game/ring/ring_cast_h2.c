/* Ring cast glow particle helper (part 2: 0x001A3D00 - 0x001A3DD8). */
#include "common.h"
#include "ring/ring_cast_h.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "actor.h"
#include "game/ring.h"

void ring_cast_h_spawn_glow_a(Spell *spell, f32 color_scale) {
    Vec4 rot_vec;
    Vec4 scale;
    Vec4 color;

    rot_vec = D_00355E60;
    scale = D_00355E70;
    color = effect_color_128_vec4;
    Vector_Copy(rot_vec.vec, spell->rot);
    rot_vec.vec[0] = HALF_PI;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(color.vec, 2, color_scale);
    Particle_Spawn(0x9D, 0xA, spell->pos, rot_vec.vec, scale.vec, color.vec);
}
