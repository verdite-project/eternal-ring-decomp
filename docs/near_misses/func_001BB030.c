/*
 * func_001BB030 (0x1BB030): near 26 of 106.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/ring.h"
#include "include_asm.h"

void func_001BAF58(void) {
    s32 i;

    game_work_state.exp = 0;
    game_work_state.next_exp = level_exp_table[0];
    game_work_state.level = 1;
    game_work_state.cur_hp = 0x40;
    game_work_state.max_hp = 0x40;
    game_work_state.bgm_volume = 0x1B;
    game_work_state.unk_1D = 0x20;
    game_work_state.unk_74 = 8;
    game_work_state.cur_mp = 0;
    game_work_state.max_mp = 0;
    game_work_state.unk_1E = 0;
    game_work_state.unk_75 = 0;
    game_work_state.rumble_enabled = 1;
    game_work_state.unk_70 = 1;
    game_work_state.pressure_mode = 0;
    game_work_state.unk_72 = 0;
    for (i = 15; i >= 0; i--) {
        game_work_state.unk_40[i] = 0;
    }

    for (i = 6; i >= 0; i--) {
        game_work_state.elem_levels[i] = 0;
    }

    func_001BB030();
    item_act_h_reset_font_state();
}

static inline void AddAccessoryBonusInline(u8 accessory, s16 *bonus) {
    s32 j;

    if (accessory != 0) {
        func_001BB250(accessory, bonus);
        for (j = 0; j < 7; j++) {
            game_work_state.elem_power[j] += bonus[j];
        }
    }
}

void func_001BB030(void) {
    s16 bonus[16];
    s32 i;
    s32 j;
    u8 accessory;

    for (i = 0; i < 8; i++) {
        game_work_state.elem_power[i] = game_work_state.elem_levels[i];
    }

    for (i = 0; i < 10; i++) {
        if (game_work_state.equipped_rings[i] != 0) {
            func_001BB1D8(game_work_state.equipped_rings[i], bonus);
            for (j = 0; j < 7; j++) {
                game_work_state.elem_power[j] += bonus[j];
            }
        }
    }

    accessory = player_render_work.unk_172;
    if (accessory != 0) {
        AddAccessoryBonusInline(accessory, bonus);

        for (i = 0; i < 8; i++) {
            game_work_state.unk_90[i] = game_work_state.elem_power[i];
        }

        for (i = 0; i < 128; i++) {
            if (ring_owned_counts[i] != 0) {
                game_work_state.ring_seen_bits[i / 32] |= 1 << i;
            }
        }
    }
}

void func_001BB1D8(s32 ring_id, s16 *bonus) {
    s32 i;

    for (i = 6; i >= 0; i--) {
        bonus[i] = 0;
    }

    for (i = 0; i < 7; i++) {
        bonus[i] = spell_entry_table[ring_id].elem_power[i] / 2;
    }
}

void func_001BB250(s32 accessory_id, s16 *bonus) {
    s32 i;

    for (i = 6; i >= 0; i--) {
        bonus[i] = 0;
    }

    for (i = 0; i < 7; i++) {
        bonus[i] = ring_info_table[accessory_id].elem_power[i] / 2;
    }
}

INCLUDE_ASM(func_001BB2C8);
INCLUDE_ASM(func_001BB750);
