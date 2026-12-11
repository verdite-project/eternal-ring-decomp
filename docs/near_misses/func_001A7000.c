/*
 * func_001A7000 (0x1A7000): near 13.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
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

void func_001A7000(f32 *from, f32 *rot, f32 *to) {
    Vec4 scale;
    Vec4 color;

    scale = effect_scale_one_vec4;
    color = D_00355C30;
    effect_particle_extra.unk_00 = Vec_Distance3D(from, to);
    if (!(effect_particle_extra.unk_00 < 50.0f)) {
        effect_particle_extra.unk_04 = to[0];
        effect_particle_extra.unk_08 = to[1];
        effect_particle_extra.unk_0C = to[2];
        effect_particle_params.life = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x5F;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_params.unk_18 = 0;
        effect_particle_params.unk_08 = 1;
        scale.vec[1] = 1.0f;
        scale.vec[2] = 1.5f;
        scale.vec[0] = 1.0f;
        menu_spell_get_palette_color(color.vec, 9, 2.0f);
        Particle_Spawn(0xB, 0x2B, from, rot, scale.vec, color.vec);
    }
}

INCLUDE_ASM(func_001A7130);

void func_001A7418(Spell *spell, f32 scale_a, f32 scale_b) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355F40;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
    Vector_Scale(scale.vec, scale.vec, scale_a);
    Vector_Scale(color.vec, color.vec, scale_b);
    Vector_Copy(pos, spell->pos);
    pos[1] -= scale_a * 480.0f * 0.9f + 1024.0f;
    rot[0] = 0.0f;
    rot[2] = 0.0f;
    rot[1] = PI - (f32)(game_frame_counter & 0x1FF) * (2 * PI) / 512.0f;
    Particle_Spawn(0x8B, 0xA, pos, rot, scale.vec, color.vec);
}

INCLUDE_ASM(func_001A75D0);
INCLUDE_ASM(func_001A7BD0);
