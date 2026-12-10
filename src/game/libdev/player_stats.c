#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/ring.h"
#include "include_asm.h"

void Player_InitStats(void) {
    s32 i;

    game_work_state.exp = 0;
    game_work_state.next_exp = level_exp_table[0];
    game_work_state.level = 1;
    game_work_state.cur_hp = 0x40;
    game_work_state.max_hp = 0x40;
    game_work_state.volume[0] = 0x1B;
    game_work_state.volume[1] = 0x20;
    game_work_state.pressure_level = 8;
    game_work_state.cur_mp = 0;
    game_work_state.max_mp = 0;
    game_work_state.sound_mono = 0;
    game_work_state.gauge_fade = 0;
    game_work_state.rumble_enabled = 1;
    game_work_state.walk_bob = 1;
    game_work_state.pressure_mode = 0;
    game_work_state.ring_window_always = 0;
    for (i = 15; i >= 0; i--) {
        game_work_state.unk_40[i] = 0;
    }

    for (i = 6; i >= 0; i--) {
        game_work_state.elem_levels[i] = 0;
    }

    func_001BB030();
    item_act_h_reset_font_state();
}

INCLUDE_ASM(func_001BB030);

void Ring_GetElemBonus(s32 ring_id, s16 *bonus) {
    s32 i;

    for (i = 6; i >= 0; i--) {
        bonus[i] = 0;
    }

    for (i = 0; i < 7; i++) {
        bonus[i] = spell_entry_table[ring_id].elem_power[i] / 2;
    }
}

void Accessory_GetElemBonus(s32 accessory_id, s16 *bonus) {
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
