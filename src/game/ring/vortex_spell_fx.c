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

INCLUDE_ASM(func_001A47B0);
INCLUDE_ASM(func_001A4A68);

void VortexSpell_SpawnSpark(Spell *spell) {
    f32 pos[4];
    Vec4 rot;
    Vec4 scale;
    Vec4 color;
    s32 angle;
    f32 dist;

    memset(pos, 0, sizeof(pos));
    effect_particle_params.life = 0x1E;
    rot = D_00355E80;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.fade = 5;
    effect_particle_params.ctrl = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 0xC;
    pos[3] = 1.0f;
    angle = (s32)((PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI)) * 4096.0f /
                    (2 * PI)) &
            0xFFF;
    dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 350.0f;
    pos[0] = spell->pos[0] - dist * sin_cos_table[angle];
    pos[1] = spell->pos[1];
    pos[2] = spell->pos[2] - dist * sin_cos_table[angle + 0x400];
    effect_particle_extra.unk_00 = 10.0f;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 6.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_04 = 6.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.5f);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);
    Particle_Spawn(0x25, 0x14, pos, rot.vec, scale.vec, color.vec);
}
