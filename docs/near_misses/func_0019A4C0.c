/*
 * func_0019A4C0 (0x19A4C0): near 197 of 207.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
/* The wave spells' states. */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void func_0019A4C0(Spell *spell) {
    f32 pos[4];
    f32 pos_a[4];
    f32 pos_b[4];
    Vec4 scale;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(pos_a, 0, sizeof(pos_a));
    pos_a[3] = 1.0f;
    memset(pos_b, 0, sizeof(pos_b));
    pos_b[3] = 1.0f;
    scale = effect_scale_one_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = func_0017C738(spell, 2, 1.0f);
    if (hit != 0) {
        if (((spell->flags & 0x300) >> 8) == 2) {
            goto finish;
        }

        if (ring_cast_a_check_target_timeout(spell) == 0 || hit == 0x100) {
            goto finish;
        }

        if (ring_cast_a_probe_max_height(spell, &SPELL_WORK(spell, SpellWorkWave)->max_height) != 0) {
            spell->timer = 1;
        } else {
            spell->state = 2;
            spell->timer = 0xD3;
            effect_w29_b_max_actor_mark(spell->target, 0xD2);
        }
    } else {
        func_001A8888(spell, pos_a, pos_b,
                      (sinf((f32)(game_frame_counter & 0x3F) * 0.015625f * 6.2831855f) * 0.5f + 1.0f) * 24.0f);
        if (spell->timer == 1) {
        finish:
            spell->timer = 2;
            spell->state = 4;
        } else {
            pos[0] = 3.1415927f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f;
            pos[1] = 3.1415927f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f;
            pos[2] = 3.1415927f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f;
            scale.vec[0] = 0.5f;
            scale.vec[1] = 0.875f;
            func_001A8F58(pos_a, pos, scale.vec, 128.0f);
            func_001A8F58(pos_b, pos, scale.vec, 128.0f);
            func_001A8B38(spell, pos_a, pos_b);
            func_001A8B38(spell, pos_b, pos_a);
            ring_w37_g_spawn_floor_ripple(spell);
            if (rand() % 100 >= 91) {
                sound_ops_a_play_se_3d(0x20A, 0x340018, spell->pos, 2560.0f);
            }
        }
    }
}

INCLUDE_ASM(func_0019A7E8);
INCLUDE_ASM(func_0019ACD8);
INCLUDE_ASM(func_0019B270);
