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
#include "game/sound.h"
#include "include_asm.h"

void RingSeal_EmitStarBurst(Spell *spell) {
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
    effect_particle_params.life = 0x10;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 1.6f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    size.vec[1] = size.vec[2] = 1.0f;
    size.vec[0] = 3.0f;
    for (i = 0; i < 40; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 24.0f + 6.0f;
        rot[2] = PI - (f32)i * TWO_PI / 40.0f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, size.vec, color.vec);
    }

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 0x10;
    effect_particle_params.unk_0C = 999999;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_00 = 8.0f;
    effect_particle_extra.unk_10 = 0.04f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 4.0f;
    size.vec[0] = size.vec[1] = size.vec[2] = 2.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 192.0f;
    for (i = 0; i < 24; i++) {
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

void RingSeal_EmitStrikeGlows(Spell *spell, s32 timer) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 dist;
    s32 angle;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = player_spell_scale_vec4;
    color = effect_color_128_vec4;
    dist = (f32)timer * 50.0f;
    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    rot[0] = PI - (f32)(timer % 8) * TWO_PI * 0.125f;
    rot[1] = spell->rot[1] + HALF_PI;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
    rot[2] = 0.0f;
    angle = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
    Vector_Copy(pos, spell->pos);
    pos[0] -= dist * sin_cos_table[angle];
    pos[1] += 32.0f;
    pos[2] -= dist * sin_cos_table[angle + 0x400];
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 2.5f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    Particle_Spawn(0x76, 0xA, pos, rot, scale.vec, color.vec);
    if ((timer & 3) == 0) {
        effect_particle_params.life = 0x10;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        scale.vec[0] = 8.0f;
        scale.vec[1] = 16.0f;
        rot[0] = HALF_PI;
        rot[1] = spell->rot[1];
        rot[2] = 0.0f;
        Particle_Spawn(0x29, 0x12, pos, rot, scale.vec, color.vec);
    }

    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    rot[0] = PI - (f32)(timer % 8) * TWO_PI * 0.125f;
    rot[1] = spell->rot[1] - HALF_PI;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
    rot[2] = 0.0f;
    angle = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
    Vector_Copy(pos, spell->pos);
    pos[0] -= dist * sin_cos_table[angle];
    pos[1] += 32.0f;
    pos[2] -= dist * sin_cos_table[angle + 0x400];
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 2.5f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    Particle_Spawn(0x76, 0xA, pos, rot, scale.vec, color.vec);
    if ((timer & 3) == 0) {
        effect_particle_params.life = 0x10;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        scale.vec[0] = 8.0f;
        scale.vec[1] = 16.0f;
        rot[0] = HALF_PI;
        rot[1] = spell->rot[1];
        rot[2] = 0.0f;
        Particle_Spawn(0x29, 0x12, pos, rot, scale.vec, color.vec);
    }
}

void RingSeal_EmitRestrikeGlows(Spell *spell, s32 timer) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 dist;
    s32 angle;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = player_spell_scale_vec4;
    color = effect_color_128_vec4;
    if (timer >= 0x60) {
        dist = 0.0f;
    } else if (timer >= 0x20 && timer < 0x60) {
        dist = 384.0f * sin_cos_table[(0x60 - timer) << 4];
    } else if (timer >= 8 && timer < 0x20) {
        dist = 384.0f;
    } else {
        dist = (f32)timer * 48.0f;
    }

    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    rot[0] = PI * 0.75f;
    rot[1] = spell->rot[1] + HALF_PI;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
    rot[2] = 0.0f;
    angle = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
    Vector_Copy(pos, spell->pos);
    pos[0] -= dist * sin_cos_table[angle];
    pos[1] += 32.0f;
    pos[2] -= dist * sin_cos_table[angle + 0x400];
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 2.5f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    Particle_Spawn(0x76, 0xA, pos, rot, scale.vec, color.vec);
    rot[1] = spell->rot[1] - HALF_PI;
    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
    angle = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
    Vector_Copy(pos, spell->pos);
    pos[0] -= dist * sin_cos_table[angle];
    pos[1] += 32.0f;
    pos[2] -= dist * sin_cos_table[angle + 0x400];
    Particle_Spawn(0x76, 0xA, pos, rot, scale.vec, color.vec);
}

void RingSeal_EmitSideGlows(Spell *spell, s32 timer) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 fade;

    fade = 1.0f;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = player_spell_scale_vec4;
    color = effect_color_128_vec4;
    if (spell->timer < 0x3D) {
        fade = (f32)timer / 60.0f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = PI * 0.75f;
    rot[1] = spell->rot[1] + HALF_PI;
    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
    rot[2] = 0.0f;
    Vector_Copy(pos, spell->pos);
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 2.5f;
    pos[1] += 32.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    Vector_Scale(color.vec, color.vec, fade);
    Particle_Spawn(0x76, 0xA, pos, rot, scale.vec, color.vec);
    rot[1] = spell->rot[1] - HALF_PI;
    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
    Vector_Copy(pos, spell->pos);
    pos[1] += 32.0f;
    Particle_Spawn(0x76, 0xA, pos, rot, scale.vec, color.vec);
}
