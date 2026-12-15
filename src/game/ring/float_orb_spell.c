#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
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

void FloatOrbSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    /* retail sets up these vectors and never uses them */
    (void)pos;
    (void)rot;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (Spell_CheckHits(spell, 2, 0.8f) != 0) {
        spell->timer = 0x12D;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x200, 0x2B006C, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x2B006C, spell->pos, 2560.0f);

        return;
    }

    spell->pos[1] += sinf((f32)(game_frame_counter & 0x7F) * 0.0078125f * TWO_PI) * 0.5f;
    if (spell->timer == 1) {
        spell->timer = 0x12D;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x200, 0x2B006C, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x2B006C, spell->pos, 2560.0f);

        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = (f32)(game_frame_counter & 0x3F) * 0.015625f * TWO_PI + -PI;
    effect_particle_extra.unk_08 = (f32)(game_frame_counter & 0x3F) * 0.015625f * TWO_PI + -PI;
    effect_particle_extra.unk_0C = 0.0f;
    menu_spell_get_palette_color(color.vec, 1, 1.0f);
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 0.5f;
    color.vec[3] = 128.0f;
    Particle_Spawn(0x3C, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
    Particle_Spawn(0x22, 9, spell->pos, spell->rot, scale.vec, color.vec);
    Particle_Spawn(0x22, 9, spell->pos, spell->rot, scale.vec, color.vec);
}

void FloatOrbSpell_SpinRings(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 fade;
    f32 alpha;
    s32 i;

    fade = 1.0f;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    rot[3] = 1.0f;
    if (game_frame_counter % 40 == 0) {
        menu_spell_clear_extra(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    Spell_CheckHits(spell, 4, 0.4f);
    if (spell->timer >= 0x10F) {
        fade = (f32)(0x12C - spell->timer) / 30.0f;
    }

    if (spell->timer < 0x3C) {
        alpha = (f32)spell->timer / 240.0f;
    } else if (spell->timer >= 0xB5) {
        alpha = (f32)(0x12C - spell->timer) / 480.0f;
    } else {
        alpha = 0.25f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = rot[2] = 0.0f;
    menu_spell_get_palette_color(color.vec, 1, alpha);
    rot[1] = (f32)(game_frame_counter % 60) * TWO_PI / 60.0f + -PI;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = fade * 4.0f;
    Particle_Spawn(0x3C, 0xA, spell->pos, rot, scale.vec, color.vec);
    rot[1] = (f32)(game_frame_counter % 96) * TWO_PI / 96.0f + -PI;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = fade * 4.5f;
    Particle_Spawn(0x61, 0xA, spell->pos, rot, scale.vec, color.vec);
    rot[1] = (f32)(game_frame_counter & 0x7F) * TWO_PI * 0.0078125f + -PI;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = fade * 5.0f;
    Particle_Spawn(0x3C, 0xA, spell->pos, rot, scale.vec, color.vec);
    rot[1] = (f32)(game_frame_counter & 0xFF) * TWO_PI * 0.00390625f + -PI;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = fade * 5.5f;
    Particle_Spawn(0x61, 0xA, spell->pos, rot, scale.vec, color.vec);
    rot[1] = (f32)(game_frame_counter % 384) * TWO_PI / 384.0f + -PI;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = fade * 6.0f;
    Particle_Spawn(0x3C, 0xA, spell->pos, rot, scale.vec, color.vec);
    if (spell->timer == 0x12C) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x1E;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        color.vec[2] = 16.0f;
        color.vec[0] = 16.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 1, 1.0f);
        color.vec[1] = 64.0f;
        for (i = 0; i < 8; i++) {
            Vector_Copy(pos, spell->pos);
            pos[0] -= 64.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f;
            pos[1] -= 64.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f;
            pos[2] -= 64.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f;
            scale.vec[0] = 0.0f;
            scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 8.0f + 6.0f;
            Particle_Spawn(0xC, 0x10, pos, spell->rot, scale.vec, color.vec);
        }

        for (i = 0; i < 24; i++) {
            effect_particle_params.life = 0x30;
            effect_particle_extra.unk_00 = 8.0f;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.fade = 0x10;
            effect_particle_params.unk_0C = 999999;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_10 = 0.02f;
            effect_particle_extra.color[0] = effect_particle_extra.color[2] = 0.33f;
            effect_particle_extra.color[1] = 1.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 1, 0.5f);
            Particle_Spawn(0xA, 0x20, spell->pos, rot, scale.vec, color.vec);
        }
    }
}
