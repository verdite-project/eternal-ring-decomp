/*
 * func_001B19F0 (0x1B19F0): near 2.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/enemy.h"
#include "game/ring.h"
#include "game/sound.h"
#include "include_asm.h"

void func_001B19F0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[0] = rot[1] = 0.0f;
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    effect_particle_params.life = 0x28;
    effect_particle_extra.unk_00 = 2.0f;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl = 0;
    scale.vec[1] = 1.0f;
    scale.vec[2] = 1.0f;
    scale.vec[3] = 1.0f;
    scale.vec[0] = 1.0f;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.color[1] = effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[2] = 48.0f;
    color.vec[1] = color.vec[0] = 64.0f;
    color.vec[2] = 24.0f;
    for (i = 0; i < 16; i++) {
        rot[2] = (f32)i * TWO_PI / 16.0f;
        Particle_Spawn(0xC, 0xC, spell->pos, rot, scale.vec, color.vec);
    }

    sound_ops_a_play_se_3d(0x1FB, 0x3C006C, spell->pos, 2560.0f);
    spell->state = 1;
    spell->timer = 0xC9;
}

void func_001B1BC0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (func_0017C738(spell, 2, 1.0f) != 0 || spell->timer == 1) {
        spell->timer = 0x3D;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x200, 0x430050, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x430050, spell->pos, 2560.0f);
        return;
    }
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = PI - (f32)(game_frame_counter & 0x3F) * TWO_PI * 0.015625f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    menu_spell_get_palette_color(color.vec, 8, 0.05f);
    Particle_Spawn(0x8B, 0xA, spell->pos, rot, scale.vec, color.vec);
    menu_spell_get_palette_color(color.vec, 8, 1.0f);
    rot[2] = PI - (f32)(game_frame_counter & 0x7F) * TWO_PI * 0.0078125f;
    Particle_Spawn(0xC, 9, spell->pos, rot, scale.vec, color.vec);
    rot[2] = (f32)(game_frame_counter & 0x3F) * TWO_PI * 0.015625f + -PI;
    Particle_Spawn(0xC, 9, spell->pos, rot, scale.vec, color.vec);
}

void func_001B1EA0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    if (game_frame_counter % 60 == 0) {
        menu_spell_clear_extra(spell);
    }
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    func_0017C738(spell, 4, 0.8f);
    if (spell->timer == 0x3C) {
        effect_particle_params.life = spell->timer;
        effect_particle_params.fade = 0x1E;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        menu_spell_get_palette_color(color.vec, 8, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 8, 1.0f);
        for (i = 0; i < 4; i++) {
            Vector_Copy(pos, spell->pos);
            pos[0] -= 32.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
            pos[1] -= 32.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
            pos[2] -= 32.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
            scale.vec[0] = 0.0f;
            scale.vec[1] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 4.0f;
            Particle_Spawn(0xC, 0x10, pos, spell->rot, scale.vec, color.vec);
        }
        for (i = 0; i < 24; i++) {
            effect_particle_params.life = 0x18;
            effect_particle_extra.unk_00 = 4.0f;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.fade = 8;
            effect_particle_params.unk_0C = 999999;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_10 = 0.02f;
            rot[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[1] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            scale.vec[2] = 1.0f;
            scale.vec[1] = 1.0f;
            scale.vec[0] = 1.0f;
            menu_spell_get_palette_color(color.vec, 8, 0.5f);
            menu_spell_get_palette_color(effect_particle_extra.color, 8, 0.02f);
            Particle_Spawn(0xA, 0x20, spell->pos, rot, scale.vec, color.vec);
        }
    }
}
