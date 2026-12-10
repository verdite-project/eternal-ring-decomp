#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void RingBind_EmitStarBurst(Spell *spell) {
    f32 unused[4]; /* retail builds and never reads an identity vector */
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    s32 i;

    memset(unused, 0, sizeof(unused));
    unused[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = D_00355D80;
    color = effect_color_128_vec4;
    effect_particle_params.life = 8;
    effect_particle_params.fade = 2;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 1.6f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    size.vec[1] = size.vec[2] = 1.0f;
    size.vec[0] = 3.0f;
    for (i = 0; i < 24; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 24.0f + 6.0f;
        rot[2] = PI - (f32)i * TWO_PI / 24.0f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, size.vec, color.vec);
    }

    effect_particle_params.life = 0x18;
    effect_particle_params.fade = 0xC;
    effect_particle_params.unk_0C = 999999;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_00 = 8.0f;
    effect_particle_extra.unk_10 = 0.04f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 4.0f;
    size.vec[0] = size.vec[1] = size.vec[2] = 2.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 192.0f;
    for (i = 0; i < 12; i++) {
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        Particle_Spawn(0x22, 0x20, spell->pos, rot, size.vec, color.vec);
    }

    effect_particle_params.life = 8;
    effect_particle_params.fade = 2;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    size.vec[0] = 0.0f;
    size.vec[1] = 6.0f;
    Particle_Spawn(0x9E, 0xC, spell->pos, rot, size.vec, color.vec);
    sound_ops_a_play_se_3d(0x216, 0x480080, spell->pos, 2560.0f);
}

void RingBind_EmitFinalStarBurst(Spell *spell) {
    f32 unused[4]; /* retail builds and never reads an identity vector */
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    s32 i;

    memset(unused, 0, sizeof(unused));
    unused[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = D_00355D80;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 6;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 1.6f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    size.vec[1] = size.vec[2] = 1.0f;
    size.vec[0] = 3.0f;
    for (i = 0; i < 24; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 24.0f + 6.0f;
        rot[2] = PI - (f32)i * TWO_PI / 24.0f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, size.vec, color.vec);
    }

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 0xC;
    effect_particle_params.unk_0C = 999999;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_00 = 8.0f;
    effect_particle_extra.unk_10 = 0.04f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 4.0f;
    size.vec[0] = size.vec[1] = size.vec[2] = 2.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 192.0f;
    for (i = 0; i < 32; i++) {
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        Particle_Spawn(0x22, 0x20, spell->pos, rot, size.vec, color.vec);
    }

    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 4;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    size.vec[0] = 0.0f;
    size.vec[1] = 6.0f;
    Particle_Spawn(0x9E, 0xC, spell->pos, rot, size.vec, color.vec);
    sound_ops_a_play_se_3d(0x216, 0x480080, spell->pos, 2560.0f);
}

