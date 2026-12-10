#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void Spell_EmitFloorSpin(Spell *spell) {
    f32 unused[4]; /* retail builds and never reads two identity vectors */
    f32 unused_rot[4];
    Vec4 size;
    Vec4 color;
    f32 floor_y;
    f32 rot_y;

    memset(unused, 0, sizeof(unused));
    unused[3] = 1.0f;
    memset(unused_rot, 0, sizeof(unused_rot));
    unused_rot[3] = 1.0f;
    size = D_00355D80;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0x10;
    effect_particle_params.unk_08 = 0;
    if (effect_w29_b_check_floor(spell->pos, &floor_y)) {
        effect_particle_params.unk_0C = (s32)floor_y;
    } else {
        effect_particle_params.unk_0C = 999999;
    }

    effect_particle_extra.unk_00 = 15.0f;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_10 = 0.0f;
    menu_spell_get_palette_color(
            effect_particle_extra.color, 3, 1.0 / (f32)effect_particle_params.life);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);
    size.vec[0] = size.vec[1] = size.vec[2] = 0.3f;
    spell->rot[0] += -1.0f;
    rot_y = spell->rot[1] + PI;
    spell->rot[1] = rot_y;
    rot_y -= (rot_y > PI) ? TWO_PI : ((rot_y < -PI) ? -TWO_PI : 0.0f);
    spell->rot[1] = rot_y;
    Particle_Spawn(0x74, 0x21, spell->pos, spell->rot, size.vec, color.vec);
}

void Spell_EmitFloorSpray(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    f32 floor_y;
    s32 angle;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = D_00355D80;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0xA;
    effect_particle_params.unk_08 = 0;
    if (effect_w29_b_check_floor(spell->pos, &floor_y)) {
        effect_particle_params.unk_0C = (s32)floor_y;
    } else {
        effect_particle_params.unk_0C = 999999;
    }

    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);
    for (i = 0; i < 12; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 15.0f + 15.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 16.0f) + (PI / 8.0f);
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 16.0f) + (PI / 8.0f);
        Vector_Add(rot, rot, spell->rot);
        rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        angle = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
        Vector_Copy(pos, spell->pos);
        pos[0] -= sin_cos_table[angle] * 50.0f;
        pos[2] -= sin_cos_table[angle + 0x400] * 50.0f;
        size.vec[0] = size.vec[1] = size.vec[2] =
                (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 2.0f;
        effect_particle_extra.unk_10 = size.vec[0] / (f32)effect_particle_params.life;
        Particle_Spawn(0x59, 0x20, pos, rot, size.vec, color.vec);
    }
}
