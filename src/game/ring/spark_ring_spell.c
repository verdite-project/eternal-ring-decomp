/* A spell kind whose update, until its max_timer is set, raises sparks on odd
   frames from a ring 50-150 units around it. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/core.h"

void func_001B5EB0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 dist;
    s32 angle;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_003560D0;
    if (spell->max_timer != 0) {
        spell->timer = 1;

        return;
    }

    spell->timer = 2;
    if (game_frame_counter & 1) {
        effect_particle_params.life = 0x50;
        effect_particle_params.fade = 0xA;
        effect_particle_params.unk_08 = 0x14D;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = 2.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] =
                (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 0.5f;
        rot[0] = 0.0f;
        effect_particle_extra.unk_10 = scale.vec[0] / effect_particle_params.life;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        rot[2] = 0.0f;
        rot[3] = 0.0f;
        dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 100.0f + 50.0f;
        angle = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
        Vector_Copy(pos, spell->pos);
        pos[0] -= dist * sin_cos_table[angle];
        pos[2] -= dist * sin_cos_table[angle + 0x400];
        pos[1] -= 50.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (-PI / 4);
        rot[1] = spell->rot[1] + PI;
        rot[1] = rot[1] > PI ? rot[1] - TWO_PI : rot[1] - (rot[1] < -PI ? -TWO_PI : 0.0f);
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[3] = 0.0f;
        switch (game_frame_counter & 3) {
        case 1:
            menu_spell_get_palette_color(color.vec, 4, 1.0f);
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0125f);
            Particle_Spawn(0x56, 0x37, pos, rot, scale.vec, color.vec);
            break;
        case 3:
            color.vec[0] = color.vec[1] = 128.0f;
            color.vec[2] = 32.0f;
            effect_particle_extra.color[0] = effect_particle_extra.color[1] = 0.16f;
            effect_particle_extra.color[2] = 0.04f;
            Vector_Scale(scale.vec, scale.vec, 0.5f);
            Particle_Spawn(0x22, 0x37, pos, rot, scale.vec, color.vec);
            break;
        case 0:
        case 2:
            break;
        }
    }
}
