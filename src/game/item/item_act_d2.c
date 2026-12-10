/* Ring menu close animation step. */
#include "common.h"
#include "item/item_act_d.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/ui.h"

void item_act_d_close_ring_menu(void) {
    s8 unused_buf[0x50];
    s32 step_scaled;

    (void)unused_buf;
    func_00166CD0();
    step_scaled = (8 - ring_menu_work.step) * 2;
    StatusPanel_DrawStats(0x1C, step_scaled * 0xC - 0xB0);
    func_00169FC8(0x288 - ((step_scaled * 0xF8) / 16), 0x14);
    func_0016A808(0x1A0, 0xE0 - ((step_scaled * 0x74) / 16), 0x90, 0);
    func_0016B6F0(0, -1);
    ring_menu_work.step += 1;
    if (ring_menu_work.step >= 9) {
        ring_clear_menu_selection();
        ring_menu_work.result = -1;
    }
}
