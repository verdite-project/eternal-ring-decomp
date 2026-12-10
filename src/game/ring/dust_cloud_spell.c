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

void func_001B82A0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    Vec4 color;
    f32 dist;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(scale, 0, sizeof(scale));
    scale[3] = 1.0f;
    color = D_003561B0;
    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 8;
    effect_particle_params.unk_0C = 999999;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.02f);
    menu_spell_get_palette_color(color.vec, 4, 0.75f);
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = color.vec[0] / effect_particle_params.life;
    for (i = 0; i < 8; i++) {
        effect_particle_extra.unk_00 = (f32)(0x20 - spell->timer) * 0.5f +
                                       (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 12.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4) + (PI / 6);
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Vector_Copy(pos, spell->pos);
        dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 768.0f + 256.0f;
        pos[0] -= dist * sinf(rot[1]);
        pos[1] -= (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 512.0f + -256.0f;
        pos[2] -= dist * cosf(rot[1]);
        color.vec[3] = 96.0f;
        scale[0] = scale[1] = scale[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 3.0f;
        effect_particle_extra.unk_10 = scale[0] / effect_particle_params.life;
        Particle_Spawn(0x59, 0x20, pos, rot, scale, color.vec);
    }
}
