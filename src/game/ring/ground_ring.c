#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/ring.h"

INCLUDE_ASM(func_001A1880);

void Spell_EmitGroundRing(f32 *center) {
    f32 pos[4];
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    /* Never set: retail reads the table at whatever the register held, so all 16 share one
     * point; the one-field struct keeps clang's uninitialised-use check quiet. */
    struct {
        s32 value;
    } angle;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    effect_particle_params.unk_08 = (s32)center[1];
    size = D_00355E00;
    color = D_00355E10;
    effect_particle_params.life = 0x4B;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_10 = 25.0f;
    effect_particle_extra.color[0] = 96.0f;
    effect_particle_extra.color[1] = 96.0f;
    effect_particle_extra.color[2] = 80.0f;
    for (i = 0; i < 0x10; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 6.0f;
        size.vec[0] = 0.0f;
        effect_particle_extra.unk_04 =
                -effect_particle_extra.unk_00 / (f32)effect_particle_params.life;
        size.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 6.0f;
        rot[0] = 0.0f;
        rot[2] = 0.0f;
        rot[1] = (f32)i * 0.0625f * TWO_PI + -PI;
        pos[0] = center[0] - sin_cos_table[angle.value] * 64.0f;
        pos[1] = center[1];
        pos[2] = center[2] - sin_cos_table[angle.value + 0x400] * 64.0f;
        Particle_Spawn(0xC, 0x2C, pos, rot, size.vec, color.vec);
    }
}
