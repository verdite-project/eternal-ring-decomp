#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_001B5010(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 zero;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 4;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 7.2f;
    Particle_Spawn(0x9E, 0x10, spell->pos, rot, scale.vec, color.vec);
    effect_particle_extra.unk_04 = 0.0f;
    zero = effect_particle_extra.unk_04;
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 5;
    effect_particle_params.ctrl = 0;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 4;
    effect_particle_extra.unk_00 = 15.0f;
    rot[1] = zero;
    rot[0] = zero;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = scale.vec[3] = rot[3] = 1.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, zero);
    for (i = 0; i < 24; i++) {
        rot[2] = (f32)i / 24.0f * TWO_PI + -HALF_PI;
        rot[2] -= (rot[2] > PI) ? TWO_PI : ((rot[2] < -PI) ? -TWO_PI : 0.0f);
        Particle_Spawn(0x25, 0xC, spell->pos, rot, scale.vec, color.vec);
    }
}
