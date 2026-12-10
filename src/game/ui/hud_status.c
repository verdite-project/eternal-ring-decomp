#include "common.h"
#include "include_asm.h"
#include "game/core.h"
#include "game/ui.h"

void func_00179AE8(s32 small) {
    game_work_state.cur_hp -= (small == 0) ? 6 : 2;
    if (game_work_state.cur_hp <= 0) {
        game_work_state.cur_hp = game_work_state.max_hp;
    }

    hud_hp_flash_timer = 0x3C;
}

INCLUDE_ASM(func_00179B30);

void RingSelectBar_Show(void) {
    if (ring_select_bar.timer != 0) {
        ring_select_bar.timer = 0xA4;
    } else {
        ring_select_bar.timer = 0xB4;
    }

    if (ring_select_bar.slot != game_work_state.ring_slot) {
        game_work_state.ring_charge = 0;
    }

    ring_select_bar.slot = game_work_state.ring_slot;
}
