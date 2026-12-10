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
#include "game/sound.h"
#include "include_asm.h"

void func_001B2EC0(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 4;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1775, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 0xC9;
        spell->max_timer = 0xC9;
        spell->state = 1;
    }
}

void func_001B2F50(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356120;
    color = D_00356130;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (func_0017C738(spell, 2, 1.0f) != 0) {
        spell->timer = 0x3D;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x1776, 0x3C006C, spell->pos, 2560.0f);

        return;
    }

    if (spell->timer >= 0xBF) {
        scale.vec[2] = (f32)(0xC8 - spell->timer) / 10.0f;
    } else {
        scale.vec[2] = 1.0f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Particle_Spawn(0xA2, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}

void func_001B30D8(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 zero;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    if (spell->timer == 0x3C) {
        effect_w29_b_set_spell_faction(spell, 0);
    }

    effect_particle_params.life = 0x3C;
    effect_particle_extra.unk_00 = 3.0f;
    effect_particle_extra.unk_10 = 0.01f;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[2] = 1.0f;
    scale.vec[1] = 1.0f;
    scale.vec[0] = 1.0f;
    rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4) + 1.9634955f;
    rot[1] = 0.0f;
    rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
    color.vec[3] = 64.0f;
    Particle_Spawn(5, 0x27, spell->pos, rot, scale.vec, color.vec);
    if (spell->timer >= 0x3C) {
        effect_particle_params.life = 0xC;
        effect_particle_params.fade = 4;
        effect_particle_params.ctrl = 0;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = 7.2f;
        Particle_Spawn(0x9E, 0x10, spell->pos, rot, scale.vec, color.vec);
        effect_particle_extra.unk_04 = 0.0f;
        zero = effect_particle_extra.unk_04;
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl = 0;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = scale.vec[3] = rot[3] = 1.0f;
        effect_particle_extra.unk_00 = 15.0f;
        rot[1] = zero;
        rot[0] = zero;
        menu_spell_get_palette_color(color.vec, 4, 1.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, zero);
        for (i = 0; i < 24; i++) {
            rot[2] = (f32)i / 24.0f * TWO_PI + -HALF_PI;
            rot[2] -= (rot[2] > PI) ? TWO_PI : ((rot[2] < -PI) ? -TWO_PI : 0.0f);
            Particle_Spawn(0x25, 0xC, spell->pos, rot, scale.vec, color.vec);
        }
    }
}
