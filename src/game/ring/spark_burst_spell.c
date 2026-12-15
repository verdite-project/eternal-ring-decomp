/* A spell kind's update: four sparks and a sound at timer 0x5A, one spark a
   frame while the timer is at least 0x1F (that loop runs once). */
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
#include "game/sound.h"

void func_001B3E80(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 unused;
    s32 i;

    unused = rand() % 10;
    (void)unused;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = D_00356020;
    color = D_00356030;
    rot[3] = 1.0f;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (spell->timer >= 0x2E) {
        Spell_CheckHits(spell, 4, 1.0f);
    } else {
        Spell_CheckHits(spell, 4, 0.0f);
    }

    if (spell->timer == 0x5A) {
        sound_ops_a_play_se_3d(0x1778, 0x3C007F, spell->pos, 2560.0f);
    }

    if (spell->timer == 0x5A) {
        effect_particle_params.life = 0x1C;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 124.0f;
        scale.vec[0] = effect_particle_extra.unk_04 = effect_particle_extra.unk_08 =
                effect_particle_extra.unk_0C = 0.0f;
        effect_particle_extra.color[2] = 108.0f;
        scale.vec[1] = 8.0f;
        for (i = 0; i < 4; i++) {
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI + -1.5707963705062866;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[2] = 0.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
            Particle_Spawn(0x29, 0x12, spell->pos, rot, scale.vec, color.vec);
        }
    }

    if (spell->timer >= 0x1F) {
        effect_particle_params.life = 0x40;
        effect_particle_params.fade = 0x18;
        effect_particle_params.unk_0C = 999999;
        effect_particle_params.unk_08 = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.08f;
        effect_particle_extra.color[1] = effect_particle_extra.color[2] = 4.0f;
        effect_particle_extra.color[0] = 4.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = 4.0f;
        color.vec[1] = color.vec[2] = 192.0f;
        color.vec[0] = 192.0f;
        for (i = 0; i < 1; i++) {
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 4.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.356194555759429931640625 +
                     -0.785398185253143310546875;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            Particle_Spawn(0x22, 0x20, spell->pos, rot, scale.vec, color.vec);
        }
    }

    if (spell->timer < 0x2D || (game_frame_counter & 3)) {
        if (spell->timer & 7) {
            Spell_EmitSpark(spell);
        } else {
            Spell_EmitPaletteSpark(spell);
        }
    } else {
        Spell_EmitPaletteSpark(spell);
    }
}
