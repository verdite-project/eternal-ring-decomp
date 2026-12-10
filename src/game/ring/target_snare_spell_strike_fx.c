#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void TargetSnareSpell_SpawnRings(Spell *spell) {
    /* retail clears this vector and never uses it */
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 *spell_pos;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355E20;
    color = D_00355E30;
    effect_particle_params.life = 0x5A;
    effect_particle_params.ctrl = 0;
    rot[1] = spell->rot[1];
    spell_pos = spell->pos;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
    rot[0] = rot[2] = 0.0f;
    effect_particle_params.fade = 0xA;
    effect_particle_extra.unk_0C = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_04 = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 10.0f;
    Particle_Spawn(0x94, 0x12, spell_pos, rot, scale.vec, color.vec);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 7.0f;
    Particle_Spawn(0x94, 0x12, spell_pos, rot, scale.vec, color.vec);
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_0C = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_04 = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 5, 1.0f);
    menu_spell_get_palette_color(color.vec, 5, 1.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 9.0f;
    Particle_Spawn(0x23, 0x12, spell_pos, rot, scale.vec, color.vec);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 12.0f;
    Particle_Spawn(0x23, 0x12, spell_pos, rot, scale.vec, color.vec);
}

void func_001A7FD0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    {
        Vec4 scale = effect_scale_one_vec4;
        Vec4 color = D_00355E30;

        Vector_Copy(pos, spell->pos);
        pos[1] -= 64.0f;
        effect_particle_params.life = 0x5A;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        menu_spell_get_palette_color(color.vec, 4, 1.5f);
        scale.vec[0] = 4.0f;
        scale.vec[1] = 10.0f;
        Particle_Spawn(0x29, 0x12, pos, rot, scale.vec, color.vec);
        scale.vec[0] = 4.0f;
        scale.vec[1] = 14.0f;
        pos[1] -= 64.0f;
        Particle_Spawn(0x29, 0x12, pos, rot, scale.vec, color.vec);
        scale.vec[0] = 4.0f;
        scale.vec[1] = 10.0f;
        pos[1] -= 64.0f;
        Particle_Spawn(0x29, 0x12, pos, rot, scale.vec, color.vec);
    }
}

void func_001A81B0(Spell *spell) {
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
    effect_particle_params.ctrl = 0;
    effect_particle_params.unk_0C = spell->pos[1];
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0xA;
    effect_particle_params.unk_08 = 0;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 4;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);
    for (i = 3; i >= 0; i--) {
        s32 angle;

        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 16.0f + 4.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8) + PI / 4;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        angle = (s32)(rot[1] * 4096.0f / (2 * PI)) & 0xFFF;
        Vector_Copy(pos, spell->pos);
        pos[0] -= sin_cos_table[angle] * 50.0f;
        pos[2] -= sin_cos_table[angle + 0x400] * 50.0f;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 5.0f + 3.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
        effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
        Particle_Spawn(0x22, 0x20, pos, rot, scale.vec, color.vec);
    }

    effect_particle_params.life = 0x50;
    effect_particle_params.fade = 0xF;
    effect_particle_params.unk_0C = spell->pos[1];
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    for (i = 0; i < 12; i++) {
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
        Particle_Spawn(0x57, 0x20, pos, rot, scale.vec, color.vec);
    }
}

void TargetSnareSpell_SpawnSpark(Spell *spell) {
    f32 pos[4];
    Vec4 rot;
    Vec4 scale;
    Vec4 color;
    s32 angle;
    f32 dist;

    memset(pos, 0, sizeof(pos));
    effect_particle_params.life = 0x1E;
    rot = D_00355F50;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.fade = 6;
    effect_particle_params.ctrl = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 0xC;
    pos[3] = 1.0f;
    angle = (s32)((PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI)) * 4096.0f /
                    (2 * PI)) &
            0xFFF;
    dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 350.0f;
    pos[0] = spell->pos[0] - dist * sin_cos_table[angle];
    pos[1] = spell->pos[1] - 768.0;
    pos[2] = spell->pos[2] - dist * sin_cos_table[angle + 0x400];
    scale.vec[0] = 2.0f;
    scale.vec[1] = 8.0f;
    effect_particle_extra.unk_00 = 8.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_04 = 2.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 5, 0.5f);
    menu_spell_get_palette_color(color.vec, 5, 1.0f);
    Particle_Spawn(0x25, 0x14, pos, rot.vec, scale.vec, color.vec);
}