void RingBind_EmitFlankingSparks(Spell *spell) {
    Vec4 pos;
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 yaw;
    s32 angle;

    pos = D_00355FA0;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355BF0;
    yaw = spell->rot[1] + HALF_PI;
    yaw -= (yaw > PI) ? TWO_PI : ((yaw < -PI) ? -TWO_PI : 0.0f);
    angle = (s32)(yaw * 4096.0f / TWO_PI) & 0xFFF;
    Vector_Copy(pos.vec, spell->pos);
    pos.vec[0] -= sin_cos_table[angle] * 384.0f;
    pos.vec[2] -= sin_cos_table[angle + 0x400] * 384.0f;
    effect_particle_params.life = 0x1E;
    effect_particle_params.fade = 5;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_00 = 16.0f;
    effect_particle_extra.unk_04 = -0.005f;
    effect_particle_extra.unk_08 = PI / 30.0f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 192.0f;
    scale.vec[0] = 3.0f;
    scale.vec[1] = 5.0f;
    rot[0] = PI / 32.0f - (f32)rand() * (PI / 16.0f) * (1.0f / 2147483648.0f) + HALF_PI;
    rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    Particle_Spawn(1, 0x14, pos.vec, rot, scale.vec, color.vec);
    scale.vec[0] = 14.0f;
    scale.vec[1] = -0.0002f;
    scale.vec[2] = 2.0f;
    Particle_Spawn(3, 7, pos.vec, rot, scale.vec, color.vec);
    yaw = spell->rot[1] - HALF_PI;
    yaw -= (yaw > PI) ? TWO_PI : ((yaw < -PI) ? -TWO_PI : 0.0f);
    angle = (s32)(yaw * 4096.0f / TWO_PI) & 0xFFF;
    Vector_Copy(pos.vec, spell->pos);
    pos.vec[0] -= sin_cos_table[angle] * 384.0f;
    pos.vec[2] -= sin_cos_table[angle + 0x400] * 384.0f;
    effect_particle_params.life = 0x1E;
    effect_particle_extra.unk_00 = 16.0f;
    effect_particle_params.fade = 5;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = -0.005f;
    effect_particle_extra.unk_08 = PI / 30.0f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 192.0f;
    scale.vec[0] = 3.0f;
    scale.vec[1] = 5.0f;
    rot[0] = PI / 32.0f - (f32)rand() * (PI / 16.0f) * (1.0f / 2147483648.0f) + HALF_PI;
    rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    Particle_Spawn(1, 0x14, pos.vec, rot, scale.vec, color.vec);
    scale.vec[0] = 14.0f;
    scale.vec[1] = -0.0002f;
    scale.vec[2] = 2.0f;
    Particle_Spawn(3, 7, pos.vec, rot, scale.vec, color.vec);
}

void func_001A9DF8(Spell *spell) {
    f32 pos[4];
    s32 idx;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    {
        sceVu0FVECTOR rot = { 0.0f, spell->rot[1], 0.0f, 1.0f };
        Vec4 scale = player_spell_scale_vec4;
        Vec4 color = D_00355F90;

        effect_particle_params.life = 0x12A;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[0] = 0.0f;
        rot[1] = spell->rot[1] + HALF_PI;
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        rot[2] = 0.0f;
        idx = (s32)((rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
        Vector_Copy(pos, spell->pos);
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
        pos[0] -= sin_cos_table[idx] * 384.0f;
        pos[2] -= sin_cos_table[idx + 0x400] * 384.0f;
        Particle_Spawn(0x73, 0xA, pos, rot, scale.vec, color.vec);
        effect_particle_params.life = 0x12A;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[0] = 0.0f;
        rot[1] = spell->rot[1] - HALF_PI;
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        rot[2] = 0.0f;
        idx = (s32)((rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
        Vector_Copy(pos, spell->pos);
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
        pos[0] -= sin_cos_table[idx] * 384.0f;
        pos[2] -= sin_cos_table[idx + 0x400] * 384.0f;
        SPELL_WORK(spell, SpellWorkMove)->active_slot =
                Particle_Spawn(0x73, 0xA, pos, rot, scale.vec, color.vec);
    }
}

void RingBind_EmitSparks(Spell *spell) {
    s32 unused;
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    /* Retail draws rand() % 10 and drops the result. */
    unused = rand() % 10;
    (void)unused;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0xC) {
        for (i = 0; i < 3; i++) {
            effect_particle_params.life = 0x1C;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_04 = effect_particle_extra.unk_08 =
                    effect_particle_extra.unk_0C = 0.0f;
            effect_particle_extra.color[0] = 128.0f;
            effect_particle_extra.color[1] = 124.0f;
            effect_particle_extra.color[2] = 108.0f;
            scale.vec[0] = 0.0f;
            scale.vec[1] = 8.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI + -1.57079637050628662109375;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[2] = 0.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
            Particle_Spawn(0x29, 0x12, spell->pos, rot, scale.vec, color.vec);
        }
    }

    if (spell->timer < 0xD) {
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f + 8.0f;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 144.0f;
        effect_particle_extra.color[2] = 96.0f;
        color.vec[0] = 96.0f;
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
}
