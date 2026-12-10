#include "common.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_001A4270(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355E20;
    color = effect_color_128_vec4;
    effect_particle_params.unk_0C = spell->pos[1];
    effect_particle_params.life = 0x50;
    effect_particle_params.fade = 0xA;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);
    for (i = 0; i < 24; i++) {
        s32 angle;

        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 10.0f + 10.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8) + PI / 4;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        angle = (s32)(rot[1] * 4096.0f / (2 * PI)) & 0xFFF;
        Vector_Copy(pos, spell->pos);
        pos[0] -= sin_cos_table[angle] * 50.0f;
        pos[2] -= sin_cos_table[angle + 0x400] * 50.0f;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 2.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
        effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
        Particle_Spawn(0x59, 0x20, pos, rot, scale.vec, color.vec);
    }

    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 5;
    effect_particle_params.unk_0C = spell->pos[1];
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);
    for (i = 0; i < 12; i++) {
        s32 angle;

        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 12.0f + 12.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8) + PI / 4;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        angle = (s32)(rot[1] * 4096.0f / (2 * PI)) & 0xFFF;
        Vector_Copy(pos, spell->pos);
        pos[0] -= sin_cos_table[angle] * 50.0f;
        pos[2] -= sin_cos_table[angle + 0x400] * 50.0f;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 2.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
        effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
        Particle_Spawn(0x22, 0x20, pos, rot, scale.vec, color.vec);
    }
}
