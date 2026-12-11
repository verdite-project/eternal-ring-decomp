/*
 * func_001893E0 (0x1893E0): near 18 of 267.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void func_001893E0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 floor_y;
    s32 angle_idx;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    effect_particle_extra.unk_00 = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355CB0;
    color.vec[2] = 59.0f;
    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = -1.0f / 60.0f;
    effect_particle_extra.color[2] = 59.0f;
    rot[3] = 1.0f;
    color.vec[0] = effect_particle_extra.color[0] = 52.0f;
    color.vec[1] = effect_particle_extra.color[1] = 53.0f;
    scale.vec[0] = 3.0f;
    scale.vec[1] = 6.0f;
    effect_particle_extra.unk_08 = 0.0f;
    for (i = 0; i < 12; i++) {
        rot[0] = PI / 8;
        rot[1] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        rot[2] = 0.0f;
        angle_idx = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
        Vector_Copy(pos, spell->pos);
        pos[0] -= sin_cos_table[angle_idx] * 32.0f;
        pos[2] -= sin_cos_table[angle_idx + 0x400] * 32.0f;
        Particle_Spawn(0xC, 0x14, pos, rot, scale.vec, color.vec);
    }

    effect_particle_params.life = 0x30;
    effect_particle_params.fade = 0x10;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.unk_0C = floor_y;
    } else {
        effect_particle_params.unk_0C = 999999;
    }

    for (i = 0; i < 16; i++) {
        effect_particle_extra.unk_00 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 3.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] = effect_particle_extra.color[2] = 2.5f;
        Vector_Copy(rot, spell->rot);
        rot[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
        rot[1] = PI - (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        scale.vec[0] = scale.vec[1] = scale.vec[2] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5 + 0.5;
        effect_particle_extra.unk_10 = 0.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        Particle_Spawn(0x5D, 0x20, spell->pos, rot, scale.vec, color.vec);
    }
}

void LobSpell_AimArc(Spell *spell) {
    f32 ratio;
    f32 angle;

    ratio = (f32)(Vec_DistanceXZ(effect_camera_spawn_pos, spell->pos) * 0.75) * 0.294f /
            (SPELL_WORK(spell, SpellWorkFall)->move_speed *
                    SPELL_WORK(spell, SpellWorkFall)->move_speed);
    if (ratio > 1.0f) {
        angle = PI / 4;
    } else {
        angle = asinf(ratio) * 0.5f;
    }

    SPELL_WORK(spell, SpellWorkFall)->vel_y =
            -SPELL_WORK(spell, SpellWorkFall)->move_speed * sinf(angle);
    SPELL_WORK(spell, SpellWorkFall)->move_speed =
            SPELL_WORK(spell, SpellWorkFall)->move_speed * cosf(angle);
}
