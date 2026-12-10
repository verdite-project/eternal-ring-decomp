#include "common.h"
#include "actor.h"
#include "game/math.h"
#include "game/ring.h"

void Spell_OrbitPointPair(Spell *spell, f32 *out_a, f32 *out_b, f32 radius) {
    s32 pitch_idx;
    s32 yaw_idx;

    SPELL_WORK(spell, SpellWorkSphere)->pitch += PI / 128.0f;
    SPELL_WORK(spell, SpellWorkSphere)->pitch -=
            (SPELL_WORK(spell, SpellWorkSphere)->pitch > PI) ? TWO_PI : 0.0f;
    SPELL_WORK(spell, SpellWorkSphere)->yaw -= 0.05711987f;
    SPELL_WORK(spell, SpellWorkSphere)->yaw +=
            (SPELL_WORK(spell, SpellWorkSphere)->yaw < -PI) ? TWO_PI : 0.0f;
    pitch_idx = (s32)((SPELL_WORK(spell, SpellWorkSphere)->pitch * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((SPELL_WORK(spell, SpellWorkSphere)->yaw * 4096.0f) / TWO_PI) & 0xFFF;
    out_a[0] = spell->pos[0] + radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    out_a[1] = spell->pos[1] + radius * sin_cos_table[pitch_idx];
    out_a[2] = spell->pos[2] +
               radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    out_b[0] = spell->pos[0] - radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    out_b[1] = spell->pos[1] - radius * sin_cos_table[pitch_idx];
    out_b[2] = spell->pos[2] -
               radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
}
