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

void func_001A5F00(f32 *pos) {
    f32 at[4]; /* retail clears this vector and never uses it */
    f32 rot[4];
    Vec4 scale;
    f32 color[4];
    f32 size;
    s32 i;

    memset(at, 0, sizeof(at));
    at[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    memset(color, 0, sizeof(color));
    color[3] = 128.0f;
    for (i = 0; i < 4; i++) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0xF;
        effect_particle_params.unk_08 = pos[1];
        effect_particle_params.ctrl = 0;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 5.0f;
        effect_particle_extra.unk_00 = size;
        effect_particle_extra.unk_04 = size / -30.0f;
        effect_particle_extra.unk_08 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI / 64.0f;
        effect_particle_extra.unk_10 = 25.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color, 4, 1.0f);
        scale.vec[0] = 1.5f;
        scale.vec[1] = 4.5f;
        rot[0] = rot[2] = 0.0f;
        rot[1] = PI - (f32)i * (2 * PI) / 4.0f;
        Particle_Spawn(0xC, 0x2C, pos, rot, scale.vec, color);
    }
}

INCLUDE_ASM(func_001A6140);
