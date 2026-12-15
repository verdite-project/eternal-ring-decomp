#include "common.h"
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

void GreenOrbSpell_Launch(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = scale.vec[3] = rot[3] = 1.0f;
    effect_particle_extra.unk_00 = 2.0f;
    effect_particle_extra.unk_04 = rot[0] = rot[1] = 0.0f;
    effect_particle_extra.color[0] = 32.0f;
    effect_particle_extra.color[1] = 96.0f;
    effect_particle_extra.color[2] = 48.0f;
    color.vec[0] = 24.0f;
    color.vec[1] = 64.0f;
    color.vec[2] = 36.0f;
    for (i = 0; i < 16; i++) {
        rot[2] = (f32)i * TWO_PI / 16.0f;
        Particle_Spawn(0xC, 0xC, spell->pos, rot, scale.vec, color.vec);
    }

    spell->state = 1;
    spell->timer = 0x79;
}

void GreenOrbSpell_Fly(Spell *spell) {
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
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (Spell_CheckHits(spell, 2, 0.7f) != 0) {
        spell->timer = 0x3D;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x200, 0x430050, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x430050, spell->pos, 2560.0f);
    } else {
        spell->pos[1] += 2.0f * sinf((f32)(game_frame_counter & 0x3F) * 0.015625f * TWO_PI);
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 0x10;
        color.vec[0] = 128.0f;
        color.vec[1] = 80.0f;
        color.vec[2] = 46.0f;
        color.vec[3] = 128.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = 0.2f;
        Particle_Spawn(0x47, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
        if (spell->timer == 1) {
            spell->timer = 0x3D;
            spell->state = 2;
            sound_ops_a_play_se_3d(0x200, 0x430050, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x201, 0x430050, spell->pos, 2560.0f);
        }
    }
}

void GreenOrbSpell_Linger(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (game_frame_counter % 60 == 0) {
        menu_spell_clear_extra(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    Spell_CheckHits(spell, 4, 0.5f);
    if (spell->timer == 60) {
        effect_particle_params.life = spell->timer;
        effect_particle_params.fade = 0x1E;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_extra.color[2] = 128.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 160.0f;
        color.vec[2] = 16.0f;
        color.vec[0] = 16.0f;
        color.vec[1] = 64.0f;
        for (i = 0; i < 4; i++) {
            Vector_Copy(pos, spell->pos);
            pos[0] -= 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
            pos[1] -= 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
            pos[2] -= 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
            scale.vec[0] = 0.0f;
            scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 4.0f;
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
            effect_particle_extra.color[0] = effect_particle_extra.color[2] = 0.33f;
            effect_particle_extra.color[1] = 1.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
            color.vec[0] = color.vec[2] = 16.0f;
            color.vec[1] = 48.0f;
            Particle_Spawn(0xA, 0x20, spell->pos, rot, scale.vec, color.vec);
        }
    }
}
