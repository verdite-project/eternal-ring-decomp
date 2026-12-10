#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_001A4EA0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x3C;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.25f);
    menu_spell_get_palette_color(color.vec, 4, 0.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 30.0f;
    Particle_Spawn(0x8B, 0x12, spell->pos, spell->rot, scale.vec, color.vec);
    for (i = 0x2F; i >= 0; i--) {
        effect_particle_params.life = 0x50;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.5f + 3.0f;
        effect_particle_extra.unk_04 = 0.02f;
        effect_particle_extra.unk_08 = PI / 256;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        scale.vec[0] = 3.0f;
        scale.vec[1] = 6.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4);
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        Particle_Spawn(0xC, 0x14, spell->pos, rot, scale.vec, color.vec);
    }

    rot[0] = rot[2] = 0.0f;
    rot[1] = spell->rot[1] + PI;
    rot[1] -= (rot[1] > PI) ? 2 * PI : ((rot[1] < -PI) ? -2 * PI : 0.0f);
    effect_particle_params.life = 0x50;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0f);
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    effect_particle_extra.unk_00 = 20.0f;
    effect_particle_extra.unk_04 = 16.0f;
    effect_particle_extra.unk_08 = 0.0f;
    Particle_Spawn(0x24, 0xB, spell->pos, rot, scale.vec, color.vec);
    effect_particle_extra.unk_00 = 28.0f;
    effect_particle_extra.unk_04 = 12.0f;
    effect_particle_extra.unk_08 = 0.0f;
    Particle_Spawn(0x24, 0xB, spell->pos, rot, scale.vec, color.vec);
    effect_particle_extra.unk_00 = 32.0f;
    effect_particle_extra.unk_04 = 8.0f;
    effect_particle_extra.unk_08 = 0.0f;
    Particle_Spawn(0x24, 0xB, spell->pos, rot, scale.vec, color.vec);
    effect_particle_params.life = 0x1E;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    rot[0] = rot[1] = rot[2] = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 0.0f);
    Vector_Copy(pos, spell->pos);
    scale.vec[1] = 12.0f;
    pos[1] -= 5.0f;
    scale.vec[0] = 0.0f;
    Particle_Spawn(0x29, 0x12, pos, rot, scale.vec, color.vec);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 18.0f;
    Particle_Spawn(0x29, 0x12, pos, rot, scale.vec, color.vec);
}
