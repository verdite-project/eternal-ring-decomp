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
#include "include_asm.h"

void func_001B22C8(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(
                0xC, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1779, 0x3C007F, spell->pos, 2560.0f);
        spell->timer = 0xC9;
        spell->max_timer = 0xC9;
        spell->state = 1;
    }
}

void func_001B2358(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    f32 glow;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_003560E0;
    color = D_00356030;
    if (spell->timer >= 0xAA) {
        size = (f32)(0xC8 - spell->timer) / 30.0f;
    } else {
        size = 1.0f;
    }

    if (spell->timer < 0x1E) {
        glow = (f32)spell->timer / 30.0f;
    } else {
        glow = 1.0f;
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (spell->timer > 0x1E && (hit = func_0017C738(spell, 2, 1.0f)) != 0) {
        switch (hit) {
        case 1:
        case 0x100:
        case 0x200:
            sound_ops_a_play_se_3d(0x177A, 0x3C006C, spell->pos, 4096.0f);
            spell->timer = 0x1F;
            spell->state = 2;
            spell->active_flag = 0;
            break;
        }
    } else {
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        scale.vec[2] = 2.0f * size;
        scale.vec[1] = 2.0f * size;
        scale.vec[0] = 2.0f * size;
        Spell_BlendCycleColor(spell, color.vec);
        Vector_Scale(color.vec, color.vec, glow * 0.25);
        Particle_Spawn(0x8B, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        Spell_BlendCycleColor(spell, color.vec);
        Vector_Scale(color.vec, color.vec, glow);
        scale.vec[0] = scale.vec[1] = scale.vec[2] = size * 1.3f;
        rot[0] = PI - (f32)(game_frame_counter % 12) * TWO_PI / 12.0f;
        rot[1] = PI - (f32)(game_frame_counter % 7) * TWO_PI / 7.0f;
        rot[2] = 0.0f;
        Particle_Spawn(0xA0, 0xA, spell->pos, rot, scale.vec, color.vec);
        rot[1] += PI;
        rot[0] = -rot[0];
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        Particle_Spawn(0xA0, 0xA, spell->pos, rot, scale.vec, color.vec);
        effect_particle_params.life = 0xF;
        effect_particle_params.fade = 3;
        scale.vec[0] = size * 5.0f;
        scale.vec[1] = 2.0f * size;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = PI / 128.0f;
        scale.vec[2] = 0.0f;
        Spell_BlendCycleColor(spell, color.vec);
        Vector_Scale(color.vec, color.vec, glow);
        effect_particle_extra.color[0] = color.vec[0] * 0.7f;
        effect_particle_extra.color[1] = color.vec[1] * 0.7f;
        effect_particle_extra.color[2] = color.vec[2] * 0.7f;
        Particle_Spawn(1, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
        effect_particle_params.life = 0x19;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = PI / 128.0f;
        scale.vec[0] = size * 3.0f;
        scale.vec[1] = size;
        scale.vec[2] = 0.0f;
        Spell_BlendCycleColor(spell, color.vec);
        Vector_Scale(color.vec, color.vec, glow);
        effect_particle_extra.color[0] = color.vec[0] * 0.7f;
        effect_particle_extra.color[1] = color.vec[1] * 0.7f;
        effect_particle_extra.color[2] = color.vec[2] * 0.7f;
        Particle_Spawn(4, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
    }
}

void func_001B2910(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 hue;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_003560E0;
    color = D_00356030;
    if (spell->timer == 0x1E) {
        effect_particle_params.life = 0x1C;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 124.0f;
        effect_particle_extra.color[2] = 108.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = 8.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        for (i = 0; i < 4; i++) {
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI + -1.57079637050628662109375;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[2] = 0.0f;
            Particle_Spawn(0x29, 0x12, spell->pos, rot, scale.vec, color.vec);
        }
    }

    effect_particle_params.life = 0x60;
    effect_particle_params.fade = 0x20;
    effect_particle_params.unk_0C = 999999;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 4.0f;
    hue = rand() % 6;
    menu_spell_get_palette_color(color.vec, hue, 1.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, hue, 0.01f);
    effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 4.0f;
    effect_particle_extra.unk_10 = 0.08f;
    rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.356194555759429931640625 +
             -0.785398185253143310546875;
    rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
    Particle_Spawn(0x65, 0x20, spell->pos, rot, scale.vec, color.vec);
    if (!(spell->timer & 3)) {
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f + 8.0f;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        hue = rand() % 6;
        menu_spell_get_palette_color(color.vec, hue, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, hue, 1.0f);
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
