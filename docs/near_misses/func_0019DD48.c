/*
 * func_0019DD48 (0x19DD48): near 13.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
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

void Spell_BankWithTurn(Spell *spell) {
    f32 turn;

    turn = SPELL_WORK(spell, SpellWorkBank)->prev_yaw - spell->rot[1];
    turn -= (turn > PI) ? TWO_PI : ((turn < -PI) ? -TWO_PI : 0.0f);
    SPELL_WORK(spell, SpellWorkBank)->prev_yaw = spell->rot[1];
    spell->rot[2] = spell->rot[2] * 0.9f + turn * 2.0f;
}

INCLUDE_ASM(func_0019D808);
typedef struct {
    u32 low : 24;
    u32 high : 8;
} CtrlBitsTmp;

void func_0019DD48(Spell *spell) {
    f32 unused[4]; /* retail builds and never reads an identity vector */
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    f32 *pos;
    s32 n;

    memset(unused, 0, sizeof(unused));
    unused[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer < 0x2EU) {
        effect_particle_extra.unk_00 = 128.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = spell->pos[0];
        pos = spell->pos;
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.unk_0C = PI / 32.0f;
        effect_particle_params.life = 0x3C;
        effect_particle_extra.color[0] = -0.2f;
        effect_particle_params.unk_08 = 0x28;
        effect_particle_extra.unk_10 = -10.0f;
        effect_particle_extra.color[1] = -10.0f;
        effect_particle_params.unk_0C = 0x28;
        ((CtrlBitsTmp *)&effect_particle_params.ctrl)->high |= 0;
        effect_particle_extra.color[2] = 0.0f;
        size.vec[0] = 2.0f;
        size.vec[2] = 2.0f;
        size.vec[1] = 2.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Particle_Spawn(0x22, 0x29, pos, rot, size.vec, color.vec);
        if ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) > 0.3f) {
            return;
        }
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 0x2D;
        ((CtrlBitsTmp *)&effect_particle_params.ctrl)->high |= 0;
        effect_particle_params.unk_0C = 0x1E;
        effect_particle_params.unk_08 = 0;
        n = rand() % 3;
        effect_particle_extra.unk_00 = size.vec[0] * 0.5f * 20.0f;
        effect_particle_extra.unk_04 = spell->pos[0];
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.unk_10 = -5.0f;
        effect_particle_extra.unk_0C = PI / 8.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[0] = -0.1f;
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_params.unk_10 = (n + 5) * 1000;
        effect_particle_params.unk_14 = effect_particle_params.unk_10 >> 2;
        rot[0] = HALF_PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f);
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Particle_Spawn(0x1F, 0x2A, pos, rot, size.vec, color.vec);
    }
}
INCLUDE_ASM(func_0019E038);
