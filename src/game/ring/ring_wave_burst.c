#include "common.h"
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

void Spell_EmitWaveSpark(Spell *spell, s32 elapsed) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 angle;
    f32 t;
    f32 size;
    f32 dist;
    s32 life;

    angle = rand() % 0x1000;
    t = (f32)elapsed / 180.0f;
    dist = t * 350.0f;
    size = t * 10.0f + 3.0f;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(pos, spell->pos);
    rot[1] = 0.0f;
    rot[0] = HALF_PI;
    rot[2] = 0.0f;
    pos[0] -= dist * sin_cos_table[angle];
    pos[2] -= dist * sin_cos_table[angle + 0x400];
    life = elapsed / 6;
    effect_particle_extra.unk_00 = size;
    effect_particle_params.fade = 0xF;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.1f;
    effect_particle_extra.unk_08 = PI / 32.0f;
    effect_particle_params.life = life + 0x1E;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    Particle_Spawn(0x21, 0x14, pos, rot, scale.vec, color.vec);
}
