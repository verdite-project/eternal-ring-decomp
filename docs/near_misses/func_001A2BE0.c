/*
 * func_001A2BE0 (0x1A2BE0): near 7.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void PillarSpell_SpawnBurst(Spell *spell) {
    f32 at[4]; /* retail clears this vector and never uses it */
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(at, 0, sizeof(at));
    at[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355E20;
    color = D_00355E30;
    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0xF;
    effect_particle_extra.unk_08 = PI / 32;
    effect_particle_extra.unk_04 = PI / 32;
    effect_particle_extra.unk_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 0.5f);
    menu_spell_get_palette_color(color.vec, 0, 0.25f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 15.0f;
    Particle_Spawn(0x8B, 0x12, spell->pos, rot, scale.vec, color.vec);
    effect_particle_params.life = 0x96;
    effect_particle_params.fade = 0x3C;
    effect_particle_extra.unk_08 = PI / 16;
    effect_particle_extra.unk_04 = PI / 16;
    effect_particle_extra.unk_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 0, 1.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 22.5f;
    Particle_Spawn(0x1E, 0x12, spell->pos, rot, scale.vec, color.vec);
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 8, 0.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 21.0f;
    Particle_Spawn(0x8B, 0x12, spell->pos, rot, scale.vec, color.vec);
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 0.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 12.0f;
    Particle_Spawn(0x8B, 0x12, spell->pos, rot, scale.vec, color.vec);
    for (i = 3; i >= 0; i--) {
        effect_particle_params.life = 0x30;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 0x10;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = 20.0f;
        rot[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.6f);
        menu_spell_get_palette_color(color.vec, 4, 0.4f);
        Particle_Spawn(0x29, 0x12, spell->pos, rot, scale.vec, color.vec);
    }
}

void func_001A2BE0(Spell *spell, s32 angle) {
    f32 pos[4];
    f32 from[4];
    Vec4 rot;
    Vec4 scale;
    Vec4 color;
    f32 *spell_pos = spell->pos;
    s32 yaw = (s32)(spell->rot[1] * 4096.0f / (2 * PI)) & 0xFFF;
    f32 dist;

    memset(pos, 0, sizeof(pos));
    angle += yaw;
    pos[3] = 1.0f;
    angle &= 0xFFF;
    memset(from, 0, sizeof(from));
    rot = D_00355E40;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    pos[0] = spell->pos[0] - sin_cos_table[angle] * 512.0f;
    pos[2] = spell->pos[2] - sin_cos_table[angle + 0x400] * 512.0f;
    pos[1] = spell->pos[1] + 32.0f;
    from[3] = 1.0f;
    Vector_Copy(from, spell_pos);
    from[1] -= 768.0f;
    dist = Vec_Distance3D(from, pos);
    effect_particle_extra.unk_00 = dist;
    if (!(dist < 30.0f)) {
        Effect_TurnToward(from, rot.vec, pos, PI);
        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 0x80;
        effect_particle_extra.unk_04 = pos[0];
        effect_particle_extra.unk_08 = pos[1];
        effect_particle_extra.unk_0C = pos[2];
        effect_particle_params.unk_08 = 2;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x64;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_18 = 0;
        scale.vec[1] = 3.0f;
        scale.vec[0] = 3.0f;
        scale.vec[2] = 3.5f;
        menu_spell_get_palette_color(color.vec, 8, 1.0f);
        Particle_Spawn(0xB, 0x32, from, rot.vec, scale.vec, color.vec);
        effect_particle_extra.unk_00 = 0.3125f;
        rot.vec[0] = rot.vec[1] = rot.vec[2] = 0.0f;
        effect_particle_params.life = 0x30;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        menu_spell_get_palette_color(color.vec, 0, 1.5f);
        scale.vec[1] = 0.0f;
        scale.vec[0] = scale.vec[2] = 0.8f;
        Particle_Spawn(0x3A, 0x1F, pos, rot.vec, scale.vec, color.vec);
        effect_particle_params.life = 0x30;
        effect_particle_extra.unk_00 = 0.25f;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        menu_spell_get_palette_color(color.vec, 8, 1.5f);
        scale.vec[1] = 0.0f;
        scale.vec[0] = scale.vec[2] = 0.9f;
        Particle_Spawn(0x3A, 0x1F, pos, rot.vec, scale.vec, color.vec);
        sound_ops_a_play_se_3d(0x1F5, 0x420050, spell_pos, 2560.0f);
    }
}
