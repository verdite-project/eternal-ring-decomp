#include "common.h"
#include "actor.h"
#include "game/math.h"
#include "game/ring.h"

void WaveSpell_OrbitPointPair(Spell *spell, f32 *pos_a, f32 *pos_b, f32 radius) {
    s32 pitch_idx;
    s32 yaw_idx;

    SPELL_WORK(spell, SpellWorkWave)->spin_a += PI / 128.0f;
    SPELL_WORK(spell, SpellWorkWave)->spin_a -=
            (SPELL_WORK(spell, SpellWorkWave)->spin_a > PI) ? TWO_PI : 0.0f;
    SPELL_WORK(spell, SpellWorkWave)->spin_b -= 0.05711987f;
    SPELL_WORK(spell, SpellWorkWave)->spin_b +=
            (SPELL_WORK(spell, SpellWorkWave)->spin_b < -PI) ? TWO_PI : 0.0f;
    pitch_idx = (s32)((SPELL_WORK(spell, SpellWorkWave)->spin_a * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((SPELL_WORK(spell, SpellWorkWave)->spin_b * 4096.0f) / TWO_PI) & 0xFFF;
    pos_a[0] = spell->pos[0] + radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    pos_a[1] = spell->pos[1] + radius * sin_cos_table[pitch_idx];
    pos_a[2] = spell->pos[2] +
               radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    pos_b[0] = spell->pos[0] - radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    pos_b[1] = spell->pos[1] - radius * sin_cos_table[pitch_idx];
    pos_b[2] = spell->pos[2] -
               radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
}
