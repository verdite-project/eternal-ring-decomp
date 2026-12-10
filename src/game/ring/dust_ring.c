#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/ring.h"

void DustRing_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355C70;
    color = effect_color_128_vec4;
    /* retail sets up this vector and never uses it */
    (void)pos;
    for (i = 0; i < spell->max_timer; i++) {
        effect_particle_params.life = spell->sub_timer;
        effect_particle_params.fade = spell->sub_timer / 2;
        effect_particle_params.unk_08 = spell->pos[1];
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = SPELL_WORK(spell, SpellWorkMove)->move_speed +
                                       (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.0f;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_00 / -90.0f;
        effect_particle_extra.unk_08 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI * 0.015625f;
        effect_particle_extra.unk_10 = 25.0f;
        effect_particle_extra.color[0] = 54.0f;
        effect_particle_extra.color[1] = 41.0f;
        effect_particle_extra.color[2] = 16.0f;
        scale.vec[0] = 0.5f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 1.5f;
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        rot[0] = rot[2] = 0.0f;
        rot[1] = PI - (f32)i * TWO_PI / (f32)spell->max_timer;
        Particle_Spawn(0xC, 0x2C, spell->pos, rot, scale.vec, color.vec);
    }
}
