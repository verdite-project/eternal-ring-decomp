#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void Spell_BlendCycleColor(Spell *spell, f32 *color) {
    f32 from[4];
    f32 to[4];
    f32 blend;
    s32 index;

    blend = (spell->timer % 20) / 20.0f;
    index = (spell->timer % 60) / 20;
    Vector_Copy(from, spell_color_cycle[index].vec);
    Vector_Scale(from, from, blend);
    Vector_Copy(to, spell_color_cycle[index + 1].vec);
    Vector_Scale(to, to, 1.0f - blend);
    Vector_Add(color, from, to);
}

void Spell_EmitSpark(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = D_00356020;
    color = D_00356030;
    rot[3] = 1.0f;
    scale.vec[0] = 0.0f;
    scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f + 8.0f;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[1] = 144.0f;
    effect_particle_extra.unk_10 = 0.0f;
    color.vec[0] = 96.0f;
    effect_particle_extra.color[2] = 96.0f;
    color.vec[1] = 108.0f;
    color.vec[2] = 32.0f;
    Vector_Copy(pos, spell->pos);
    rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    scale.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f + 32.0f;
    pos[0] -= scale.vec[2] * cosf(rot[0]) * sinf(rot[1]);
    pos[1] -= scale.vec[2] * sinf(rot[0]);
    pos[2] -= scale.vec[2] * cosf(rot[0]) * cosf(rot[1]);
    effect_particle_params.life = rand() % 5 + 0xF;
    Particle_Spawn(1, 0x10, pos, rot, scale.vec, color.vec);
}

void Spell_EmitPaletteSpark(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = D_00356020;
    color = D_00356030;
    rot[3] = 1.0f;
    scale.vec[0] = 0.0f;
    scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f + 8.0f;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_10 = 0.0f;
    Vector_Copy(pos, spell->pos);
    rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    scale.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f + 32.0f;
    pos[0] -= scale.vec[2] * cosf(rot[0]) * sinf(rot[1]);
    pos[1] -= scale.vec[2] * sinf(rot[0]);
    pos[2] -= scale.vec[2] * cosf(rot[0]) * cosf(rot[1]);
    effect_particle_params.life = rand() % 5 + 0xF;
    menu_spell_get_palette_color(color.vec, 0xA, 1.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 0xA, 0.0f);
    Particle_Spawn(1, 0x10, pos, rot, scale.vec, color.vec);
}
