#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void Spell_EmitStarBurst(Spell *spell) {
    f32 unused[4]; /* retail builds and never reads an identity vector */
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    s32 i;

    memset(unused, 0, sizeof(unused));
    unused[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = D_00355DE0;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x10;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 1.6f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    size.vec[1] = size.vec[2] = 1.0f;
    size.vec[0] = 3.0f;
    for (i = 0; i < 8; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 12.0f + 4.0f;
        rot[2] = PI - (f32)i * TWO_PI * 0.125f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, size.vec, color.vec);
    }

    effect_particle_params.life = 6;
    effect_particle_params.fade = 2;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    size.vec[0] = 0.0f;
    size.vec[1] = 6.0f;
    Particle_Spawn(0x9E, 0xC, spell->pos, rot, size.vec, color.vec);
}
