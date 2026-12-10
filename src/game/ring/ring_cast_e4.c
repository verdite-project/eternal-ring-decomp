/* Ring wave emitter helper. */
#include "common.h"
#include "ring/ring_cast_e.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "actor.h"
#include "game/ring.h"

void ring_cast_e_emit_ring_wave(Spell *spell, s32 angle) {
    f32 unused_pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 ratio;

    ratio = (f32)angle / 180.0f;
    memset(unused_pos, 0, sizeof(unused_pos));
    unused_pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355DA0;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Scale(&scale, &scale, ratio);
    menu_spell_get_palette_color((f32 *)&color, 4, 2.0f);
    Particle_Spawn(0x7D, 0xA, spell->pos, rot, &scale, &color);
}
