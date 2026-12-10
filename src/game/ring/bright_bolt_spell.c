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

void func_001B66A8(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 5;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xC, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x209, 0x42007F, spell->pos, 2560.0f);
        spell->timer = 0xC9;
        spell->max_timer = 0xC9;
        spell->state = 1;
    }
}

INCLUDE_ASM(func_001B6738);

void func_001B6CD8(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_003560E0;
    color = D_00356030;
    if (spell->timer == 0x1E) {
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0x10;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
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

    effect_particle_params.ctrl = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
    effect_particle_params.life = 0x40;
    effect_particle_params.fade = 0x18;
    effect_particle_params.unk_0C = 999999;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 4.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
    effect_particle_params.unk_08 = 0;
    for (i = 0; i < 2; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 4.0f;
        effect_particle_extra.unk_10 = 0.08f;
        effect_particle_extra.color[2] = 4.0f;
        effect_particle_extra.color[1] = 4.0f;
        effect_particle_extra.color[0] = 4.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.356194555759429931640625 +
                 -0.785398185253143310546875;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        Particle_Spawn(2, 0x20, spell->pos, rot, scale.vec, color.vec);
    }

    if (spell->timer % 3 == 0) {
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f + 8.0f;
        effect_particle_params.ctrl = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
        effect_particle_params.fade = 0xA;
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
