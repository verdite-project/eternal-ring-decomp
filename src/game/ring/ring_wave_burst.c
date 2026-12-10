#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void Spell_EmitWaveRing(Spell *spell, s32 elapsed, f32 scale) {
    f32 unused[4]; /* retail builds and never reads a second identity vector */
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    f32 t;

    t = (f32)elapsed / 180.0f;
    memset(unused, 0, sizeof(unused));
    unused[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = D_00355DA0;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = rot[2] = 0.0f;
    rot[1] = (f32)(game_frame_counter & 0xF) * TWO_PI * 0.0625f;
    size.vec[1] = 18.0f;
    size.vec[0] = size.vec[2] = t * 5.0;
    menu_spell_get_palette_color(color.vec, 4, scale * 0.5f);
    Particle_Spawn(0x7E, 0xA, spell->pos, rot, size.vec, color.vec);
}

INCLUDE_ASM(func_001A04D8);
