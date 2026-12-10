#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"
#include "sdk/math.h"
#include "game/math.h"

void func_001B7D70(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(scale, 0, sizeof(scale));
    scale[3] = 1.0f;
    color = D_003561A0;
    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 4;
    effect_particle_params.unk_0C = 999999;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.03f);
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    for (i = 0; i < spell->max_timer; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 14.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 3);
        rot[1] = PI - (f32)i * 0.0625f * TWO_PI;
        Vector_Copy(pos, spell->pos);
        pos[0] -= sinf(rot[1]) * 50.0f;
        pos[2] -= cosf(rot[1]) * 50.0f;
        color.vec[3] = 96.0f;
        scale[1] = scale[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 2.0f;
        scale[0] = scale[1] * 0.25f;
        effect_particle_extra.unk_10 = scale[0] / effect_particle_params.life;
        Particle_Spawn(2, 0x21, pos, rot, scale, color.vec);
    }

    effect_w29_b_set_spell_faction(spell, 0);
}
