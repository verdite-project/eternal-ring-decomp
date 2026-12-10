#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_001A53E8(f32 *pos) {
    f32 at[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    s32 i;

    memset(at, 0, sizeof(at));
    at[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = D_00355E20;
    color = effect_color_128_vec4;
    effect_particle_params.unk_0C = pos[1];
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0xF;
    rot[3] = 1.0f;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    for (i = 0; i < 12; i++) {
        s32 angle;

        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 10.0f + 16.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8) + PI * 0.375f;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        angle = (s32)(rot[1] * 4096.0f / (2 * PI)) & 0xFFF;
        Vector_Copy(at, pos);
        at[0] -= sin_cos_table[angle] * 160.0f;
        at[2] -= sin_cos_table[angle + 0x400] * 160.0f;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 2.0f;
        scale.vec[2] = size;
        scale.vec[1] = size;
        scale.vec[0] = size;
        effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
        Particle_Spawn(0x57, 0x20, at, rot, scale.vec, color.vec);
    }

    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 0x3C;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 0x10;
    effect_particle_params.fade = 0xF;
    effect_particle_params.unk_0C = pos[1];
    effect_particle_params.unk_08 = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    for (i = 0; i < 24; i++) {
        s32 angle;

        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 8.0f + 12.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8) + PI * 0.375f;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        angle = (s32)(rot[1] * 4096.0f / (2 * PI)) & 0xFFF;
        Vector_Copy(at, pos);
        at[0] -= sin_cos_table[angle] * 224.0f;
        at[2] -= sin_cos_table[angle + 0x400] * 224.0f;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.0f + 1.0f;
        effect_particle_extra.unk_10 = 0.0f;
        scale.vec[1] = size;
        scale.vec[0] = size;
        scale.vec[2] = size * 0.5f;
        Particle_Spawn(0x60, 0x20, at, rot, scale.vec, color.vec);
    }
}

void func_001A58B0(f32 *pos) {
    f32 at[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    s32 angle;
    s32 i;

    memset(at, 0, sizeof(at));
    at[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    effect_particle_params.life = 0x78;
    effect_particle_params.ctrl = 0;
    effect_particle_params.unk_0C = pos[1];
    scale = D_00355E20;
    color = effect_color_128_vec4;
    effect_particle_params.fade = 0x1E;
    rot[3] = 1.0f;
    effect_particle_params.unk_08 = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    for (i = 0; i < 32; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 8.0f + 8.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4) + PI / 8;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        angle = (s32)(rot[1] * 4096.0f / (2 * PI)) & 0xFFF;
        Vector_Copy(at, pos);
        at[0] -= sin_cos_table[angle] * 224.0f;
        at[2] -= sin_cos_table[angle + 0x400] * 224.0f;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.5f + 0.5f;
        effect_particle_extra.unk_10 = 0.0f;
        scale.vec[1] = size;
        scale.vec[0] = size;
        scale.vec[2] = size * 0.5f;
        Particle_Spawn(0x60, 0x20, at, rot, scale.vec, color.vec);
    }
}
