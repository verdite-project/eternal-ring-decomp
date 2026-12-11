/*
 * func_001B5C68 (0x1B5C68): near 25 of 126.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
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
#include "game/sound.h"
#include "include_asm.h"

INCLUDE_ASM(func_001B55E8);

s32 func_001B5C68(Spell *spell) {
    f32 pos[4];
    f32 floor_y;
    f32 drop;
    s32 pitch_idx;
    s32 yaw_idx;
    s32 hit;

    pitch_idx = (s32)(spell->rot[0] * 4096.0f / TWO_PI) & 0xFFF;
    yaw_idx = (s32)(spell->rot[1] * 4096.0f / TWO_PI) & 0xFFF;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    Vector_Copy(pos, spell->pos);
    if (SPELL_WORK(spell, SpellWorkSlot)->unk_24 == 1) {
        pos[1] -= 150.0f;
    }
    hit = effect_w29_b_check_floor(pos, &floor_y);
    spell->pos[0] -= spell->meta->speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    if (SPELL_WORK(spell, SpellWorkSlot)->unk_24 != 1) {
        spell->pos[1] -= spell->meta->speed * sin_cos_table[pitch_idx];
    }
    spell->pos[2] -= spell->meta->speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    if (spell->pos[1] >= floor_y && hit == 0) {
        spell->pos[1] = floor_y;
        return 1;
    }
    if (hit != 0) {
        if (spell->pos[1] >= 5120.0f) {
            return -1;
        }
        if (hit != 0) {
            drop = floor_y - spell->pos[1];
            if (drop >= 0.0f) {
                if (drop <= 50.0f) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
