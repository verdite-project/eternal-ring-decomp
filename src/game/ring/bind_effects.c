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

void RingBind_EmitStarBurst(Spell *spell) {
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
    effect_particle_params.life = 8;
    effect_particle_params.fade = 2;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 1.6f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    size.vec[1] = size.vec[2] = 1.0f;
    size.vec[0] = 3.0f;
    for (i = 0; i < 24; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 24.0f + 6.0f;
        rot[2] = PI - (f32)i * TWO_PI / 24.0f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, size.vec, color.vec);
    }

    effect_particle_params.life = 0x18;
    effect_particle_params.fade = 0xC;
    effect_particle_params.unk_0C = 999999;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_00 = 8.0f;
    effect_particle_extra.unk_10 = 0.04f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 4.0f;
    size.vec[0] = size.vec[1] = size.vec[2] = 2.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 192.0f;
    for (i = 0; i < 12; i++) {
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

void RingBind_EmitFinalStarBurst(Spell *spell) {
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
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 6;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 1.6f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    size.vec[1] = size.vec[2] = 1.0f;
    size.vec[0] = 3.0f;
    for (i = 0; i < 24; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 24.0f + 6.0f;
        rot[2] = PI - (f32)i * TWO_PI / 24.0f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, size.vec, color.vec);
    }

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 0xC;
    effect_particle_params.unk_0C = 999999;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_00 = 8.0f;
    effect_particle_extra.unk_10 = 0.04f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 4.0f;
    size.vec[0] = size.vec[1] = size.vec[2] = 2.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 192.0f;
    for (i = 0; i < 32; i++) {
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        Particle_Spawn(0x22, 0x20, spell->pos, rot, size.vec, color.vec);
    }

    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 4;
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

INCLUDE_ASM(func_001A9948);
INCLUDE_ASM(func_001A9DF8);
INCLUDE_ASM(func_001AA0F8);
