#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void BlastSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    rot[3] = 1.0f;
    color = effect_color_128_vec4;
    for (i = 0; i < 2; i++) {
        effect_particle_params.life = 0x42;
        effect_particle_params.fade = 0x16;
        effect_particle_params.unk_0C = 999999;
        effect_particle_params.unk_08 = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 5.0f + 5.0f;
        rot[0] = -spell->rot[0] - PI / 4 + (rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
        rot[1] = spell->rot[1] + PI - PI / 4 + (rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
        rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.02f);
        menu_spell_get_palette_color(color.vec, 3, 1.5f);
        color.vec[3] = 64.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] =
                (rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.0f + 1.0f;
        effect_particle_extra.unk_10 = scale.vec[0] / effect_particle_params.life;
        Particle_Spawn(0xA, 0x20, spell->pos, rot, scale.vec, color.vec);
    }

    for (i = 0; i < 2; i++) {
        effect_particle_params.life = 0x21;
        effect_particle_params.fade = 0xB;
        effect_particle_params.unk_0C = 999999;
        effect_particle_params.ctrl = 0x100;
        effect_particle_params.unk_08 = 0;
        effect_particle_extra.unk_00 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 10.0f + 20.0f;
        rot[0] = spell->rot[0] - PI / 8 + (rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4);
        rot[1] = spell->rot[1] - PI / 8 + (rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4);
        rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        color.vec[3] = 96.0f;
        scale.vec[0] = scale.vec[1] = 3.0f;
        scale.vec[2] = (rand() & 0xFFFF) * (1.0f / 65536.0f) + 0.5f;
        effect_particle_extra.unk_10 = scale.vec[0] / effect_particle_params.life;
        menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.01f);
        menu_spell_get_palette_color(color.vec, 3, 0.5f);
        Particle_Spawn(0xE, 0x21, spell->pos, rot, scale.vec, color.vec);
    }
}
