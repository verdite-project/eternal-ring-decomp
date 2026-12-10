/* Ring cast A random bolt spawn helper (0x001A8A00). */
#include "common.h"
#include "ring/ring_cast_a.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "actor.h"
#include "game/ring.h"

void ring_cast_a_spawn_random_bolt(Spell *spell, f32 radius) {
    f32 dst_pos[4];
    s32 pitch_idx;
    s32 yaw_idx;
    f32 step_radius;
    f32 step_xz;

    memset(dst_pos, 0, sizeof(dst_pos));
    dst_pos[3] = 1.0f;
    pitch_idx = ((rand() % 0x800) + 0xC00) & 0xFFF;
    yaw_idx = rand() % 0x1000;
    step_radius = radius * 32.0f;
    step_xz = step_radius * sin_cos_table[pitch_idx + 0x400];
    dst_pos[0] = spell->pos[0] - step_xz * sin_cos_table[yaw_idx];
    dst_pos[1] = spell->pos[1] - step_radius * sin_cos_table[pitch_idx];
    dst_pos[2] = spell->pos[2] - step_xz * sin_cos_table[yaw_idx + 0x400];
    Spell_EmitBoltBeam(spell, spell->pos, dst_pos, radius);
}
