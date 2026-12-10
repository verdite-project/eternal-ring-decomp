/* Accessory name formatting and ring menu selection reset. */
#include "ring/ring_ops.h"
#include "sdk/stdio.h"
#include "game/ring.h"

void ring_format_accessory_name(void) {
    s8 unused_buf[0x20];
    u8 accessory_id;

    (void)unused_buf;
    accessory_id = player_render_work.pad7C[0xF6];
    if (accessory_id == 0) {
        sprintf((void *)D_00344A60, (const void *)D_0035C1E0);
    } else {
        sprintf((void *)D_00344A60, (const void *)D_0035C1E8,
                ring_info_table + accessory_id * 0x100 + 0x3C);
    }
}

void ring_clear_menu_selection(void) {
    s32 i;

    ring_menu_work.step = 0;
    for (i = 0x3F; i >= 0; i--) {
        ring_menu_work.equip_slots[i] = 0;
    }
}
