/*
 * func_001A47B0 (0x1A47B0): near 7.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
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

void func_001A47B0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 grow;
    u32 timer;
    f32 a;
    f32 d;

    grow = 1.0f;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355E20;
    color = effect_color_128_vec4;
    timer = spell->timer;
    if (timer >= 150) {
        a = (f32)(180 - timer) * (PI / 2);
        d = 30.0f;
        goto shape;
    }
    if (timer < 61) {
        a = (f32)timer * (PI / 2);
        d = 60.0f;
    shape:
        grow = sinf(a / d);
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = 0.0f;
    a = (f32)(game_frame_counter & 0x1FF) * (2 * PI) * (1.0f / 512.0f);
    rot[1] = PI - a;
    scale.vec[1] *= grow;
    rot[2] = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    Particle_Spawn(0x91, 0xA, spell->pos, rot, scale.vec, color.vec);
    rot[0] = 0.0f;
    rot[1] = (f32)(game_frame_counter & 0x1FF) * (2 * PI) * (1.0f / 512.0f) - PI;
    scale.vec[1] *= grow;
    rot[2] = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    Particle_Spawn(0x92, 0xA, spell->pos, rot, scale.vec, color.vec);
}

void func_001A4A68(Spell *spell, f32 size_a, f32 size_b, f32 alpha) {
    sceVu0FVECTOR pos = { spell->pos[0], size_a, spell->pos[2], 1.0f };
    f32 rot[4];

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    {
        f32 scale[4] = { 5.0f, size_b, 5.0f, 1.0f };
        Vec4 color = effect_color_128_vec4;

        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[0] = 0.0f;
        rot[1] = PI - (f32)(game_frame_counter & 0x1FF) * (2 * PI) / 512.0f;
        rot[2] = 0.0f;
        Vector_Scale(color.vec, color.vec, alpha);
        Particle_Spawn(0x90, 0xA, pos, rot, scale, color.vec);
    }
}

void VortexSpell_SpawnSpark(Spell *spell) {
    f32 pos[4];
    Vec4 rot;
    Vec4 scale;
    Vec4 color;
    s32 angle;
    f32 dist;

    memset(pos, 0, sizeof(pos));
    effect_particle_params.life = 0x1E;
    rot = D_00355E80;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.fade = 5;
    effect_particle_params.ctrl = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 0xC;
    pos[3] = 1.0f;
    angle = (s32)((PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI)) * 4096.0f /
                    (2 * PI)) &
            0xFFF;
    dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 350.0f;
    pos[0] = spell->pos[0] - dist * sin_cos_table[angle];
    pos[1] = spell->pos[1];
    pos[2] = spell->pos[2] - dist * sin_cos_table[angle + 0x400];
    effect_particle_extra.unk_00 = 10.0f;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 6.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_04 = 6.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.5f);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);
    Particle_Spawn(0x25, 0x14, pos, rot.vec, scale.vec, color.vec);
}
