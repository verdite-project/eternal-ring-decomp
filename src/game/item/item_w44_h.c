/* Item menu prompt polling, label text formatting, and default panel wrapper. */
#include "common.h"
#include "item/item_w44_h.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "game/item.h"
#include "game/ui.h"

s32 item_w44_h_poll_menu_choice(s32 mode) {
    s32 choice;
    s32 result;

    result = 0;
    choice = ListMenu_Update(0x11, mode);
    if (choice == 8) {
        result = -1;
    } else if (choice & 0x100) {
        result = (choice & 0xFF) + 1;
    }

    return result;
}

void item_w44_h_set_label_text(s32 slot_idx, const s8 *text) {
    strcpy((void *)D_00345DD8[slot_idx], (const void *)text);
}

void item_w44_h_format_label_text(s32 slot_idx, const char *text) {
    sprintf((void *)D_00345DD8[slot_idx], (const void *)D_0035C1E8, text);
}

void item_w44_h_draw_panel_default(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth) {
    UiPanel_DrawFrame(pos_x, pos_y, width, height, depth);
}
