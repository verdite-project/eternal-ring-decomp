#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void func_001A6D30(Spell *spell) {
    f32 *spell_pos = spell->pos;
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;
    f32 zero;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0xF;
    effect_particle_extra.unk_00 = 20.0f;
    effect_particle_extra.unk_04 = 0.25f;
    rot[3] = 1.0f;
    effect_particle_extra.unk_08 = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.35f);
    menu_spell_get_palette_color(color.vec, 4, 0.75f);
    scale.vec[0] = 1.0f;
    scale.vec[1] = 0.0f;
    for (i = 0; i < 64; i++) {
        rot[0] = PI / 2 - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        Particle_Spawn(2, 0x15, spell->pos, rot, scale.vec, color.vec);
    }

    effect_particle_extra.unk_10 = 0.0f;
    effect_particle_params.life = 0xF;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl = 0x10;
    effect_particle_extra.color[2] = 128.0f;
    effect_particle_extra.color[0] = 96.0f;
    effect_particle_extra.color[1] = 0.0f;
    color.vec[0] = 32.0f;
    color.vec[1] = 0.0f;
    color.vec[2] = 96.0f;
    rot[3] = 1.0f;
    scale.vec[0] = rot[0] = rot[1] = rot[2] = zero = effect_particle_extra.unk_10;
    scale.vec[1] = 2.5f;
    Particle_Spawn(0x17, 0x10, spell_pos, rot, scale.vec, color.vec);
    scale.vec[0] = zero;
    scale.vec[1] = 3.5f;
    Particle_Spawn(0x17, 0x10, spell_pos, rot, scale.vec, color.vec);
    scale.vec[0] = zero;
    scale.vec[1] = 4.0f;
    Particle_Spawn(0x22, 0x10, spell_pos, rot, scale.vec, color.vec);
}
